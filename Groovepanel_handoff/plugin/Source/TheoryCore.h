#pragma once


#include "types.hpp"


#include <vector>


#include <string>


class TheoryCore {


public:


  std::vector<ChordSymbol> suggestBorrowed(const KeyEstimate& k);


  std::vector<NoteEvent> voiceLead(const std::vector<ChordSymbol>& seq);


  std::string explain(const KeyEstimate& k, const ChordSymbol& c);


};





