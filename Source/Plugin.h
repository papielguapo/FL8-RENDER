#pragma once
#include "Render.h"
#include "Language.h"
#include <thread>
class BridgeProcessor final:public juce::AudioProcessor {
public:
 explicit BridgeProcessor(bool testing=false);~BridgeProcessor()override;
 const juce::String getName()const override{return "FL8 RENDER";}
 void prepareToPlay(double,int)override;void releaseResources()override{}
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&)override;
 bool isBusesLayoutSupported(const BusesLayout&)const override;
 bool hasEditor()const override{return true;}juce::AudioProcessorEditor*createEditor()override;
 bool acceptsMidi()const override{return false;}bool producesMidi()const override{return false;}double getTailLengthSeconds()const override{return 0;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}const juce::String getProgramName(int)override{return "FL8 Render";}void changeProgramName(int,const juce::String&)override{}
 void getStateInformation(juce::MemoryBlock&)override;void setStateInformation(const void*,int)override;
 bool setProjectDirectory(const juce::File&);juce::File selectedAudioFile();bool load(const juce::File&);void capture();void stopCapture();void startRender();void stop();void saveSize(int,int,bool flush=false);void setStatus(juce::String);juce::String getStatus();
 struct BatchItem {juce::File source,output;juce::String status="Pendiente",settings;};
 juce::File batchDestination;bool batchTrim=false;
 int getLanguage()const{return selectedLanguage.load();}void setLanguage(int);juce::String text(const juce::String&s)const{return fl8ui::translate(s,getLanguage());}
 void stateChanged(){updateHostDisplay(ChangeDetails{}.withNonParameterStateChanged(true));}
 void addBatch(const juce::Array<juce::File>&);void clearBatch();void startBatch(const juce::File&,bool trim);bool selectBatch(int);std::vector<BatchItem> getBatch();
 juce::CriticalSection lock;std::shared_ptr<bridge::Audio>original,rendered;bridge::Options options;juce::File resultFile,jobFolder,sourceFile,projectDirectory;
 std::atomic<bool>busy{false},cancel{false},recording{false},captureFull{false},playing{false},useB{false},match{true};std::atomic<double>progress{0},hostRate{48000};
 int editorWidth=1100,editorHeight=580;int trimmed=0;std::atomic<double>playPosition{0};double matchGain=1;bool showEngine=false;
private:
 std::shared_ptr<bridge::Audio> previewOriginal,previewRendered;const bridge::Audio*lastPreviewSource=nullptr;double expectedPreviewPosition=0;float lastMonitor[2]{},monitorOffset[2]{};int monitorFadeRemaining=0;bool monitorWasPlaying=false;
 std::atomic<int> selectedLanguage{0};std::vector<BatchItem> batch;std::unique_ptr<juce::PropertiesFile>preferences;juce::File assetsDirectory;juce::String relativeSource,relativeRender;std::thread worker;juce::String status="Carga audio o captura un tramo del DAW.";juce::AudioBuffer<float>captureBuffer;int captured=0;double captureRate=48000;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BridgeProcessor)
};
