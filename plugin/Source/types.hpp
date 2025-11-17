#pragma once


#include <vector>


#include <array>


#include <cstdint>





struct NoteEvent { int pitch; float startBeats; float durBeats; int velocity; };


enum ChordQuality : int { Q_MAJ=0, Q_MIN=1, Q_DOM=2, Q_DIM=3, Q_HDIM=4 };


struct ChordSymbol { int root; int quality; int extensionsMask; };


struct KeyEstimate { int tonic; int mode /*0=major,1=minor*/; float confidence; };


struct GrooveParams { float swing; float jitter; float microDelayMs; uint32_t seed; };





enum CommandType : uint32_t { kSetKey=1, kSetChordSeq=2, kSetGroove=3, kPlayClip=4, kStop=5, kSetTempo=6 };


struct CommandHeader { uint32_t type; uint32_t size; uint64_t tsHost; };





struct EngineState {


  KeyEstimate key;


  GrooveParams groove;


  std::vector<ChordSymbol> chords;


};





