# ====================================================================
# patch_DockPanelsView.ps1
# Lager/overskriver DockPanelsView.h og DockPanelsView.cpp
# og kjører build for GroovePanelFX_VST3
# ====================================================================

\Stop = "Stop"

# --- 1. Sett rotmappe til prosjektet ditt ---------------------------
# Endre denne hvis prosjektet ikke ligger her:
\F:\Groovepanel = "F:\Groovepanel"

\ = Join-Path \F:\Groovepanel "plugin"
\F:\Groovepanel\plugin\Source\ui     = Join-Path \ "Source\ui"

if (!(Test-Path \)) {
    throw "Fant ikke plugin-mappen på: \"
}
if (!(Test-Path \F:\Groovepanel\plugin\Source\ui)) {
    New-Item -ItemType Directory -Path \F:\Groovepanel\plugin\Source\ui -Force | Out-Null
}

# --- 2. Logging -----------------------------------------------------
\F:\Groovepanel\plugin\patch_logs = Join-Path \ "patch_logs"
if (!(Test-Path \F:\Groovepanel\plugin\patch_logs)) {
    New-Item -ItemType Directory -Path \F:\Groovepanel\plugin\patch_logs -Force | Out-Null
}
\20251116_011255 = Get-Date -Format "yyyyMMdd_HHmmss"
\F:\Groovepanel\plugin\patch_logs\DOCKPANELS_STUB_20251116_011255.txt = Join-Path \F:\Groovepanel\plugin\patch_logs "DockPanelsView_patch_\20251116_011255.txt"

function Write-Log {
    param(
        [string]\
    )
    \ = Get-Date -Format "yyyy-MM-dd HH:mm:ss"
    \ = "[\] \"
    Write-Host \
    Add-Content -Path \F:\Groovepanel\plugin\patch_logs\DOCKPANELS_STUB_20251116_011255.txt -Value \
}

Write-Log "Starter patch av DockPanelsView.* i \F:\Groovepanel\plugin\Source\ui"

# --- 3. Innhold til DockPanelsView.h --------------------------------
\ = Join-Path \F:\Groovepanel\plugin\Source\ui "DockPanelsView.h"
\ = @'
#pragma once
#include <JuceHeader.h>
#include "TimelineModel.h"
#include "CenterTimelineComponent.h"

// Future panels can be added here, for example:
// #include "ChordBrowserComponent.h"
// #include "InspectorPanel.h"

class DockPanelsView : public juce::Component
{
public:
    explicit DockPanelsView(TimelineModel& model)
        : timelineModel(model),
          centerTimeline(model)
    {
        addAndMakeVisible(centerTimeline);
        setSize(1200, 700);
    }

    ~DockPanelsView() override = default;

    void resized() override
    {
        auto area = getLocalBounds();
        centerTimeline.setBounds(area); // Fullscreen for now
    }

    CenterTimelineComponent& getTimelineComponent() { return centerTimeline; }

private:
    TimelineModel&           timelineModel;
    CenterTimelineComponent  centerTimeline;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DockPanelsView)
};
'@

Write-Log "Skriver DockPanelsView.h -> \"
Set-Content -Path \ -Value \ -Encoding UTF8

# --- 4. Innhold til DockPanelsView.cpp ------------------------------
\ = Join-Path \F:\Groovepanel\plugin\Source\ui "DockPanelsView.cpp"
\#include "DockPanelsView.h"

// All implementation is inline in the header for this stub version. = @'
#include "DockPanelsView.h"

DockPanelsView::DockPanelsView(TimelineModel& model)
    : timelineModel(model),
      centerTimeline(model)
{
    addAndMakeVisible(centerTimeline);
}

DockPanelsView::~DockPanelsView() = default;

void DockPanelsView::resized()
{
    auto area = getLocalBounds();
    centerTimeline.setBounds(area);
}
'@

Write-Log "Skriver DockPanelsView.cpp -> \"
Set-Content -Path \ -Value \#include "DockPanelsView.h"

// All implementation is inline in the header for this stub version. -Encoding UTF8

Write-Log "Ferdig med å skrive DockPanelsView-filer."

# --- 5. Kjør build (valgfritt, men kjekt) ---------------------------
Write-Log "Starter build: GroovePanelFX_VST3 (Release, preset msvc-x64)"

Push-Location \
try {
    \ = "cmake --build --preset msvc-x64 --config Release --target GroovePanelFX_VST3"
    Write-Log "Kommando: \"
    & cmake --build --preset msvc-x64 --config Release --target GroovePanelFX_VST3
    if (\1 -eq 0) {
        Write-Log "Build OK: GroovePanelFX_VST3 bygget uten feil."
    }
    else {
        Write-Log "Build feilet med kode \1. Sjekk output over."
    }
}
catch {
    Write-Log "UNNTAK under build: \"
    throw
}
finally {
    Pop-Location
}

Write-Host ""
Write-Host "Patch ferdig. Logg ligger her: \F:\Groovepanel\plugin\patch_logs\DOCKPANELS_STUB_20251116_011255.txt" -ForegroundColor Cyan
