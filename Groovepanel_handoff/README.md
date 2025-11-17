# Groove Panel – VST3 PoC (rich scaffolding)
Inkluderer: RT-sikker meldingsbro, GrooveEngine (swing/jitter/micro-delay), KeyIntelligence (MIDI histogram), TheoryCore (borrowed chords + voice-leading stub), testklipp, SLO-manifest, tokens.

## Bygg (manuelt, trygt)
1) Installer JUCE lokalt.
2) Åpne plugin/CMakeLists.txt og sett JUCE_DIR til din JUCE-mappe.
3) CMake configure + build. (Vi gjør ingen FetchContent / nett-kall i dette repoet.)

## Testklipp & benchmark
- Tre JSON-klipp i 	ests/midi/.
- scripts/run-benchmarks.ps1 er stub som kjører når bench-target legges til.