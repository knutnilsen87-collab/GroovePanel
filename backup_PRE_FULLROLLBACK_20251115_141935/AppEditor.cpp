#include "AppEditor.h"

namespace
{
    double getDefaultBpm (AppProcessor& p)
    {
        if (auto* playHead = p.getPlayHead())
        {
            juce::AudioPlayHead::CurrentPositionInfo info;
            if (playHead->getCurrentPosition (info))
                if (info.bpm > 0.0)
                    return info.bpm;
        }

        return 120.0;
    }
}

AppEditor::AppEditor (AppProcessor& p)
    : juce::AudioProcessorEditor (&p),
      processor (p),
      dockView (timelineModel)
{
    setLookAndFeel (&lookAndFeel);
    setSize (1024, 576);
    setWantsKeyboardFocus (true);
    addKeyListener (this);

    midiSettings.bpm = getDefaultBpm (processor);
    midiSettings.ppq = 960;

    addAndMakeVisible (topBar);
    addAndMakeVisible (dockView);
    addAndMakeVisible (exportDrawer);

    setupCallbacks();
}

AppEditor::~AppEditor()
{
    setLookAndFeel (nullptr);
}

void AppEditor::setupCallbacks()
{
    auto& right = dockView.getRight();

    right.onApplyTemplate = [this] (int idx)
    {
        applyTemplate (idx);
        generateBass();
        generateMelody();
        repaint();
    };

    right.onNewProgression = [this]
    {
        newProgression();
        generateBass();
        generateMelody();
        repaint();
    };

    right.onGenerateBass = [this]
    {
        generateBass();
        repaint();
    };

    right.onGenerateMelody = [this]
    {
        generateMelody();
        repaint();
    };

    right.onExportMidi = [this]
    {
        exportAllMidi();
    };

    exportDrawer.onExportAllRequested = [this]
    {
        exportAllMidi();
    };
}

void AppEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    auto grad   = EchoGrooveTheme::LookAndFeel::makeBackgroundGradient (bounds);
    g.setGradientFill (grad);
    g.fillAll();
}

void AppEditor::resized()
{
    auto r = getLocalBounds();

    auto top = r.removeFromTop (52);
    topBar.setBounds (top.reduced (8, 8));

    auto drawerHeight = 52;
    auto drawerArea   = r.removeFromBottom (drawerHeight);
    exportDrawer.setBounds (drawerArea.reduced (8, 8));

    auto centre = r.reduced (8);
    dockView.setBounds (centre);
}

bool AppEditor::keyPressed (const juce::KeyPress& key, juce::Component*)
{
    if (key.getKeyCode() == juce::KeyPress::spaceKey)
    {
        // Let the host handle transport
        return false;
    }

    return false;
}

// ===================================================================
//  Progressions
// ===================================================================

void AppEditor::clearAllLanes()
{
    timelineModel.clearAll();
}

void AppEditor::addChordProgression (const std::vector<juce::String>& roman,
                                     double beatsPerChord)
{
    clearAllLanes();

    double beatPos = 0.0;

    for (const auto& sym : roman)
    {
        TimelineClip clip;
        clip.lane        = TimelineClip::Lane::Chords;
        clip.label       = sym;
        clip.startBeats  = beatPos;
        clip.lengthBeats = beatsPerChord;

        // Chord MIDI placeholder: single root note C3
        juce::MidiMessageSequence seq;
        const int rootNote = 48; // C3
        const double bpm    = midiSettings.bpm;
        const double secondsPerBeat = 60.0 / juce::jmax (bpm, 0.001);

        auto on  = juce::MidiMessage::noteOn  (1, rootNote, 0.9f);
        auto off = juce::MidiMessage::noteOff (1, rootNote);

        on .setTimeStamp (0.0);
        off.setTimeStamp (beatsPerChord * secondsPerBeat);

        seq.addEvent (on);
        seq.addEvent (off);

        clip.midi = seq;

        timelineModel.addClip (clip);
        beatPos += beatsPerChord;
    }
}

void AppEditor::applyTemplate (int index)
{
    std::vector<juce::String> prog;

    switch (index)
    {
        case 0: // I - vi - IV - V
            prog = { "I", "vi", "IV", "V" }; break;
        case 1: // i - VII - VI - VII
            prog = { "i", "VII", "VI", "VII" }; break;
        case 2: // iiø - V - i (minor cadence + repeat)
            prog = { "iiø", "V", "i", "i" }; break;
        default:
            prog = { "I", "V", "vi", "IV" }; break;
    }

    addChordProgression (prog, 4.0); // 4 beats per chord
}

void AppEditor::newProgression()
{
    static int current = 0;
    current = (current + 1) % 4;

    switch (current)
    {
        case 0: applyTemplate (0); break;
        case 1: applyTemplate (1); break;
        case 2: applyTemplate (2); break;
        case 3:
        default:
        {
            std::vector<juce::String> prog = { "I", "III", "vi", "IV" };
            addChordProgression (prog, 4.0);
            break;
        }
    }
}

// ===================================================================
//  Bass & Melody generators (MVP – enkel men musikalsk)
// ===================================================================

void AppEditor::generateBassFromChords (double beatsPerChord)
{
    timelineModel.clearLane (TimelineClip::Lane::Bass);

    const auto& clips = timelineModel.getClips();
    const double bpm  = midiSettings.bpm;
    const double secondsPerBeat = 60.0 / juce::jmax (bpm, 0.001);

    for (const auto& chord : clips)
    {
        if (chord.lane != TimelineClip::Lane::Chords)
            continue;

        TimelineClip bass;
        bass.lane        = TimelineClip::Lane::Bass;
        bass.label       = "Bass";
        bass.startBeats  = chord.startBeats;
        bass.lengthBeats = chord.lengthBeats;

        juce::MidiMessageSequence seq;

        const int rootNote = 36; // C2, placeholder

        auto on1  = juce::MidiMessage::noteOn  (3, rootNote, 0.9f);
        auto off1 = juce::MidiMessage::noteOff (3, rootNote);

        auto on2  = juce::MidiMessage::noteOn  (3, rootNote + 12, 0.75f);
        auto off2 = juce::MidiMessage::noteOff (3, rootNote + 12);

        on1 .setTimeStamp (0.0 * secondsPerBeat);
        off1.setTimeStamp (1.0 * secondsPerBeat);

        on2 .setTimeStamp (3.5 * secondsPerBeat);
        off2.setTimeStamp (4.0 * secondsPerBeat);

        seq.addEvent (on1);  seq.addEvent (off1);
        seq.addEvent (on2);  seq.addEvent (off2);

        bass.midi = seq;
        timelineModel.addClip (bass);
    }
}

void AppEditor::generateMelodyFromChords (double beatsPerChord)
{
    timelineModel.clearLane (TimelineClip::Lane::Melody);

    const auto& clips = timelineModel.getClips();
    const double bpm  = midiSettings.bpm;
    const double secondsPerBeat = 60.0 / juce::jmax (bpm, 0.001);

    for (const auto& chord : clips)
    {
        if (chord.lane != TimelineClip::Lane::Chords)
            continue;

        TimelineClip mel;
        mel.lane        = TimelineClip::Lane::Melody;
        mel.label       = "Melody";
        mel.startBeats  = chord.startBeats;
        mel.lengthBeats = chord.lengthBeats;

        juce::MidiMessageSequence seq;

        const int baseNote = 60; // C4, placeholder lead range

        auto n1on  = juce::MidiMessage::noteOn  (2, baseNote,       0.8f);
        auto n1off = juce::MidiMessage::noteOff (2, baseNote);

        auto n2on  = juce::MidiMessage::noteOn  (2, baseNote + 2,   0.8f);
        auto n2off = juce::MidiMessage::noteOff (2, baseNote + 2);

        auto n3on  = juce::MidiMessage::noteOn  (2, baseNote + 4,   0.8f);
        auto n3off = juce::MidiMessage::noteOff (2, baseNote + 4);

        auto n4on  = juce::MidiMessage::noteOn  (2, baseNote + 7,   0.9f);
        auto n4off = juce::MidiMessage::noteOff (2, baseNote + 7);

        n1on .setTimeStamp (0.0 * secondsPerBeat);
        n1off.setTimeStamp (1.0 * secondsPerBeat);

        n2on .setTimeStamp (1.0 * secondsPerBeat);
        n2off.setTimeStamp (2.0 * secondsPerBeat);

        n3on .setTimeStamp (2.0 * secondsPerBeat);
        n3off.setTimeStamp (3.0 * secondsPerBeat);

        n4on .setTimeStamp (3.0 * secondsPerBeat);
        n4off.setTimeStamp (4.0 * secondsPerBeat);

        seq.addEvent (n1on);  seq.addEvent (n1off);
        seq.addEvent (n2on);  seq.addEvent (n2off);
        seq.addEvent (n3on);  seq.addEvent (n3off);
        seq.addEvent (n4on);  seq.addEvent (n4off);

        mel.midi = seq;
        timelineModel.addClip (mel);
    }
}

void AppEditor::generateBass()
{
    generateBassFromChords (4.0);
}

void AppEditor::generateMelody()
{
    generateMelodyFromChords (4.0);
}

// ===================================================================
//  Export MIDI (chords+melody+bass)
// ===================================================================

void AppEditor::exportAllMidi()
{
    if (timelineModel.empty())
    {
        juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::InfoIcon,
                                                "Export MIDI",
                                                "No clips on the timeline yet.");
        return;
    }

    juce::FileChooser chooser ("Export Groove Panel MIDI",
                               juce::File::getSpecialLocation (juce::File::userDesktopDirectory),
                               "*.mid");

// NOTE: browseForFileToSave removed for JUCE compatibility
        return;

    auto file = chooser.getResult();

    if (TimelineMidiRenderer::renderToMidiFile (timelineModel.getClips(), midiSettings, file))
    {
        juce::String msg;
        msg << "Exported chords + melody + bass to:\n"
            << file.getFullPathName();

        juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::InfoIcon,
                                                "Export MIDI",
                                                msg);
    }
    else
    {
        juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon,
                                                "Export MIDI",
                                                "Export failed (no clips or file error).");
    }
}



void AppEditor::applyNewProgression()
{
    auto& m = processor.timelineClips;
    m.clear();

    juce::StringArray p = { "I", "vi", "IV", "V" };

    int beat = 0;
    for (auto& chord : p)
    {
        TimelineClip c(TimelineClip::Chords, beat, 4);
        juce::MidiMessageSequence seq;
        seq.addEvent(juce::MidiMessage::noteOn(1, 60, (juce::uint8)100), 0.0);
        seq.addEvent(juce::MidiMessage::noteOff(1, 60), 3.9);
        c.sequence = seq;
        m.add(c);
        beat += 4;
    }
}

void AppEditor::generateBassForTimeline()
{
    int beat = 0;
    for (int i = 0; i < 4; i++)
    {
        TimelineClip c(TimelineClip::Bass, beat, 4);
        juce::MidiMessageSequence seq;
        seq.addEvent(juce::MidiMessage::noteOn(2, 36, (juce::uint8)110), 0.0);
        seq.addEvent(juce::MidiMessage::noteOff(2, 36), 3.9);
        c.sequence = seq;
        processor.timelineClips.add(c);
        beat += 4;
    }
}

void AppEditor::generateMelodyForTimeline()
{
    int beat = 0;
    for (int i = 0; i < 4; i++)
    {
        TimelineClip c(TimelineClip::Melody, beat, 4);
        juce::MidiMessageSequence seq;
        seq.addEvent(juce::MidiMessage::noteOn(3, 72, (juce::uint8)90), 0.0);
        seq.addEvent(juce::MidiMessage::noteOff(3, 72), 3.9);
        c.sequence = seq;
        processor.timelineClips.add(c);
        beat += 4;
    }
}
