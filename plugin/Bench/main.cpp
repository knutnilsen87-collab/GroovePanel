#include <chrono>
#include <iostream>
#include <vector>
#include <algorithm>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../Source/AppProcessor.h"
static void fillMidi(juce::MidiBuffer& mb, int frame){
  if (frame % 4 == 0) mb.addEvent(juce::MidiMessage::noteOn(1,36, (juce::uint8)110), 0);
  if (frame % 8 == 0){
    mb.addEvent(juce::MidiMessage::noteOn(1,48,(juce::uint8)90), 0);
    mb.addEvent(juce::MidiMessage::noteOn(1,52,(juce::uint8)80), 0);
    mb.addEvent(juce::MidiMessage::noteOn(1,55,(juce::uint8)78), 0);
  }
}
int main(){
  AppProcessor proc; proc.prepareToPlay(44100.0, 64);
  juce::AudioBuffer<float> buf(2,64);
  const int totalBlocks = 44100 / 64 * 30;
  std::vector<double> times; times.reserve(totalBlocks);
  for (int i=0;i<totalBlocks;i++){
    juce::MidiBuffer mb; fillMidi(mb,i);
    auto t0=std::chrono::high_resolution_clock::now(); proc.processBlock(buf, mb);
    auto t1=std::chrono::high_resolution_clock::now();
    std::chrono::duration<double,std::micro> dt=t1-t0; times.push_back(dt.count());
  }
  std::sort(times.begin(),times.end());
  auto p50=times[times.size()*50/100], p95=times[times.size()*95/100];
  std::cout<<"bench_us_p50="<<p50<<" bench_us_p95="<<p95<<std::endl; return 0;
}