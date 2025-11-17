#pragma once

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <vector>
#include <algorithm>

/**
    Simple timeline model for Groove Panel.

    - Clips live in "lanes": Chords, Melody, Bass
    - All positions in beats (host-agnostic)
    - MIDI data: juce::MidiMessageSequence per clip
*/
struct TimelineClip
{
    enum class Lane
    {
        Chords = 0,
        Melody,
        Bass
    };

    Lane lane          { Lane::Chords };
    juce::String label { "Clip" };
    double startBeats  { 0.0 };   // absolute beats
    double lengthBeats { 1.0 };   // duration in beats

    juce::MidiMessageSequence midi;
};

struct TimelineMidiSettings
{
    double bpm { 120.0 };
    int    ppq { 960 }; // pulses per quarter note
};

class TimelineModel
{
public:
    using ClipList = std::vector<TimelineClip>;

    const ClipList& getClips() const noexcept { return clips; }

    void clearAll()
    {
        clips.clear();
    }

    void clearLane (TimelineClip::Lane lane)
    {
        clips.erase (std::remove_if (clips.begin(), clips.end(),
                                     [lane] (const TimelineClip& c)
                                     {
                                         return c.lane == lane;
                                     }),
                     clips.end());
    }

    void addClip (const TimelineClip& clip)
    {
        clips.push_back (clip);
    }

    bool empty() const noexcept { return clips.empty(); }

private:
    ClipList clips;
};


struct TimelineClip {
    enum Lane { Chords, Melody, Bass };

    Lane lane;
    int startBeat;
    int lengthBeats;
    juce::MidiMessageSequence sequence;

    TimelineClip(Lane l, int s, int len) : lane(l), startBeat(s), lengthBeats(len) {}
};
