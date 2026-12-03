/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

static const juce::Identifier sampleFileKey { "sampleFile" };

//==============================================================================
TrefferWischHartAudioProcessor::TrefferWischHartAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(
          BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
              .withInput("Input", juce::AudioChannelSet::stereo(), true)
                      #endif
              .withOutput("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
              ),
               params(apvts)
#endif
{
  wavesetData.registerFormats();

  // initialize the Playheads
  Playheads.reserve(128);
  for (int i = 0; i < 128; ++i)
    Playheads.emplace_back(Playhead(wavesetData));
}

TrefferWischHartAudioProcessor::~TrefferWischHartAudioProcessor()
{
}

//==============================================================================
const juce::String TrefferWischHartAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TrefferWischHartAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool TrefferWischHartAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool TrefferWischHartAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double TrefferWischHartAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TrefferWischHartAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int TrefferWischHartAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TrefferWischHartAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String TrefferWischHartAudioProcessor::getProgramName (int index)
{
    return {};
}

void TrefferWischHartAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
// My Methods

bool TrefferWischHartAudioProcessor::updateWavesetData(const juce::File &file) {
    bool isLoadSuccessful = wavesetData.loadFile(file);

    if (isLoadSuccessful)
        apvts.state.setProperty(sampleFileKey, file.getFullPathName(), nullptr);

    return isLoadSuccessful;
}

std::shared_ptr<const juce::AudioBuffer<float>> TrefferWischHartAudioProcessor::getSampleBuffer() {
    return wavesetData.passSampleBuffer();
}

double TrefferWischHartAudioProcessor::getFileSampleRate() {
    return wavesetData.passFileSampleRate();

}

juce::AudioFormatManager& TrefferWischHartAudioProcessor::getFormatManager() {
    return wavesetData.passFormatManager();
}

juce::MidiKeyboardState& TrefferWischHartAudioProcessor::getKeyboardState() noexcept { return keyboardState; }

//==============================================================================
void TrefferWischHartAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    params.prepareToPlay(sampleRate);
    params.reset();
}

void TrefferWischHartAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool TrefferWischHartAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void TrefferWischHartAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    keyboardState.processNextMidiBuffer(midiMessages, 0,
                                            buffer.getNumSamples(), true);

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    params.update();

    auto *channelDataL = buffer.getWritePointer(0);
    auto *channelDataR = buffer.getWritePointer(1);

    for (int i = 0; i < buffer.getNumSamples(); i++) {
      params.smoothen();
      // handles Midi Messages for the Playheads
      for (const auto metadata : midiMessages) {

        const auto message = metadata.getMessage();

        if (metadata.samplePosition == i) {
          if (message.isNoteOn()) {
            Playheads[message.getNoteNumber()].receiveNoteOn(message.getNoteNumber());
          }
          if (message.isNoteOff()) {
            Playheads[message.getNoteNumber()].receiveNoteOff();
          }
        }
      }

      // Handles dsp for Playheads
      for (auto& playhead : Playheads) {
        if (playhead.getIsActive()) {
          float sample = playhead.processSample(params.step);
          channelDataL[i] += sample;
          channelDataR[i] += sample;
        }
      }

      // last oprations on the sample
      channelDataL[i] *= params.gain;
      channelDataR[i] *= params.gain;
    }
}


//==============================================================================
bool TrefferWischHartAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* TrefferWischHartAudioProcessor::createEditor()
{
    return new TrefferWischHartAudioProcessorEditor (*this);
}

//==============================================================================
void TrefferWischHartAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    copyXmlToBinary(*apvts.copyState().createXml(), destData);
}

void TrefferWischHartAudioProcessor::setStateInformation(
    const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary(data, sizeInBytes);

    if (xml == nullptr || !xml->hasTagName(apvts.state.getType()))
        return;

    auto restoredState = juce::ValueTree::fromXml(*xml);
    const auto savedPath =
        restoredState.getProperty(sampleFileKey).toString();

    apvts.replaceState(restoredState);

    if (savedPath.isEmpty())
        return; // Clear any previously loaded sample here if needed.

    const juce::File file(savedPath);
    if (!file.existsAsFile())
        return; // Keep the saved path so you can report/retry the missing file.
                //
    updateWavesetData(file);
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TrefferWischHartAudioProcessor();
}
