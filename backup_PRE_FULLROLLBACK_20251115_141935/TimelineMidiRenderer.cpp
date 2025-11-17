#include "TimelineMidiRenderer.h"

namespace
{
    int laneToMidiChannel (TimelineClip::Lane lane)
    {
        switch (lane)
        {
            case TimelineClip::Lane::Chords: return 1;
            case TimelineClip::Lane::Melody: return 2;
            case TimelineClip::Lane::Bass:   return 3;
            default:                         return 1;
        }
    }

    double beatsToSeconds (double beats, double bpm)
    {
        // 1 beat = 60/bpm seconds
        return beats * (60.0 / juce::jmax (bpm, 0.001));
    }
}

void TimelineMidiRenderer::appendClipsToSequence (const TimelineModel::ClipList& clips,
                                                  const TimelineMidiSettings& settings,
                                                  juce::MidiMessageSequence& out)
{
    const double bpm = settings.bpm;
    const int ppq    = settings.ppq;

    for (const auto& clip : clips)
    {
        const int channel = laneToMidiChannel (clip.lane);

        for (int i = 0; i < clip.midi.getNumEvents(); ++i)
        {
            const auto* ev  = clip.midi.getEventPointer (i);
            const auto  msg = ev->message;

            const double clipBeatOffset = clip.startBeats;
            const double secondsPerBeat = 60.0 / juce::jmax (bpm, 0.001);
            const double msgBeats       = msg.getTimeStamp() / secondsPerBeat;
            const double totalBeats     = clipBeatOffset + msgBeats;

            const double seconds = beatsToSeconds (totalBeats, bpm);
            const double ticks   = seconds * (bpm / 60.0) * ppq;

            auto m = msg;
            m.setChannel (channel);
            m.setTimeStamp (ticks);

            out.addEvent (m);
        }
    }

    out.updateMatchedPairs();
}

bool TimelineMidiRenderer::renderToMidiFile (const TimelineModel::ClipList& clips,
                                             const TimelineMidiSettings& settings,
                                             const juce::File& targetFile)
{
    if (clips.empty())
        return false;

    juce::MidiMessageSequence seq;
    appendClipsToSequence (clips, settings, seq);

    juce::MidiFile mf;
    mf.setTicksPerQuarterNote (settings.ppq);
    mf.addTrack (seq);

    juce::FileOutputStream out (targetFile);
    if (! out.openedOk())
        return false;

    mf.writeTo (out);
    return true;
}
