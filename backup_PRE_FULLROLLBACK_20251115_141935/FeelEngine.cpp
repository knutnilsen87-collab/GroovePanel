#include "FeelEngine.h"
#include <cmath>
#include <cstdint>

// Enkel, deterministisk RNG (0..1)
static float prng01(uint32_t& state)
{
    state = state * 1664525u + 1013904223u;
    return static_cast<float>(state) / 4294967295.0f;
}

// Legger swing / microDelay / jitter på NoteEvent-klipp
void FeelEngine::processClip(std::vector<NoteEvent>& notes, double bpm)
{
    if (notes.empty())
        return;

    if (bpm <= 0.0)
        bpm = 120.0;

    const double secPerBeat = 60.0 / bpm;
    uint32_t rng = g_.seed;

    for (auto& n : notes)
    {
        float beat = n.startBeats;

        // Swing: identisk idé som i GrooveEngine::apply — på 8-dels grid
        double beatTimes2 = static_cast<double>(beat) * 2.0;
        int cell = static_cast<int>(std::floor(beatTimes2));
        bool isOff = (cell % 2) == 1;

        float swingOffsetBeats = 0.0f;
        if (g_.swing > 0.0001f && isOff)
        {
            // flytt offbeats innover mot neste beat – skaler med swing (0..1)
            swingOffsetBeats = g_.swing * 0.5f;
        }

        // Micro delay: ms -> beats
        float microBeats = static_cast<float>((g_.microDelayMs / 1000.0) / secPerBeat);

        // Jitter: uniform i [-jitter*0.5, +jitter*0.5] beats
        float u = prng01(rng);              // 0..1
        float jitterBeats = (u * 2.0f - 1.0f) * (g_.jitter * 0.5f);

        n.startBeats = beat + swingOffsetBeats + microBeats + jitterBeats;
    }
}
