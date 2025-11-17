#include "KeyIntelligence.h"
static const int majorPC[7] = {0,2,4,5,7,9,11};
static const int minorPC[7] = {0,2,3,5,7,8,10};
static float scoreMode(const std::array<int,12>& h, int tonic, bool major){
  int s=0; for(int i=0;i<7;i++){ s += h[(major?majorPC[i]:minorPC[i] + tonic) % 12]; } return (float)s;
}
KeyEstimate KeyIntelligence::estimate(const std::array<int,12>& h, float bias){
  float best=-1.f; int bt=0; int bm=0;
  for(int t=0;t<12;t++){
    float sMaj = scoreMode(h,t,true);
    float sMin = scoreMode(h,t,false) * (0.9f + 0.2f*bias);
    if(sMaj>best){ best=sMaj; bt=t; bm=0; }
    if(sMin>best){ best=sMin; bt=t; bm=1; }
  }
  int sum=0; for(int v: h) sum+=v;
  float conf = sum? best/(sum*0.9f+1.f):0.f;
  return KeyEstimate{bt,bm,conf};
}

