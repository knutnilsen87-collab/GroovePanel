#pragma once

#include <vector>
#include "types.hpp"

class FeelEngine
{
public:
    // Prosesserer et noteklipps "feel" offline (swing/jitter/micro-delay)
    void processClip(std::vector<NoteEvent>& notes, double bpm);

    // Groove-parametre (swing/jitter/micro/m.m.), definert i types.hpp
    GrooveParams g_{ 0.0f, 0.0f, 0.0f, 12345 };
};
