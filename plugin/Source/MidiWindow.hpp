#pragma once


#include <juce_audio_basics/juce_audio_basics.h>


#include <array>


struct MidiWindow {


  std::array<int,12> pcHist{}; // pitch-class histogram


  void clear(){ pcHist.fill(0); }


  void ingest(const juce::MidiBuffer& midi){


    for (const auto meta : midi){


      auto msg = meta.getMessage();


      if (msg.isNoteOn()) {


        int pc = msg.getNoteNumber() % 12;


        pcHist[(size_t)pc] += 1;


      }


    }


  }


};





