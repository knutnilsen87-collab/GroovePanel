#pragma once


#include "types.hpp"


#include <array>


class KeyIntelligence {


public:


  KeyEstimate estimate(const std::array<int,12>& midiHist, float genreBias /*0..1*/);


};





