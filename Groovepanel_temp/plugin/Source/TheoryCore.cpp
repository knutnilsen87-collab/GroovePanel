#include <vector>
#include "TheoryCore.h"
static ChordSymbol make(int root, ChordQuality q){ return ChordSymbol{root,q,0}; }
std::vector<ChordSymbol> TheoryCore::suggestBorrowed(const KeyEstimate& k){
  std::vector<ChordSymbol> out; int t=k.tonic;
  if(k.mode==0){ out.push_back(make((t+10)%12, Q_MAJ)); out.push_back(make((t+8)%12, Q_MAJ)); out.push_back(make(t, Q_MIN)); }
  else { out.push_back(make((t+5)%12, Q_DOM)); out.push_back(make((t+3)%12, Q_MAJ)); out.push_back(make((t+10)%12, Q_MAJ)); }
  return out;
}
std::vector<NoteEvent> TheoryCore::voiceLead(const std::vector<ChordSymbol>&){ return {}; }
std::string TheoryCore::explain(const KeyEstimate& k, const ChordSymbol& c){
  const char* q[] = {"maj","min","dom","dim","h-dim"};
  return std::string("Borrowed chord: root PC ")+std::to_string(c.root)+" "+q[c.quality]+(k.mode==0? " over major key":" over minor key");
}


