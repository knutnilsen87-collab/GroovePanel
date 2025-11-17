#include "TheoryCore.h"
#include <vector>
#include <string>
#include <cmath>

// Hjelper: bygg ChordSymbol (root + quality)
static ChordSymbol makeChord(int root, ChordQuality q)
{
    ChordSymbol c;
    c.root    = root;
    c.quality = q;
    return c;
}

// ------------------------------------------------------------
// suggestBorrowed: enkel mode mixture basert på originalideen din
// ------------------------------------------------------------
std::vector<ChordSymbol> TheoryCore::suggestBorrowed(const KeyEstimate& k)
{
    std::vector<ChordSymbol> out;
    int t = k.tonic;

    if (k.mode == 0)
    {
        // Major: lån bVII, bVI, i
        out.push_back(makeChord((t + 10) % 12, Q_MAJ));
        out.push_back(makeChord((t +  8) % 12, Q_MAJ));
        out.push_back(makeChord(t,              Q_MIN));
    }
    else
    {
        // Minor: lån IV, bIII, bVII (dominantaktig)
        out.push_back(makeChord((t + 5) % 12, Q_DOM));
        out.push_back(makeChord((t + 3) % 12, Q_MAJ));
        out.push_back(makeChord((t + 10)% 12, Q_MAJ));
    }

    return out;
}

// ------------------------------------------------------------
// voiceLead: enkel 3-stemt voicing rundt C3/C4
// ------------------------------------------------------------
std::vector<NoteEvent> TheoryCore::voiceLead(const std::vector<ChordSymbol>& seq)
{
    std::vector<NoteEvent> out;
    if (seq.empty())
        return out;

    int currentRootMidi = 60;   // start rundt C4
    float beat = 0.0f;

    for (const auto& ch : seq)
    {
        int pc = ((ch.root % 12) + 12) % 12;
        int rootMidi = 48 + pc; // rundt C3

        while (std::abs(rootMidi - currentRootMidi) > 6)
            rootMidi += (rootMidi < currentRootMidi) ? 12 : -12;

        currentRootMidi = rootMidi;

        int third = (ch.quality == Q_MIN ? 3 : 4);
        int fifth = 7;

        NoteEvent n1{ rootMidi,           beat, 1.0f, 100 };
        NoteEvent n2{ rootMidi + third,   beat, 1.0f, 100 };
        NoteEvent n3{ rootMidi + fifth,   beat, 1.0f, 100 };

        out.push_back(n1);
        out.push_back(n2);
        out.push_back(n3);

        beat += 1.0f;
    }

    return out;
}

// ------------------------------------------------------------
// explain: tekstforklaring på chord i key
// ------------------------------------------------------------
std::string TheoryCore::explain(const KeyEstimate& k, const ChordSymbol& c)
{
    const char* qnames[] = { "maj", "min", "dom", "dim", "h-dim" };

    int rootPc  = ((c.root  % 12) + 12) % 12;
    int tonicPc = ((k.tonic % 12) + 12) % 12;

    std::string mode = (k.mode == 0 ? "major" : "minor");

    std::string text = "Borrowed chord: root PC " + std::to_string(rootPc)
                     + " (" + qnames[(int)c.quality] + ") over tonic PC "
                     + std::to_string(tonicPc) + " in " + mode + " key";

    return text;
}
