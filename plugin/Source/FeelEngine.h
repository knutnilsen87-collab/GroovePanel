#pragma once


#include "compat/JuceCompat.h"types.hpp""


#include <vector>


class FeelEngine {


public:


    void set(const GrooveParams& g){ g_ = g; }


    void processClip(std::vector<NoteEvent>& notes, double bpm);


private:


    GrooveParams g_{0.0f,0.0f,0.0f,12345};


};












