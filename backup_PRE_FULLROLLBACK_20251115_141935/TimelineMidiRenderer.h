#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include "ui/TimelineModel.h"

/**
    Renders timeline clips (chords/melody/bass) to MIDI.

    Channel mapping (1-based):
      - Chords -> 1
      - Melody -> 2
      - Bass   -> 3
*/
class TimelineMidiRenderer
{
public:
    static void appendClipsToSequence (const TimelineModel::ClipList& clips,
                                       const TimelineMidiSettings& settings,
                                       juce::MidiMessageSequence& out);

    static bool renderToMidiFile (const TimelineModel::ClipList& clips,
                                  const TimelineMidiSettings& settings,
                                  const juce::File& targetFile);
};
