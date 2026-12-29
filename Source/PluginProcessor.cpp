#include "PluginProcessor.h"
#include "PluginEditor.h"

const std::array<const char*, BarloPadishahCobraAudioProcessor::kNumBands>
BarloPadishahCobraAudioProcessor::kBandParamIDs = {
    "band100", "band200", "band400", "band800", "band1600", "band3200", "band6400"
};

const std::array<const char*, BarloPadishahCobraAudioProcessor::kNumBands>
BarloPadishahCobraAudioProcessor::kBandLabels = {
    "100", "200", "400", "800", "1.6k", "3.2k", "6.4k"
};

BarloPadishahCobraAudioProcessor::BarloPadishahCobraAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    vol1Param      = apvts.getRawParameterValue ("vol1");
    rotaryParam    = apvts.getRawParameterValue ("rotaryPos");
    vol2Param      = apvts.getRawParameterValue ("vol2");
    bassParam      = apvts.getRawParameterValue ("bass");
    midParam       = apvts.getRawParameterValue ("middle");
    trebParam      = apvts.getRawParameterValue ("treble");
    cutParam       = apvts.getRawParameterValue ("cut");
    masterParam    = apvts.getRawParameterValue ("master");
    outDbParam     = apvts.getRawParameterValue ("outDb");

    inputHiParam    = apvts.getRawParameterValue ("inputHi");
    v1TubeParam     = apvts.getRawParameterValue ("v1Tube");
    preRouteParam   = apvts.getRawParameterValue ("preRoute");
    cathodeCapParam = apvts.getRawParameterValue ("cathodeCap");
    eqBypassParam   = apvts.getRawParameterValue ("eqBypass");
    piModeParam     = apvts.getRawParameterValue ("piMode");
    powerModeParam  = apvts.getRawParameterValue ("powerMode");
    rectSSParam     = apvts.getRawParameterValue ("rectSS");
    hiBPlusParam    = apvts.getRawParameterValue ("hiBPlusTap");
    activeParam     = apvts.getRawParameterValue ("active");

    osModeParam     = apvts.getRawParameterValue ("osMode");
    autoHqParam     = apvts.getRawParameterValue ("autoHqRender");

    ge7RouteParam   = apvts.getRawParameterValue ("ge7Route");
    shelfRouteParam = apvts.getRawParameterValue ("shelfRoute");
    for (int i = 0; i < kNumBands; ++i)
        bandParams[static_cast<size_t> (i)] = apvts.getRawParameterValue (kBandParamIDs[static_cast<size_t> (i)]);
    ge7LevelParam   = apvts.getRawParameterValue ("ge7Level");
    shelfLowParam   = apvts.getRawParameterValue ("shelfLow666");
    shelfHighParam  = apvts.getRawParameterValue ("shelfHigh666");
}

juce::AudioProcessorValueTreeState::ParameterLayout BarloPadishahCobraAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto ampRange = juce::NormalisableRange<float> (1.0f, 10.0f, 0.05f);
    auto outRange = juce::NormalisableRange<float> (-24.0f, 12.0f, 0.1f);
    auto eqRange  = juce::NormalisableRange<float> (-15.0f, 15.0f, 0.1f);

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("vol1", 1), "Volume 1", ampRange, 6.0f));
    params.push_back (std::make_unique<juce::AudioParameterInt> (
        juce::ParameterID ("rotaryPos", 1), "Rotary Voicing (1-6)", 1, 6, 4));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("vol2", 1), "Volume 2 (Par/Casc)", ampRange, 5.5f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("bass", 1), "Bass", ampRange, 5.5f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("middle", 1), "Middle", ampRange, 6.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("treble", 1), "Treble", ampRange, 6.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("cut", 1), "Cut", ampRange, 2.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("master", 1), "Master", ampRange, 10.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("outDb", 1), "Output Level", outRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("inputHi", 1), "Input HI/LO", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("v1Tube", 1),
        "V1 Preamp Tube",
        juce::StringArray { "EF86", "5879", "12AX7 //" },
        0)); // Default: EF86

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("preRoute", 1),
        "Preamp Routing",
        juce::StringArray { "SINGLE", "PARALLEL", "CASCADE" },
        0)); // Default: SINGLE

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("cathodeCap", 1),
        "V1 Cathode Bypass Cap",
        juce::StringArray { "0.68 uF", "2.2 uF", "22 uF" },
        1)); // Default: 2.2 uF

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("eqBypass", 1), "EQ Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("piMode", 1),
        "Phase Inverter",
        juce::StringArray { "LTP", "CATHODYNE", "PARAPHASE" },
        0)); // Default: LTP

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("powerMode", 1),
        "Power Stage (Cathode Bias)",
        juce::StringArray { "18W 2xEL84", "30W 4xEL84", "30W 2x5881", "36W 2xEL34" },
        3)); // Default: 36W 2xEL34 (Padishah Cobra Signature!)

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("rectSS", 1), "Rectifier Tube / SS", false)); // Default: Tube (GZ34/EZ81)

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("hiBPlusTap", 1), "B+ Tap 400V / 450V (5881/EL34)", false)); // Default: 400V

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("active", 1), "Amp Active", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("osMode", 1),
        "Live Oversampling",
        juce::StringArray { "2x", "4x", "8x" },
        0));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("autoHqRender", 1), "Auto 8x Mixdown", true));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("ge7Route", 1),
        "GE-7 Routing",
        juce::StringArray { "OFF", "PRE", "POST" },
        1));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("shelfRoute", 1),
        "666 Hz Shelf Routing",
        juce::StringArray { "OFF", "PRE", "POST" },
        2));

    for (int i = 0; i < kNumBands; ++i)
    {
        params.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID (kBandParamIDs[static_cast<size_t> (i)], 1),
            juce::String (kBandLabels[static_cast<size_t> (i)]) + " Hz",
            eqRange,
            0.0f,
            juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("ge7Level", 1), "GE-7 Level", eqRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfLow666", 1), "Low Shelf <666 Hz", eqRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfHigh666", 1), "High Shelf >666 Hz", eqRange, 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    return { params.begin(), params.end() };
}

bool BarloPadishahCobraAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainOut == mainIn;
}

void BarloPadishahCobraAudioProcessor::resetSmoothersForRate (double osRate)
{
    smoothVol1.reset   (osRate, 0.015);
    smoothVol1.setCurrentAndTargetValue   ((vol1Param->load()   - 1.0f) / 9.0f);

    smoothVol2.reset   (osRate, 0.015);
    smoothVol2.setCurrentAndTargetValue   ((vol2Param->load()   - 1.0f) / 9.0f);

    smoothBass.reset   (osRate, 0.015);
    smoothBass.setCurrentAndTargetValue   ((bassParam->load()   - 1.0f) / 9.0f);

    smoothMid.reset    (osRate, 0.015);
    smoothMid.setCurrentAndTargetValue    ((midParam->load()    - 1.0f) / 9.0f);

    smoothTreb.reset   (osRate, 0.015);
    smoothTreb.setCurrentAndTargetValue   ((trebParam->load()   - 1.0f) / 9.0f);

    smoothCut.reset    (osRate, 0.015);
    smoothCut.setCurrentAndTargetValue    ((cutParam->load()    - 1.0f) / 9.0f);

    smoothMaster.reset (osRate, 0.015);
    smoothMaster.setCurrentAndTargetValue ((masterParam->load() - 1.0f) / 9.0f);

    smoothOutGain.reset (osRate, 0.015);
    smoothOutGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outDbParam->load()));

    for (int i = 0; i < kNumBands; ++i)
    {
        auto& sm = smoothBandDb[static_cast<size_t> (i)];
        sm.reset (osRate, 0.015);
        sm.setCurrentAndTargetValue (bandParams[static_cast<size_t> (i)]->load());
    }

    smoothGe7LevelGain.reset (osRate, 0.015);
    smoothGe7LevelGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (ge7LevelParam->load()));

    smoothShelfLowDb.reset (osRate, 0.015);
    smoothShelfLowDb.setCurrentAndTargetValue (shelfLowParam->load());

    smoothShelfHighDb.reset (osRate, 0.015);
    smoothShelfHighDb.setCurrentAndTargetValue (shelfHighParam->load());
}

void BarloPadishahCobraAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int numChInt = juce::jlimit (1, 2, getTotalNumInputChannels());
    const auto numCh = static_cast<size_t> (numChInt);
    const int maxBlock = std::max (1, samplesPerBlock);

    dryBuffer.setSize (numChInt, maxBlock, false, true, true);

    for (int idx = 0; idx < 3; ++idx)
    {
        const auto stages = static_cast<size_t> (idx + 1);
        oversamplers[static_cast<size_t> (idx)] = std::make_unique<juce::dsp::Oversampling<float>> (
            numCh,
            stages,
            juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
            true);
        oversamplers[static_cast<size_t> (idx)]->initProcessing (static_cast<size_t> (maxBlock));

        const double osRate = sampleRate * static_cast<double> (oversamplers[static_cast<size_t> (idx)]->getOversamplingFactor());
        osRates[static_cast<size_t> (idx)] = osRate;

        for (auto& chEngine : engines[static_cast<size_t> (idx)])
            chEngine.prepare (osRate);
    }

    setLatencySamples (static_cast<int> (std::round (oversamplers[1]->getLatencyInSamples())));

    activeOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        activeOsIndex = 2;

    lastGe7Route   = juce::jlimit (0, 2, static_cast<int> (std::round (ge7RouteParam->load())));
    lastShelfRoute = juce::jlimit (0, 2, static_cast<int> (std::round (shelfRouteParam->load())));

    resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);

    smoothBypassMix.reset (sampleRate, 0.010);
    smoothBypassMix.setCurrentAndTargetValue (activeParam->load() > 0.5f ? 1.0f : 0.0f);
    sagMeterAtomic.store (0.0f, std::memory_order_relaxed);
}

void BarloPadishahCobraAudioProcessor::releaseResources()
{
    for (int idx = 0; idx < 3; ++idx)
    {
        for (auto& chEngine : engines[static_cast<size_t> (idx)])
            chEngine.reset();
        if (oversamplers[static_cast<size_t> (idx)] != nullptr)
            oversamplers[static_cast<size_t> (idx)]->reset();
    }
    sagMeterAtomic.store (0.0f, std::memory_order_relaxed);
}

void BarloPadishahCobraAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                     juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels  = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || oversamplers[0] == nullptr)
        return;

    const int numChannels = juce::jlimit (1, 2, totalNumInputChannels);

    int desiredOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        desiredOsIndex = 2;

    if (desiredOsIndex != activeOsIndex)
    {
        activeOsIndex = desiredOsIndex;
        oversamplers[static_cast<size_t> (activeOsIndex)]->reset();
        for (auto& chEngine : engines[static_cast<size_t> (activeOsIndex)])
            chEngine.reset();
        resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);
    }

    const int ge7Route   = juce::jlimit (0, 2, static_cast<int> (std::round (ge7RouteParam->load())));
    const int shelfRoute = juce::jlimit (0, 2, static_cast<int> (std::round (shelfRouteParam->load())));

    if (ge7Route != lastGe7Route)
    {
        for (auto& chEngine : engines[static_cast<size_t> (activeOsIndex)])
            chEngine.ge7.reset();
        lastGe7Route = ge7Route;
    }
    if (shelfRoute != lastShelfRoute)
    {
        for (auto& chEngine : engines[static_cast<size_t> (activeOsIndex)])
            chEngine.shelf666.reset();
        lastShelfRoute = shelfRoute;
    }

    smoothVol1.setTargetValue    (juce::jlimit (0.0f, 1.0f, (vol1Param->load()   - 1.0f) / 9.0f));
    smoothVol2.setTargetValue    (juce::jlimit (0.0f, 1.0f, (vol2Param->load()   - 1.0f) / 9.0f));
    smoothBass.setTargetValue    (juce::jlimit (0.0f, 1.0f, (bassParam->load()   - 1.0f) / 9.0f));
    smoothMid.setTargetValue     (juce::jlimit (0.0f, 1.0f, (midParam->load()    - 1.0f) / 9.0f));
    smoothTreb.setTargetValue    (juce::jlimit (0.0f, 1.0f, (trebParam->load()   - 1.0f) / 9.0f));
    smoothCut.setTargetValue     (juce::jlimit (0.0f, 1.0f, (cutParam->load()    - 1.0f) / 9.0f));
    smoothMaster.setTargetValue  (juce::jlimit (0.0f, 1.0f, (masterParam->load() - 1.0f) / 9.0f));
    smoothOutGain.setTargetValue (juce::Decibels::decibelsToGain (outDbParam->load()));

    for (int b = 0; b < kNumBands; ++b)
        smoothBandDb[static_cast<size_t> (b)].setTargetValue (bandParams[static_cast<size_t> (b)]->load());

    smoothGe7LevelGain.setTargetValue (juce::Decibels::decibelsToGain (ge7LevelParam->load()));
    smoothShelfLowDb.setTargetValue   (shelfLowParam->load());
    smoothShelfHighDb.setTargetValue  (shelfHighParam->load());

    const int  rotaryIdx    = juce::jlimit (0, 5, static_cast<int> (std::round (rotaryParam->load())) - 1);
    const bool isHiInput    = (inputHiParam->load() > 0.5f);
    const int  v1Tube       = juce::jlimit (0, 2, static_cast<int> (std::round (v1TubeParam->load())));
    const int  preRoute     = juce::jlimit (0, 2, static_cast<int> (std::round (preRouteParam->load())));
    const int  cathodeCap   = juce::jlimit (0, 2, static_cast<int> (std::round (cathodeCapParam->load())));
    const bool isEqBypass   = (eqBypassParam->load() > 0.5f);
    const int  piMode       = juce::jlimit (0, 2, static_cast<int> (std::round (piModeParam->load())));
    const int  powerMode    = juce::jlimit (0, 3, static_cast<int> (std::round (powerModeParam->load())));
    const bool isSSRect     = (rectSSParam->load() > 0.5f);
    const bool isHiBPlusTap = (hiBPlusParam->load() > 0.5f);
    const bool isActive     = (activeParam->load() > 0.5f);

    smoothBypassMix.setTargetValue (isActive ? 1.0f : 0.0f);

    const bool needsDryMix = (! isActive) || smoothBypassMix.isSmoothing();
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);
    }

    auto& activeOs   = *oversamplers[static_cast<size_t> (activeOsIndex)];
    auto& activeBank = engines[static_cast<size_t> (activeOsIndex)];

    juce::dsp::AudioBlock<float> baseBlock (buffer.getArrayOfWritePointers(),
                                            static_cast<size_t> (numChannels),
                                            static_cast<size_t> (numSamples));
    auto osBlock = activeOs.processSamplesUp (baseBlock);
    const auto osNumSamples = static_cast<int> (osBlock.getNumSamples());

    std::array<float, kNumBands> wPos {};
    std::array<float, kNumBands> wNeg {};
    float peakSag = 0.0f;
    float minVolts = 999.0f;

    for (int s = 0; s < osNumSamples; ++s)
    {
        const float v1_01     = smoothVol1.getNextValue();
        const float v2_01     = smoothVol2.getNextValue();
        const float bass01    = smoothBass.getNextValue();
        const float mid01     = smoothMid.getNextValue();
        const float treb01    = smoothTreb.getNextValue();
        const float cut01     = smoothCut.getNextValue();
        const float master01  = smoothMaster.getNextValue();
        const float outGain   = smoothOutGain.getNextValue();
        const float ge7Lvl    = smoothGe7LevelGain.getNextValue();
        const float shelfLoDb = smoothShelfLowDb.getNextValue();
        const float shelfHiDb = smoothShelfHighDb.getNextValue();

        if (ge7Route != kRouteOff)
        {
            for (int b = 0; b < kNumBands; ++b)
            {
                const auto idx = static_cast<size_t> (b);
                const float db = smoothBandDb[idx].getNextValue();
                if (db > 0.0f)
                {
                    wPos[idx] = std::pow (10.0f, db * 0.05f) - 1.0f;
                    wNeg[idx] = 0.0f;
                }
                else if (db < 0.0f)
                {
                    wPos[idx] = 0.0f;
                    wNeg[idx] = std::pow (10.0f, -db * 0.05f) - 1.0f;
                }
                else
                {
                    wPos[idx] = 0.0f;
                    wNeg[idx] = 0.0f;
                }
            }
        }
        else
        {
            for (int b = 0; b < kNumBands; ++b)
                smoothBandDb[static_cast<size_t> (b)].getNextValue();
        }

        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto& eng = activeBank[static_cast<size_t> (ch)];
            float* ptr = osBlock.getChannelPointer (static_cast<size_t> (ch));
            float sig = ptr[s];

            if (ge7Route == kRoutePre)
                sig = eng.ge7.processSample (sig, wPos, wNeg, ge7Lvl);

            if (shelfRoute == kRoutePre)
                sig = eng.shelf666.processSample (sig, shelfLoDb, shelfHiDb);

            sig = eng.amp.processSample (sig, v1_01, rotaryIdx, v2_01, bass01, mid01, treb01, cut01, master01,
                                         isHiInput, v1Tube, preRoute, cathodeCap, isEqBypass,
                                         piMode, powerMode, isSSRect, isHiBPlusTap);
            peakSag  = std::max (peakSag,  eng.amp.getLastDynSagFraction());
            minVolts = std::min (minVolts, eng.amp.getLiveBPlusVolts());

            if (ge7Route == kRoutePost)
                sig = eng.ge7.processSample (sig, wPos, wNeg, ge7Lvl);

            if (shelfRoute == kRoutePost)
                sig = eng.shelf666.processSample (sig, shelfLoDb, shelfHiDb);

            ptr[s] = sig * outGain;
        }
    }

    activeOs.processSamplesDown (baseBlock);

    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float wet = smoothBypassMix.getNextValue();
            const float dry = 1.0f - wet;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* outPtr = buffer.getWritePointer (ch);
                const float* dryPtr = dryBuffer.getReadPointer (ch);
                outPtr[s] = outPtr[s] * wet + dryPtr[s] * dry;
            }
        }
    }
    else
    {
        smoothBypassMix.skip (numSamples);
    }

    const float idleV = PcbPowerStage::getIdleVolts (powerMode, isSSRect, isHiBPlusTap);
    const float normSag = isActive ? juce::jlimit (0.0f, 1.0f, peakSag * 4.5f) : 0.0f;
    sagMeterAtomic.store (normSag, std::memory_order_relaxed);
    bPlusVoltsAtomic.store (isActive && minVolts < 900.0f ? minVolts : idleV, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BarloPadishahCobraAudioProcessor::createEditor()
{
    return new BarloPadishahCobraAudioProcessorEditor (*this);
}

void BarloPadishahCobraAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BarloPadishahCobraAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BarloPadishahCobraAudioProcessor();
}
