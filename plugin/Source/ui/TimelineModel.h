#pragma once

#include <vector>

// Minimal timeline model used only as a simple container.
// No advanced lane enums / MIDI rendering here.

struct TimelineClip
{
    enum class Lane
    {
        Chords,
        Melody,
        Bass
    };

    Lane   lane      { Lane::Chords };
    double startBeat { 0.0 };
    double lengthBeats { 0.0 };
};

class TimelineModel
{
public:
    const std::vector<TimelineClip>& getClips() const noexcept { return clips; }

    void addClip (const TimelineClip& c)
    {
        clips.push_back (c);
    }

    void clear()
    {
        clips.clear();
    }

private:
    std::vector<TimelineClip> clips;
};
