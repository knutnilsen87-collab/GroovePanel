#pragma once
#include <juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

// Drop-in helpers for tidligere ValueTree::copyToBinary bruk.
inline void ValueTree_copyToBinary(const juce::ValueTree& t, juce::MemoryBlock& dest)
{
    juce::MemoryOutputStream mos;
    t.writeToStream(mos);
    dest = mos.getMemoryBlock();
}
inline juce::MemoryBlock ValueTree_copyToBinary(const juce::ValueTree& t)
{
    juce::MemoryBlock b;
    ValueTree_copyToBinary(t, b);
    return b;
}
