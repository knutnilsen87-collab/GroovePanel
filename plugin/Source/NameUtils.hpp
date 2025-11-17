#pragma once


#include <string>


static inline const char* pcName(int pc){


  static const char* N[12] = {"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};


  return N[(pc%12+12)%12];


}


static inline const char* qName(int q){


  switch(q){ case 0: return "maj"; case 1: return "min"; case 2: return "dom"; case 3: return "dim"; case 4: return "h-dim"; default: return "?"; }


}





