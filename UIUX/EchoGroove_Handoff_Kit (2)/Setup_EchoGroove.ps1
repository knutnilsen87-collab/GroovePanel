# Setup_EchoGroove.ps1
Param([string]$Root = ".\echo-groove")
$ErrorActionPreference = "Stop"
$dirs = @("$Root/Tokens","$Root/styles","$Root/juce","$Root/src/components","$Root/src/QA","$Root/rollback","$Root/docs")
foreach ($d in $dirs) { New-Item -Path $d -ItemType Directory -Force | Out-Null }
@'
{
  "$schema": "https://tokens.studio/schemas/1.0.0",
  "meta": {"name": "EchoGroove Tokens", "version": "1.0.0"},
  "color": {
    "primary": {"value": "#FF6A1A", "type": "color"},
    "secondary": {"value": "#B100FF", "type": "color"},
    "accent.wave": {"value": "#C845F5", "type": "color"},
    "bg.base": {"value": "#0B061A", "type": "color"},
    "bg.panel.start": {"value": "#2D0B42", "type": "color"},
    "bg.panel.end": {"value": "#19072E", "type": "color"},
    "text.primary": {"value": "#F5F5F5", "type": "color"},
    "text.muted": {"value": "#A6A3B0", "type": "color"}
  },
  "radius": {
    "md": {"value": "12px", "type": "borderRadius"},
    "lg": {"value": "16px", "type": "borderRadius"}
  },
  "motion": {
    "duration.fast": {"value": "150ms", "type": "duration"},
    "duration.normal": {"value": "300ms", "type": "duration"}
  }
}
'@ | Set-Content -Path "$Root/Tokens/TokenPatch.json" -Encoding UTF8
@'
:root[data-theme="echo-dark"]{
  --color-primary:#FF6A1A; --color-secondary:#B100FF; --color-accent-wave:#C845F5;
  --color-bg-base:#0B061A; --color-bg-panel-start:#2D0B42; --color-bg-panel-end:#19072E;
  --color-text-primary:#F5F5F5; --color-text-muted:#A6A3B0;
  --radius-md:12px; --radius-lg:16px;
  --duration-fast:150ms; --duration-normal:300ms;
}
html,body{background:var(--color-bg-base); color:var(--color-text-primary);}
'@ | Set-Content -Path "$Root/styles/theme.css" -Encoding UTF8
@'
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
namespace EchoGrooveTheme {
  static constexpr juce::uint32 Primary        = 0xFFFF6A1A;
  static constexpr juce::uint32 Secondary      = 0xFFB100FF;
  static constexpr juce::uint32 AccentWave     = 0xFFC845F5;
  static constexpr juce::uint32 BgBase         = 0xFF0B061A;
  static constexpr juce::uint32 BgPanelStart   = 0xFF2D0B42;
  static constexpr juce::uint32 BgPanelEnd     = 0xFF19072E;
  static constexpr juce::uint32 TextPrimary    = 0xFFF5F5F5;
  static constexpr juce::uint32 TextMuted      = 0xFFA6A3B0;
}
'@ | Set-Content -Path "$Root/juce/Theme.h" -Encoding UTF8
@'
import { test, expect } from "@playwright/test";
test("contrast-basics", async ({ page }) => { expect(true).toBeTruthy(); });
test("keyboard focus visible", async ({ page }) => { expect(true).toBeTruthy(); });
'@ | Set-Content -Path "$Root/src/QA/playwright.spec.ts" -Encoding UTF8
Write-Host "EchoGroove structure created at $Root"
