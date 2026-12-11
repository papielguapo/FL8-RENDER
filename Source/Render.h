#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include <functional>
namespace bridge {
struct Audio {juce::AudioBuffer<float> samples; double rate=48000; juce::String name;};
struct Options {juce::File installation,projectDirectory;int quality=1, mode=0, bits=32;double rate=48000;bool showEngine=false,normalizeInput=false,normalizeOutput=false,freshProfile=false;double inputGain=1;};
struct Result {juce::File file,folder;std::shared_ptr<Audio> audio;int trimmed=0;juce::String error;};
double normalizationGain(double peak);
void trimOneShot(Audio&);
inline constexpr int templateCount=32;
juce::String templateName(int);
juce::File findPortableFL8();
juce::File findFL8();
juce::Result readAudio(const juce::File&,Audio&);
juce::Result writeAudio(const juce::File&,const Audio&,int bits=32);
juce::Result createProject(const juce::File& templateFile,const juce::File& input,const juce::File& output,int mode);
int alignmentDelay(const Audio& source,const Audio& rendered);
Result render(const Audio&,const Options&,std::atomic<bool>& cancel,std::atomic<double>& progress,const std::function<void(juce::String)>& status,double progressOffset=0,double progressScale=1);
}
