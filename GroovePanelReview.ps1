# === Front and backend Legend (FBL) Auto Script ===
# Description: Lag review-zip for GroovePanel (pakke 1, 2 og 3)
# Timestamp: (auto generert ved kjøring)

param(
    # Rot for prosjektet ditt
    [string]$ProjectRoot = "F:\Groovepanel",

    # Hvor du vil ha ferdig ZIP-en
    [string]$OutputZip = "F:\Groovepanel\GroovePanel_review_package.zip"
)

# ================== FBL GRUNNOPPSETT ==================

# Finn script-root (for fbl_project)
$ScriptRoot = if ($PSScriptRoot) { $PSScriptRoot } else { (Get-Location).Path }
$FblRoot    = Join-Path $ScriptRoot "fbl_project"

$dirs = @(
    "logs",
    "rollback",
    "state",
    "scripts",
    "reports",
    "security",
    "security\keys",
    "security\pubkeys",
    "security\signatures",
    "temp",
    "config"
)

foreach ($d in $dirs) {
    $full = Join-Path $FblRoot $d
    if (-not (Test-Path $full)) {
        New-Item -ItemType Directory -Path $full | Out-Null
    }
}

# Loggfil
$timestamp    = Get-Date -Format "yyyyMMdd_HHmmss"
$LogFile      = Join-Path $FblRoot "logs\GroovePanel_review_$timestamp.log"
$Transparency = Join-Path $FblRoot "logs\TransparencyLog.jsonl"

function Write-Log {
    param(
        [string]$Message,
        [string]$Level = "INFO"
    )
    $time = Get-Date -Format "yyyy-MM-dd HH:mm:ss"
    $line = "[$time] [$Level] $Message"
    Add-Content -Path $LogFile -Value $line
    Write-Host $line
}

Write-Log "=== Starter GroovePanel review-pakkescript ==="

# ================== LOGGINTEGRITET (VALGFRITT) ==================

function Test-FBLLogIntegrity {
    param(
        [string]$TransparencyLogPath,
        [string]$FblRootPath
    )

    if (-not (Test-Path $TransparencyLogPath)) {
        Write-Log "Ingen TransparencyLog.jsonl funnet – hopper over integritetsjekk." "WARN"
        return
    }

    Write-Log "Starter integritetsjekk av eksisterende logger..."

    $lines = Get-Content $TransparencyLogPath
    foreach ($l in $lines) {
        if (-not $l.Trim()) { continue }
        try {
            $entry = $l | ConvertFrom-Json
        } catch {
            Write-Log "Kunne ikke parse TransparencyLog-linje: $l" "WARN"
            continue
        }

        $logPath       = $entry.LogPath
        $expectedHash  = $entry.Hash
        $signaturePath = $entry.SignaturePath
        $pubKeyPath    = $entry.PublicKeyPath

        if (-not (Test-Path $logPath)) {
            Write-Host "[FBL ALERT] Loggfil mangler: $logPath" -ForegroundColor Red
            Write-Log "Loggfil mangler: $logPath" "ERROR"
            continue
        }

        $actualHash = (Get-FileHash -Path $logPath -Algorithm SHA256).Hash

        if ($actualHash -ne $expectedHash) {
            Write-Host "[FBL ALERT] Loggintegritet brutt i fil: $logPath" -ForegroundColor Red
            Write-Log "Hash mismatch for $logPath" "ERROR"
            continue
        }

        # Signaturkontroll (best effort)
        if ((Test-Path $signaturePath) -and (Test-Path $pubKeyPath)) {
            try {
                $dataBytes = [System.IO.File]::ReadAllBytes($logPath)
                $sigBytes  = [Convert]::FromBase64String((Get-Content $signaturePath -Raw))
                $pubXml    = Get-Content $pubKeyPath -Raw

                $rsa = [System.Security.Cryptography.RSA]::Create()
                $rsa.FromXmlString($pubXml)

                $ok = $rsa.VerifyData(
                    $dataBytes,
                    $sigBytes,
                    [System.Security.Cryptography.HashAlgorithmName]::SHA256,
                    [System.Security.Cryptography.RSASignaturePadding]::Pkcs1
                )

                if (-not $ok) {
                    # VIKTIG FIX: bruk $($logPath) og $_ separat
                    Write-Host "[FBL ALERT] Signatur mismatch i fil: $logPath" -ForegroundColor Red
                    Write-Log ("Feil ved signaturvalidering for {0}: {1}" -f $logPath, $_) "WARN"
                }
            } catch {
                Write-Log ("Feil ved signaturvalidering for {0}: {1}" -f $logPath, $_) "WARN"
            }
        }
    }

    Write-Log "Integritetsjekk fullført."
}

# Spør om vi skal validere integritet
$answer = Read-Host "Vil du validere loggintegritet før kjøring? (y/N)"
if ($answer -match '^(y|yes|j|ja)$') {
    Test-FBLLogIntegrity -TransparencyLogPath $Transparency -FblRootPath $FblRoot
}

# ================== AUTOPILOT-SPØRSMÅL ==================

$auto = Read-Host "Vil du kjøre dette i Autopilot-modus? (y/N)"
if (-not ($auto -match '^(y|yes|j|ja)$')) {
    Write-Log "Autopilot-modus AV – fortsetter med manuell kontroll."
} else {
    Write-Log "Autopilot-modus PÅ."
}

# ================== HJELPEFUNKSJONER ==================

function Ensure-Dir {
    param([string]$Path)
    if (-not (Test-Path $Path)) {
        New-Item -ItemType Directory -Path $Path | Out-Null
        Write-Log "Opprettet mappe: $Path"
    }
}

function Safe-Copy {
    param(
        [string]$Source,
        [string]$Destination,
        [switch]$Recurse
    )

    if (-not (Test-Path $Source)) {
        Write-Log "Kilde finnes ikke, hopper over: $Source" "WARN"
        return
    }

    $destDir = Split-Path $Destination -Parent
    Ensure-Dir $destDir

    $copyParams = @{
        Path        = $Source
        Destination = $Destination
        Force       = $true
    }
    if ($Recurse) { $copyParams["Recurse"] = $true }

    Copy-Item @copyParams
    Write-Log "Kopierte: $Source -> $Destination"
}

# ================== DEFINER STIER FOR REVIEW-PAKKEN ==================

if (-not (Test-Path $ProjectRoot)) {
    Write-Log "ProjectRoot finnes ikke: $ProjectRoot" "ERROR"
    throw "ProjectRoot er feil. Endre parameteren i scriptet."
}

Write-Log "ProjectRoot: $ProjectRoot"
Write-Log "OutputZip:   $OutputZip"

# Midlertidig mappe for review-innholdet
$StagingRoot = Join-Path $FblRoot "temp\GroovePanel_review_$timestamp"
Ensure-Dir $StagingRoot
Write-Log "Staging mappe: $StagingRoot"

# ================== PAKKE 1 – CORE PLUGIN SOURCE ==================

# 1) Hele plugin-prosjektet (minus tunge build-artefakter)
$srcPlugin  = Join-Path $ProjectRoot "Groovepanel_handoff\plugin"
$dstPlugin  = Join-Path $StagingRoot "Groovepanel_handoff\plugin"

Safe-Copy -Source $srcPlugin -Destination $dstPlugin -Recurse

# Fjern typiske genererte ting som ikke trengs
$pathsToRemove = @(
    (Join-Path $dstPlugin "build-local"),
    (Join-Path $dstPlugin "build"),
    (Join-Path $dstPlugin "build-logs"),      # vi legger evt inn spesifikke logger i pakke 3
    (Join-Path $dstPlugin "JUCE_ext_latest\builds")
)

foreach ($p in $pathsToRemove) {
    if (Test-Path $p) {
        Remove-Item -Path $p -Recurse -Force
        Write-Log "Fjernet generert/overflødig: $p"
    }
}

# 2) engine/ hvis den finnes
$srcEngine = Join-Path $ProjectRoot "engine"
$dstEngine = Join-Path $StagingRoot "engine"
Safe-Copy -Source $srcEngine -Destination $dstEngine -Recurse

# 3) Root-README
Safe-Copy -Source (Join-Path $ProjectRoot "README.md") `
          -Destination (Join-Path $StagingRoot "README.md")

# 4) Groovepanel-handoff README + STATUS
$srcGpRoot = Join-Path $ProjectRoot "Groovepanel_handoff"
$dstGpRoot = Join-Path $StagingRoot "Groovepanel_handoff"
Ensure-Dir $dstGpRoot

Safe-Copy -Source (Join-Path $srcGpRoot "README.md") `
          -Destination (Join-Path $dstGpRoot "README.md")
Safe-Copy -Source (Join-Path $srcGpRoot "STATUS_EchoGroove.txt") `
          -Destination (Join-Path $dstGpRoot "STATUS_EchoGroove.txt")

# ================== PAKKE 2 – KONTEXT & PRODUKTDOK ==================

$docs = @(
    "core.docx",
    "Po C Plan – Harmonic Architect _ Groove Panel (mvp V0.docx",
    "EPIC_SLO_Manifest.yaml",
    "echo_groove_interactive_wireframes.jsx",
    "Echogroove Token Pack.docx",
    "Echogroove Token Pack2.docx"
)

$docsDest = Join-Path $StagingRoot "docs"
Ensure-Dir $docsDest

foreach ($d in $docs) {
    $src = Join-Path $ProjectRoot $d
    $dst = Join-Path $docsDest  $d
    Safe-Copy -Source $src -Destination $dst
}

# ================== PAKKE 3 – DEBUG, BACKUP & HISTORIKK ==================

$debugDest = Join-Path $StagingRoot "debug"
Ensure-Dir $debugDest

# 1) backup_PRE_FULLROLLBACK_20251115_141935/
Safe-Copy -Source (Join-Path $ProjectRoot "backup_PRE_FULLROLLBACK_20251115_141935") `
          -Destination (Join-Path $debugDest  "backup_PRE_FULLROLLBACK_20251115_141935") -Recurse

# 2) AppProcessor_debug.txt
Safe-Copy -Source (Join-Path $ProjectRoot "AppProcessor_debug.txt") `
          -Destination (Join-Path $debugDest  "AppProcessor_debug.txt")

# 3) GroovePanel_patch_UI_MIDI_20251114_181459.log
Safe-Copy -Source (Join-Path $ProjectRoot "GroovePanel_patch_UI_MIDI_20251114_181459.log") `
          -Destination (Join-Path $debugDest  "GroovePanel_patch_UI_MIDI_20251114_181459.log")

# 4) gp-early-logs (hvis finnes)
Safe-Copy -Source (Join-Path $ProjectRoot "gp-early-logs") `
          -Destination (Join-Path $debugDest  "gp-early-logs") -Recurse

# 5) plugin build-logs (her legger vi dem eksplisitt inn)
Safe-Copy -Source (Join-Path $ProjectRoot "Groovepanel_handoff\plugin\build-logs") `
          -Destination (Join-Path $debugDest  "plugin-build-logs") -Recurse

# ================== BACKUP AV EKSISTERENDE ZIP ==================

if (Test-Path $OutputZip) {
    $backupName = [System.IO.Path]::GetFileNameWithoutExtension($OutputZip) + ".bak_$timestamp" + [System.IO.Path]::GetExtension($OutputZip)
    $backupPath = Join-Path (Join-Path $FblRoot "rollback") $backupName

    Copy-Item -Path $OutputZip -Destination $backupPath -Force
    Write-Log "Tok backup av eksisterende zip: $OutputZip -> $backupPath"
}

# ================== LAG SELVE ZIP-FILEN ==================

Write-Log "Pakker staging-mappen til zip..."

if (Test-Path $OutputZip) {
    Remove-Item -Path $OutputZip -Force
}

Compress-Archive -Path (Join-Path $StagingRoot "*") -DestinationPath $OutputZip -Force

Write-Log "Ferdig laget review-zip: $OutputZip"

# ================== HASH OG SIGNERING AV LOGG ==================

function Get-OrCreate-FBLKeyPair {
    param(
        [string]$KeyDir
    )

    $privPath = Join-Path $KeyDir "fbl_private.xml"
    $pubPath  = Join-Path $KeyDir "fbl_public.xml"

    if ((Test-Path $privPath) -and (Test-Path $pubPath)) {
        Write-Log "Fant eksisterende FBL-nøkkelpar."
        return @{ Private = $privPath; Public = $pubPath }
    }

    Write-Log "Genererer nytt FBL nøkkelpar..."

    $rsa = [System.Security.Cryptography.RSA]::Create(2048)
    $privXml = $rsa.ToXmlString($true)
    $pubXml  = $rsa.ToXmlString($false)

    Set-Content -Path $privPath -Value $privXml
    Set-Content -Path $pubPath  -Value $pubXml

    Write-Log "Lagret FBL private key: $privPath"
    Write-Log "Lagret FBL public  key: $pubPath"

    return @{ Private = $privPath; Public = $pubPath }
}

$keyInfo = Get-OrCreate-FBLKeyPair -KeyDir (Join-Path $FblRoot "security\keys")
$pubKeyPath  = $keyInfo.Public
$privKeyPath = $keyInfo.Private

# Hash loggfilen
$logHashObj = Get-FileHash -Path $LogFile -Algorithm SHA256
$logHash    = $logHashObj.Hash

Write-Log "SHA256 for loggfil: $logHash"

# Signer loggfilen
$logBytes = [System.IO.File]::ReadAllBytes($LogFile)
$privXml  = Get-Content $privKeyPath -Raw
$rsaSign  = [System.Security.Cryptography.RSA]::Create()
$rsaSign.FromXmlString($privXml)

$sigBytes = $rsaSign.SignData(
    $logBytes,
    [System.Security.Cryptography.HashAlgorithmName]::SHA256,
    [System.Security.Cryptography.RSASignaturePadding]::Pkcs1
)

$signatureBase64 = [Convert]::ToBase64String($sigBytes)
$sigPath = Join-Path (Join-Path $FblRoot "security\signatures") ("GroovePanel_review_$timestamp.sig")
Set-Content -Path $sigPath -Value $signatureBase64

Write-Log "Signerte loggfil. Signatur lagret: $sigPath"

# Oppdater TransparencyLog
$entry = [pscustomobject]@{
    Timestamp     = (Get-Date).ToString("o")
    LogPath       = $LogFile
    Hash          = $logHash
    SignaturePath = $sigPath
    PublicKeyPath = $pubKeyPath
}

$entry | ConvertTo-Json -Compress | Add-Content -Path $Transparency
Write-Log "La til TransparencyLog-entry."

Write-Log "=== Script fullført. Review-zip klar. ==="
Write-Host ""
Write-Host "Ferdig! Review-pakken ligger her:" -ForegroundColor Green
Write-Host "  $OutputZip" -ForegroundColor Green
