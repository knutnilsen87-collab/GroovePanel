#pragma once

#include <juce_core/juce_core.h>

namespace ProgressionLibrary
{
    // Classic I - vi - IV - V (pop / deep house friendly)
    inline juce::StringArray deepHouseClassic()
    {
        return { "I", "vi", "IV", "V" };
    }

    // Minor, more dramatic
    inline juce::StringArray minorEpic()
    {
        return { "i", "VII", "VI", "VII" };
    }

    // Minor cadence-like
    inline juce::StringArray minorCadence()
    {
        return { "ii halfdim", "V", "i" };
    }
}
