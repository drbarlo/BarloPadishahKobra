#include "PluginEditor.h"

void PadishahLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                            int x, int y, int width, int height,
                                            float sliderPosProportional,
                                            float rotaryStartAngle,
                                            float rotaryEndAngle,
                                            juce::Slider& slider)
{
    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.36f : 1.0f;
    const bool isChickenHead = static_cast<bool> (slider.getProperties().getWithDefault ("isRotarySwitch", false));

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.33f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    if (isChickenHead)
    {
        // 6-Position Matchless-style Rotary Detent Dots + Imperial Crimson Chicken-Head Pointer!
        const int numSteps = 6;
        const float dotRing = radius + 6.5f;
        for (int i = 0; i < numSteps; ++i)
        {
            const float frac = static_cast<float> (i) / static_cast<float> (numSteps - 1);
            const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
            const float dx = cx + std::cos (a) * dotRing;
            const float dy = cy + std::sin (a) * dotRing;
            const bool isCurrent = (std::abs (frac - sliderPosProportional) < 0.08f);
            g.setColour ((isCurrent ? juce::Colour (0xff9e1a1a) : juce::Colour (0xff2b2214)).withAlpha (alpha));
            g.fillEllipse (dx - (isCurrent ? 2.8f : 1.8f), dy - (isCurrent ? 2.8f : 1.8f),
                           isCurrent ? 5.6f : 3.6f, isCurrent ? 5.6f : 3.6f);
        }

        // Brass center collar
        g.setColour (juce::Colours::black.withAlpha (0.42f * alpha));
        g.fillEllipse (cx - radius + 1.5f, cy - radius + 2.5f, radius * 2.0f, radius * 2.0f);

        juce::ColourGradient collarGrad (juce::Colour (0xff342c24).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.5f,
                                         juce::Colour (0xff120f0c).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.6f, false);
        g.setGradientFill (collarGrad);
        g.fillEllipse (cx - radius * 0.86f, cy - radius * 0.86f, radius * 1.72f, radius * 1.72f);

        // Cream/Ivory Matchless Chicken-Head Pointer
        const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
        juce::Path beak;
        beak.startNewSubPath (cx + std::cos (ptrAngle) * (radius * 1.05f),
                              cy + std::sin (ptrAngle) * (radius * 1.05f));
        beak.lineTo (cx + std::cos (ptrAngle + 2.25f) * (radius * 0.62f),
                     cy + std::sin (ptrAngle + 2.25f) * (radius * 0.62f));
        beak.lineTo (cx + std::cos (ptrAngle + juce::MathConstants<float>::pi) * (radius * 0.72f),
                     cy + std::sin (ptrAngle + juce::MathConstants<float>::pi) * (radius * 0.72f));
        beak.lineTo (cx + std::cos (ptrAngle - 2.25f) * (radius * 0.62f),
                     cy + std::sin (ptrAngle - 2.25f) * (radius * 0.62f));
        beak.closeSubPath();

        g.setColour (juce::Colour (0xfff2e8cf).withAlpha (alpha));
        g.fillPath (beak);
        g.setColour (juce::Colour (0xff4a3820).withAlpha (alpha));
        g.strokePath (beak, juce::PathStrokeType (1.2f));

        g.setColour (juce::Colour (0xff8c1818).withAlpha (alpha));
        g.drawLine (cx, cy,
                    cx + std::cos (ptrAngle) * (radius * 0.94f),
                    cy + std::sin (ptrAngle) * (radius * 0.94f), 2.2f);
        return;
    }

    // Standard Padishah Imperial Bronze/Gold Skirted Knob
    const int numTicks = 10;
    const float tickInner = radius + 3.8f;
    const float tickOuter = radius + 7.2f;
    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour ((major ? juce::Colour (0xff14110b) : juce::Colour (0xff59482a)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 1.5f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 1.5f : tickOuter),
                    major ? 1.6f : 0.95f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.42f * alpha));
    g.fillEllipse (cx - radius + 1.5f, cy - radius + 2.8f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient skirtGrad (juce::Colour (0xff3c3e44).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff101215).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff5b5e66).withAlpha (alpha));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    const float capR = radius * 0.64f;
    juce::ColourGradient bronzeCap (juce::Colour (0xfff4d786).withAlpha (alpha), cx - capR * 0.5f, cy - capR * 0.6f,
                                    juce::Colour (0xffa6792a).withAlpha (alpha), cx + capR * 0.5f, cy + capR * 0.7f, false);
    g.setGradientFill (bronzeCap);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour (juce::Colour (0xff634414).withAlpha (alpha));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.9f);

    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    g.setColour (juce::Colour (0xff12100d).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.16f), cy + sinA * (capR * 0.16f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 2.3f);
    g.setColour (juce::Colour (0xfffaf6ea).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.72f), cy + sinA * (capR * 0.72f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 1.5f);
}

void PadishahLookAndFeel::drawLinearSlider (juce::Graphics& g,
                                            int x, int y, int width, int height,
                                            float sliderPos,
                                            float minSliderPos,
                                            float maxSliderPos,
                                            const juce::Slider::SliderStyle style,
                                            juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.35f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    g.setColour (juce::Colour (0xff0b0c0e).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff2e3238).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb8bec7).withAlpha (alpha));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f * alpha));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4046).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff17191c).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5a6069).withAlpha (alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    const auto accentHex = slider.getProperties().getWithDefault ("capLineColour", juce::String ("fff4f1e6")).toString();
    g.setColour (juce::Colour::fromString (accentHex).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

BarloPadishahCobraAudioProcessorEditor::BarloPadishahCobraAudioProcessorEditor (BarloPadishahCobraAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (780, 766);

    auto& apvts = audioProcessor.getAPVTS();

    configureKnob (vol1Knob,   6.0,  "");
    configureKnob (rotaryKnob, 4.0,  "", true);
    configureKnob (vol2Knob,   5.5,  "");
    configureKnob (bassKnob,   5.5,  "");
    configureKnob (midKnob,    6.0,  "");
    configureKnob (trebKnob,   6.0,  "");
    configureKnob (cutKnob,    2.0,  "");
    configureKnob (masterKnob, 10.0, "");
    configureKnob (outKnob,    0.0,  " dB");

    for (auto* k : { &vol1Knob, &rotaryKnob, &vol2Knob, &bassKnob, &midKnob, &trebKnob, &cutKnob, &masterKnob, &outKnob })
        addAndMakeVisible (*k);

    vol1Attach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "vol1",      vol1Knob);
    rotaryAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "rotaryPos", rotaryKnob);
    vol2Attach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "vol2",      vol2Knob);
    bassAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "bass",      bassKnob);
    midAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "middle",    midKnob);
    trebAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "treble",    trebKnob);
    cutAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "cut",       cutKnob);
    masterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "master",    masterKnob);
    outAttach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",     outKnob);

    const juce::Colour goldOn    (0xffb57414);
    const juce::Colour emeraldOn (0xff1d7850);
    const juce::Colour blueOn    (0xff1b5e91);
    const juce::Colour crimsonOn (0xff9e2026);
    const juce::Colour plumOn    (0xff7d2b57);

    // V1 Tube Selector
    stylePillButton (tubeEf86Btn,  goldOn);
    stylePillButton (tube5879Btn,  crimsonOn);
    stylePillButton (tube12ax7Btn, blueOn);
    auto setTube = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("v1Tube"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    tubeEf86Btn.onClick  = [setTube]() { setTube (0); };
    tube5879Btn.onClick  = [setTube]() { setTube (1); };
    tube12ax7Btn.onClick = [setTube]() { setTube (2); };

    // Preamp Routing Selector
    stylePillButton (routeSingleBtn,   goldOn);
    stylePillButton (routeParallelBtn, emeraldOn);
    stylePillButton (routeCascadeBtn,  crimsonOn);
    auto setRoute = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("preRoute"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    routeSingleBtn.onClick   = [setRoute]() { setRoute (0); };
    routeParallelBtn.onClick = [setRoute]() { setRoute (1); };
    routeCascadeBtn.onClick  = [setRoute]() { setRoute (2); };

    // Cathode Bypass Cap Selector
    stylePillButton (cap068Btn, blueOn);
    stylePillButton (cap22Btn,  goldOn);
    stylePillButton (cap220Btn, crimsonOn);
    auto setCap = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("cathodeCap"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    cap068Btn.onClick = [setCap]() { setCap (0); };
    cap22Btn.onClick  = [setCap]() { setCap (1); };
    cap220Btn.onClick = [setCap]() { setCap (2); };

    // 3-Way Phase Inverter Selector
    stylePillButton (piLtpBtn,  goldOn);
    stylePillButton (piCathBtn, emeraldOn);
    stylePillButton (piParaBtn, plumOn);
    auto setPi = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("piMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    piLtpBtn.onClick  = [setPi]() { setPi (0); };
    piCathBtn.onClick = [setPi]() { setPi (1); };
    piParaBtn.onClick = [setPi]() { setPi (2); };

    // 4-Way Power Stage Selector
    stylePillButton (pwr18Btn,  goldOn);
    stylePillButton (pwr30LBtn, emeraldOn);
    stylePillButton (pwr58Btn,  blueOn);
    stylePillButton (pwr34Btn,  crimsonOn);
    auto setPower = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("powerMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    pwr18Btn.onClick  = [setPower]() { setPower (0); };
    pwr30LBtn.onClick = [setPower]() { setPower (1); };
    pwr58Btn.onClick  = [setPower]() { setPower (2); };
    pwr34Btn.onClick  = [setPower]() { setPower (3); };

    // Top Utility Bar
    stylePillButton (os2xBtn, goldOn);
    stylePillButton (os4xBtn, goldOn);
    stylePillButton (os8xBtn, goldOn);
    stylePillButton (autoHqBtn, emeraldOn);
    stylePillButton (powerBtn, crimsonOn);

    auto setOsMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("osMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    os2xBtn.onClick = [setOsMode]() { setOsMode (0); };
    os4xBtn.onClick = [setOsMode]() { setOsMode (1); };
    os8xBtn.onClick = [setOsMode]() { setOsMode (2); };

    autoHqBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("autoHqRender"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("autoHqRender")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    powerBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("active"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("active")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    for (auto* b : { &tubeEf86Btn, &tube5879Btn, &tube12ax7Btn,
                     &routeSingleBtn, &routeParallelBtn, &routeCascadeBtn,
                     &cap068Btn, &cap22Btn, &cap220Btn,
                     &piLtpBtn, &piCathBtn, &piParaBtn,
                     &pwr18Btn, &pwr30LBtn, &pwr58Btn, &pwr34Btn,
                     &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &powerBtn })
        addAndMakeVisible (*b);

    // Split-Routed EQ Bay Buttons
    stylePillButton (ge7PreBtn, emeraldOn);
    stylePillButton (ge7PostBtn, blueOn);
    stylePillButton (ge7OffBtn, juce::Colour (0xff565b63));
    stylePillButton (ge7FlatBtn, juce::Colour (0xff494e57));

    stylePillButton (shelfPreBtn, emeraldOn);
    stylePillButton (shelfPostBtn, blueOn);
    stylePillButton (shelfOffBtn, juce::Colour (0xff565b63));
    stylePillButton (shelfFlatBtn, juce::Colour (0xff494e57));

    auto setGe7Route = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("ge7Route"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    ge7PreBtn.onClick  = [setGe7Route]() { setGe7Route (BarloPadishahCobraAudioProcessor::kRoutePre); };
    ge7PostBtn.onClick = [setGe7Route]() { setGe7Route (BarloPadishahCobraAudioProcessor::kRoutePost); };
    ge7OffBtn.onClick  = [setGe7Route]() { setGe7Route (BarloPadishahCobraAudioProcessor::kRouteOff); };
    ge7FlatBtn.onClick = [this]() { resetGe7Flat(); };

    auto setShelfRoute = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("shelfRoute"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    shelfPreBtn.onClick  = [setShelfRoute]() { setShelfRoute (BarloPadishahCobraAudioProcessor::kRoutePre); };
    shelfPostBtn.onClick = [setShelfRoute]() { setShelfRoute (BarloPadishahCobraAudioProcessor::kRoutePost); };
    shelfOffBtn.onClick  = [setShelfRoute]() { setShelfRoute (BarloPadishahCobraAudioProcessor::kRouteOff); };
    shelfFlatBtn.onClick = [this]() { resetShelfFlat(); };

    for (auto* b : { &ge7PreBtn, &ge7PostBtn, &ge7OffBtn, &ge7FlatBtn,
                     &shelfPreBtn, &shelfPostBtn, &shelfOffBtn, &shelfFlatBtn })
        addAndMakeVisible (*b);

    const juce::Colour bandCapCol  (0xfff4f1e6);
    const juce::Colour levelCapCol (0xff56ccff);
    const juce::Colour shelfCapCol (0xffffb84d);

    for (int i = 0; i < BarloPadishahCobraAudioProcessor::kNumBands; ++i)
    {
        auto& s = bandSliders[static_cast<size_t> (i)];
        configureFader (s, bandCapCol);
        addAndMakeVisible (s);
        bandAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                apvts, BarloPadishahCobraAudioProcessor::kBandParamIDs[static_cast<size_t> (i)], s);
    }

    configureFader (ge7LevelSlider, levelCapCol);
    addAndMakeVisible (ge7LevelSlider);
    ge7LevelAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "ge7Level", ge7LevelSlider);

    configureFader (shelfLowSlider, shelfCapCol);
    addAndMakeVisible (shelfLowSlider);
    shelfLowAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666", shelfLowSlider);

    configureFader (shelfHighSlider, shelfCapCol);
    addAndMakeVisible (shelfHighSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    syncButtonsFromParams();
    startTimerHz (30);
}

BarloPadishahCobraAudioProcessorEditor::~BarloPadishahCobraAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloPadishahCobraAudioProcessorEditor::configureKnob (juce::Slider& knob, double defaultVal,
                                                            const juce::String& suffix, bool isRotarySwitch)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    if (isRotarySwitch)
        knob.getProperties().set ("isRotarySwitch", true);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloPadishahCobraAudioProcessorEditor::configureFader (juce::Slider& fader, juce::Colour capColour)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
    fader.getProperties().set ("capLineColour", capColour.toString());
}

void BarloPadishahCobraAudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff23252a));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffc2c6ce));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void BarloPadishahCobraAudioProcessorEditor::resetGe7Flat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (int i = 0; i < BarloPadishahCobraAudioProcessor::kNumBands; ++i)
    {
        if (auto* p = apvts.getParameter (BarloPadishahCobraAudioProcessor::kBandParamIDs[static_cast<size_t> (i)]))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    }
    if (auto* lvl = apvts.getParameter ("ge7Level"))
        lvl->setValueNotifyingHost (lvl->convertTo0to1 (0.0f));
}

void BarloPadishahCobraAudioProcessorEditor::resetShelfFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void BarloPadishahCobraAudioProcessorEditor::syncButtonsFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    rotaryPos    = juce::jlimit (1, 6, static_cast<int> (std::round (apvts.getRawParameterValue ("rotaryPos")->load())));
    isHiInput    = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    v1Tube       = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("v1Tube")->load())));
    preRoute     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("preRoute")->load())));
    cathodeCap   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("cathodeCap")->load())));
    isEqBypass   = (apvts.getRawParameterValue ("eqBypass")->load() > 0.5f);
    piMode       = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("piMode")->load())));
    powerMode    = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("powerMode")->load())));
    isSSRect     = (apvts.getRawParameterValue ("rectSS")->load() > 0.5f);
    isHiBPlusTap = (apvts.getRawParameterValue ("hiBPlusTap")->load() > 0.5f);
    isActive     = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    osMode       = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq       = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    ge7Route     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    shelfRoute   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    tubeEf86Btn.setToggleState  (v1Tube == 0, juce::dontSendNotification);
    tube5879Btn.setToggleState  (v1Tube == 1, juce::dontSendNotification);
    tube12ax7Btn.setToggleState (v1Tube == 2, juce::dontSendNotification);

    routeSingleBtn.setToggleState   (preRoute == 0, juce::dontSendNotification);
    routeParallelBtn.setToggleState (preRoute == 1, juce::dontSendNotification);
    routeCascadeBtn.setToggleState  (preRoute == 2, juce::dontSendNotification);

    cap068Btn.setToggleState (cathodeCap == 0, juce::dontSendNotification);
    cap22Btn.setToggleState  (cathodeCap == 1, juce::dontSendNotification);
    cap220Btn.setToggleState (cathodeCap == 2, juce::dontSendNotification);

    piLtpBtn.setToggleState  (piMode == 0, juce::dontSendNotification);
    piCathBtn.setToggleState (piMode == 1, juce::dontSendNotification);
    piParaBtn.setToggleState (piMode == 2, juce::dontSendNotification);

    pwr18Btn.setToggleState  (powerMode == 0, juce::dontSendNotification);
    pwr30LBtn.setToggleState (powerMode == 1, juce::dontSendNotification);
    pwr58Btn.setToggleState  (powerMode == 2, juce::dontSendNotification);
    pwr34Btn.setToggleState  (powerMode == 3, juce::dontSendNotification);

    // Visually dim VOL 2 in SINGLE mode, and T/M/B knobs when EQ BYPASS is engaged!
    vol2Knob.setEnabled (preRoute != 0);
    bassKnob.setEnabled (! isEqBypass);
    midKnob.setEnabled  (! isEqBypass);
    trebKnob.setEnabled (! isEqBypass);

    os2xBtn.setToggleState (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq, juce::dontSendNotification);

    powerBtn.setToggleState (isActive, juce::dontSendNotification);
    powerBtn.setButtonText  (isActive ? "ACTIVE" : "BYPASS");

    ge7PreBtn.setToggleState  (ge7Route == BarloPadishahCobraAudioProcessor::kRoutePre, juce::dontSendNotification);
    ge7PostBtn.setToggleState (ge7Route == BarloPadishahCobraAudioProcessor::kRoutePost, juce::dontSendNotification);
    ge7OffBtn.setToggleState  (ge7Route == BarloPadishahCobraAudioProcessor::kRouteOff, juce::dontSendNotification);

    shelfPreBtn.setToggleState  (shelfRoute == BarloPadishahCobraAudioProcessor::kRoutePre, juce::dontSendNotification);
    shelfPostBtn.setToggleState (shelfRoute == BarloPadishahCobraAudioProcessor::kRoutePost, juce::dontSendNotification);
    shelfOffBtn.setToggleState  (shelfRoute == BarloPadishahCobraAudioProcessor::kRouteOff, juce::dontSendNotification);

    const bool ge7Enabled = (ge7Route != BarloPadishahCobraAudioProcessor::kRouteOff);
    for (auto& s : bandSliders)
        s.setEnabled (ge7Enabled);
    ge7LevelSlider.setEnabled (ge7Enabled);

    const bool shelfEnabled = (shelfRoute != BarloPadishahCobraAudioProcessor::kRouteOff);
    shelfLowSlider.setEnabled (shelfEnabled);
    shelfHighSlider.setEnabled (shelfEnabled);

    repaint();
}

void BarloPadishahCobraAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const int  pRot  = juce::jlimit (1, 6, static_cast<int> (std::round (apvts.getRawParameterValue ("rotaryPos")->load())));
    const bool pHi   = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    const int  pTube = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("v1Tube")->load())));
    const int  pRt   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("preRoute")->load())));
    const int  pCap  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("cathodeCap")->load())));
    const bool pEqB  = (apvts.getRawParameterValue ("eqBypass")->load() > 0.5f);
    const int  pPi   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("piMode")->load())));
    const int  pPwr  = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("powerMode")->load())));
    const bool pRect = (apvts.getRawParameterValue ("rectSS")->load() > 0.5f);
    const bool pTap  = (apvts.getRawParameterValue ("hiBPlusTap")->load() > 0.5f);
    const bool pAct  = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const int  pOs   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq   = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    const int  pG7   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    const int  pSh   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    bool needsRepaint = false;
    if (pRot != rotaryPos || pHi != isHiInput || pTube != v1Tube || pRt != preRoute ||
        pCap != cathodeCap || pEqB != isEqBypass || pPi != piMode || pPwr != powerMode ||
        pRect != isSSRect || pTap != isHiBPlusTap || pAct != isActive || pOs != osMode ||
        pHq != autoHq || pG7 != ge7Route || pSh != shelfRoute)
    {
        syncButtonsFromParams();
        needsRepaint = true;
    }

    const float rawSag = audioProcessor.getCurrentSagLevel();
    const float nextSag = (rawSag > displaySag) ? (displaySag + 0.45f * (rawSag - displaySag))
                                                : (displaySag * 0.86f);
    const float rawV = audioProcessor.getLiveBPlusVolts();
    const float nextV = displayVolt + 0.35f * (rawV - displayVolt);

    if (std::abs (nextSag - displaySag) > 0.004f || std::abs (nextV - displayVolt) > 0.4f)
    {
        displaySag  = nextSag;
        displayVolt = nextV;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void BarloPadishahCobraAudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    auto flipBoolParam = [&] (const char* paramId)
    {
        if (auto* p = apvts.getParameter (paramId))
        {
            const bool next = ! (apvts.getRawParameterValue (paramId)->load() > 0.5f);
            p->setValueNotifyingHost (next ? 1.0f : 0.0f);
            syncButtonsFromParams();
        }
    };

    if (inputToggleBounds.contains (pos))
        flipBoolParam ("inputHi");
    else if (eqBypassToggleBounds.contains (pos))
        flipBoolParam ("eqBypass");
    else if (rectToggleBounds.contains (pos))
        flipBoolParam ("rectSS");
    else if (bPlusTapToggleBounds.contains (pos) && powerMode >= 2)
        flipBoolParam ("hiBPlusTap");
}

void BarloPadishahCobraAudioProcessorEditor::drawMiniToggle (juce::Graphics& g,
                                                             juce::Rectangle<int> area,
                                                             const juce::String& topLabel,
                                                             const juce::String& bottomLabel,
                                                             bool isBottomSelected,
                                                             juce::Colour activeCol,
                                                             bool isEnabledToggle)
{
    const float alpha = isEnabledToggle ? 1.0f : 0.34f;
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (9.6f, juce::Font::bold)));
    g.setColour ((! isBottomSelected ? activeCol : juce::Colour (0xff6e5b34)).withAlpha (alpha));
    g.drawText (topLabel, area.getX(), area.getY() + 1, area.getWidth(), 15, juce::Justification::centred);

    g.setColour ((isBottomSelected ? activeCol : juce::Colour (0xff6e5b34)).withAlpha (alpha));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 16, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (juce::Colours::black.withAlpha (0.38f * alpha));
    g.fillEllipse (cx - 10.5f, cy - 9.0f, 21.0f, 21.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xfff4f5f7).withAlpha (alpha), cx - 8.0f, cy - 8.0f,
                                  juce::Colour (0xff6f757d).withAlpha (alpha), cx + 8.0f, cy + 8.0f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 10.0f, cy - 10.0f, 20.0f, 20.0f);

    g.setColour (juce::Colour (0xff1a1d22).withAlpha (alpha));
    g.fillEllipse (cx - 5.5f, cy - 5.5f, 11.0f, 11.0f);

    const float tipY = isBottomSelected ? (cy + 10.0f) : (cy - 10.0f);
    juce::ColourGradient batGrad (juce::Colour (0xfffcfdfd).withAlpha (alpha), cx - 3.0f, cy,
                                  juce::Colour (0xff788088).withAlpha (alpha), cx + 3.0f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 4.5f);
    g.fillEllipse (cx - 3.4f, tipY - 3.4f, 6.8f, 6.8f);
}

void BarloPadishahCobraAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());

    // 1. Imperial Obsidian-Emerald Snakeskin Cabinet Frame + Gold Piping (Padishah Cobra)
    juce::ColourGradient cabGrad (juce::Colour (0xff17241e), 0.0f, 0.0f,
                                  juce::Colour (0xff0b100e), 0.0f, h, false);
    g.setGradientFill (cabGrad);
    g.fillAll();

    // Subtle diamond snakeskin weave texture
    g.setColour (juce::Colour (0xff273d33).withAlpha (0.20f));
    for (int gy = 10; gy < getHeight(); gy += 16)
        g.drawHorizontalLine (gy, 0.0f, w);

    g.setColour (juce::Colour (0xff060807));
    g.drawRoundedRectangle (5.0f, 5.0f, w - 10.0f, h - 10.0f, 12.0f, 4.0f);
    g.setColour (juce::Colour (0xffd8ab4e).withAlpha (0.76f));
    g.drawRoundedRectangle (8.5f, 8.5f, w - 17.0f, h - 17.0f, 10.0f, 1.8f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (18.0f, 14.0f, w - 36.0f, 40.0f);
    g.setColour (juce::Colour (0xff111614).withAlpha (0.96f));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xffb68c3a));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff9e4ae));
    g.setFont (juce::Font (juce::FontOptions (17.0f, juce::Font::bold)));
    g.drawText ("DR. BARLO  PADISHAH COBRA", 30, 14, 340, 40, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xffc9b892));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("OS:", 394, 14, 28, 40, juce::Justification::centredRight);

    // 3. Hammered Imperial Gold / Antique Bronze Faceplate (y = 64..362)
    const auto plate = juce::Rectangle<float> (18.0f, 64.0f, w - 36.0f, 298.0f);
    juce::ColourGradient plateGrad (juce::Colour (0xffe8cb7a), 0.0f, plate.getY(),
                                    juce::Colour (0xffb58d3a), 0.0f, plate.getBottom(), false);
    g.setGradientFill (plateGrad);
    g.fillRoundedRectangle (plate, 8.0f);
    g.setColour (juce::Colour (0xff694d18));
    g.drawRoundedRectangle (plate, 8.0f, 1.8f);

    // Dark Circuit Badge Strip inside Gold Faceplate
    g.setColour (juce::Colour (0xff131715));
    g.fillRoundedRectangle (plate.getX() + 10.0f, plate.getY() + 10.0f, plate.getWidth() - 20.0f, 24.0f, 4.0f);

    const bool tapSelectable = (powerMode >= 2);
    const juce::String tubeStr  = (v1Tube == 0) ? "EF86" : ((v1Tube == 1) ? "5879" : "12AX7//");
    const juce::String routeStr = (preRoute == 0) ? "SINGLE"
                                : ((preRoute == 1) ? ("PARALLEL 2x" + tubeStr) : (tubeStr + "->12AX7 CASC"));
    const juce::String piStr    = (piMode == 0) ? "LTP" : ((piMode == 1) ? "CATHODYNE" : "PARAPHASE");
    const juce::String pwrStr   = (powerMode == 0) ? "18W 2xEL84 (RS OT)"
                                : ((powerMode == 1) ? "30W 4xEL84 (MATCH OT)"
                                : ((powerMode == 2) ? "30W 2x5881 (PLEXI OT)"
                                                    : "36W 2xEL34 (PLEXI OT)"));
    const juce::String tubeRectName = (powerMode == 0) ? "EZ81" : "GZ34";
    const juce::String rectStr  = isSSRect ? "SS" : tubeRectName;
    const juce::String tapStr   = tapSelectable ? (isHiBPlusTap ? " 450V" : " 400V") : "";
    const juce::String voltStr  = juce::String (static_cast<int> (std::round (displayVolt))) + "V";

    const juce::String badge = routeStr + "  |  ROT:" + juce::String (rotaryPos)
                             + "  |  PI: " + piStr
                             + "  |  " + pwrStr + tapStr
                             + "  |  " + rectStr + " (" + voltStr + ")  |  ZERO NFB";

    g.setColour (juce::Colour (0xfff9e2a8));
    g.setFont (juce::Font (juce::FontOptions (10.1f, juce::Font::bold)));
    g.drawText (badge, plate.getX() + 14.0f, plate.getY() + 10.0f,
                plate.getWidth() - 28.0f, 24.0f, juce::Justification::centred);

    // Left Indicator Column: Imperial Emerald/Amber Pilot Jewel + 5-seg B+ SAG + Live Voltmeter
    const float jewelX = 59.0f;
    const float jewelY = 148.0f;
    if (isActive)
    {
        juce::ColourGradient glow (juce::Colour (0xffffa818).withAlpha (0.75f), jewelX, jewelY,
                                   juce::Colour (0xffffa818).withAlpha (0.0f), jewelX + 24.0f, jewelY, true);
        g.setGradientFill (glow);
        g.fillEllipse (jewelX - 24.0f, jewelY - 24.0f, 48.0f, 48.0f);
    }
    g.setColour (juce::Colour (0xff3c3e44));
    g.fillEllipse (jewelX - 12.0f, jewelY - 12.0f, 24.0f, 24.0f);
    g.setColour (juce::Colour (0xff1a150c));
    g.fillEllipse (jewelX - 9.5f, jewelY - 9.5f, 19.0f, 19.0f);
    g.setColour (isActive ? juce::Colour (0xffffaa18) : juce::Colour (0xff523b14));
    g.fillEllipse (jewelX - 8.0f, jewelY - 8.0f, 16.0f, 16.0f);
    if (isActive)
    {
        g.setColour (juce::Colours::white.withAlpha (0.88f));
        g.fillEllipse (jewelX - 3.2f, jewelY - 4.0f, 5.0f, 5.0f);
    }
    g.setColour (juce::Colour (0xff1a150b));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("PILOT", 31, 166, 56, 14, juce::Justification::centred);

    // 5-segment B+ SAG Meter + Live B+ Voltage Display
    const auto sagBox = juce::Rectangle<float> (30.0f, 232.0f, 58.0f, 94.0f);
    g.setColour (juce::Colour (0xff141816));
    g.fillRoundedRectangle (sagBox, 5.0f);
    g.setColour (juce::Colour (0xff5c5340));
    g.drawRoundedRectangle (sagBox, 5.0f, 1.0f);
    g.setColour (juce::Colour (0xfff6e2b8));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("B+ SAG", sagBox.getX(), sagBox.getY() + 5.0f, sagBox.getWidth(), 13.0f, juce::Justification::centred);

    const int numSegs = 5;
    for (int s = 0; s < numSegs; ++s)
    {
        const float sx = sagBox.getX() + 7.5f + static_cast<float> (s) * 9.0f;
        const float sy = sagBox.getY() + 23.0f;
        const float thresh = (static_cast<float> (s) + 0.5f) / static_cast<float> (numSegs);
        const bool lit = (displaySag >= thresh);
        const juce::Colour litCol = (s >= 3) ? juce::Colour (0xffff5e24) : juce::Colour (0xffffc642);
        g.setColour (lit ? litCol : juce::Colour (0xff2c3138));
        g.fillRoundedRectangle (sx, sy, 7.0f, 40.0f, 1.5f);
    }

    g.setColour (isSSRect ? juce::Colour (0xff78d2ff) : juce::Colour (0xffffcb66));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.drawText (voltStr, sagBox.getX(), sagBox.getBottom() - 23.0f, sagBox.getWidth(), 18.0f, juce::Justification::centred);

    // Faceplate structural divider lines
    g.setColour (juce::Colour (0xff7a5d22));
    g.drawVerticalLine (100, plate.getY() + 42.0f, plate.getBottom() - 10.0f);
    g.drawVerticalLine (319, 106.0f, 202.0f);
    g.drawVerticalLine (535, 106.0f, 202.0f);
    g.drawHorizontalLine (208, 108.0f, plate.getRight() - 12.0f);
    g.drawHorizontalLine (262, 108.0f, plate.getRight() - 12.0f);

    // Group micro-headers above the 9 knobs
    g.setFont (juce::Font (juce::FontOptions (9.4f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff2b1f0b));
    g.drawText ("PREAMP & 6-POS ROTARY", 110, 104, 204, 12, juce::Justification::centred);
    g.drawText (isEqBypass ? "TONE STACK (BYPASSED)" : "TONE STACK (T/M/B)", 326, 104, 204, 12, juce::Justification::centred);
    g.drawText ("CUT  &  MASTER  &  OUT", 542, 104, 204, 12, juce::Justification::centred);

    // 9 Knob Labels
    g.setFont (juce::Font (juce::FontOptions (10.2f, juce::Font::bold)));
    const juce::Colour ink (0xff15120b);
    const float v2Alpha = (preRoute != 0) ? 1.0f : 0.40f;
    const float eqAlpha = isEqBypass ? 0.40f : 1.0f;

    g.setColour (ink);
    g.drawText ("VOL 1", vol1Knob.getX() - 4, vol1Knob.getBottom() + 1, vol1Knob.getWidth() + 8, 15, juce::Justification::centred);
    g.setColour (juce::Colour (0xff7d1414));
    g.drawText ("ROTARY " + juce::String (rotaryPos), rotaryKnob.getX() - 6, rotaryKnob.getBottom() + 1, rotaryKnob.getWidth() + 12, 15, juce::Justification::centred);
    g.setColour (ink.withAlpha (v2Alpha));
    const juce::String v2Label = (preRoute == 1) ? "VOL 2 (PAR)" : ((preRoute == 2) ? "VOL 2 (12AX7)" : "VOL 2");
    g.drawText (v2Label, vol2Knob.getX() - 10, vol2Knob.getBottom() + 1, vol2Knob.getWidth() + 20, 15, juce::Justification::centred);

    g.setColour (ink.withAlpha (eqAlpha));
    g.drawText ("BASS",   bassKnob.getX() - 4, bassKnob.getBottom() + 1, bassKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.drawText ("MIDDLE", midKnob.getX() - 4,  midKnob.getBottom() + 1,  midKnob.getWidth() + 8,  15, juce::Justification::centred);
    g.drawText ("TREBLE", trebKnob.getX() - 4, trebKnob.getBottom() + 1, trebKnob.getWidth() + 8, 15, juce::Justification::centred);

    g.setColour (juce::Colour (0xff7d1414));
    g.drawText ("CUT",     cutKnob.getX() - 4,    cutKnob.getBottom() + 1,    cutKnob.getWidth() + 8,    15, juce::Justification::centred);
    g.setColour (ink);
    g.drawText ("MASTER",  masterKnob.getX() - 4, masterKnob.getBottom() + 1, masterKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.drawText ("OUT LVL", outKnob.getX() - 4,    outKnob.getBottom() + 1,    outKnob.getWidth() + 8,    15, juce::Justification::centred);

    // Sub-row A Headers (V1 TUBE, PREAMP ROUTING, V1 CATHODE BYPASS)
    g.setFont (juce::Font (juce::FontOptions (9.4f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff1a150b));
    g.drawText ("V1 PREAMP TUBE",    110, 212, 184, 13, juce::Justification::centred);
    g.drawText ("PREAMP ROUTING",    306, 212, 228, 13, juce::Justification::centred);
    g.drawText ("V1 CATHODE BYPASS", 546, 212, 206, 13, juce::Justification::centred);

    // Sub-row B Headers (PHASE INVERTER, POWER STAGE)
    g.drawText ("PHASE INVERTER (0 NFB)",              110, 267, 134, 13, juce::Justification::centred);
    g.drawText ("POWER STAGE (CATHODE BIAS / PLEXI OT)", 530, 267, 222, 13, juce::Justification::centred);

    // 4 Hardware Chrome Mini-Toggles: HI/LO, EQ ON/BYP, EZ81/GZ34 vs SS, 400V/450V B+ Tap
    const juce::Colour darkInk (0xff15120b);
    drawMiniToggle (g, inputToggleBounds,    "HI IN",      "LO -6dB", ! isHiInput,  darkInk, true);
    drawMiniToggle (g, eqBypassToggleBounds, "EQ ON",      "EQ BYP",  isEqBypass,   isEqBypass ? juce::Colour (0xff8a1818) : darkInk, true);
    drawMiniToggle (g, rectToggleBounds,     tubeRectName, "SS RECT", isSSRect,     isSSRect   ? juce::Colour (0xff104875) : juce::Colour (0xff8a1818), true);
    drawMiniToggle (g, bPlusTapToggleBounds,
                    tapSelectable ? "400V" : "EL84",
                    tapSelectable ? "450V" : "SAFE",
                    tapSelectable && isHiBPlusTap,
                    (tapSelectable && isHiBPlusTap) ? juce::Colour (0xff104875) : juce::Colour (0xff8a1818),
                    tapSelectable);

    // 4. Recessed Charcoal Split-Routed EQ Bay (y = 372..714)
    const auto eqPanel = juce::Rectangle<float> (18.0f, 372.0f, w - 36.0f, 342.0f);
    g.setColour (juce::Colour (0xff161a19));
    g.fillRoundedRectangle (eqPanel, 8.0f);
    g.setColour (juce::Colour (0xff48504d));
    g.drawRoundedRectangle (eqPanel, 8.0f, 1.5f);

    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (ge7Route == BarloPadishahCobraAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xfff4f1e6));
    g.drawText ("7-BAND GYRATOR GE-7", 30, 384, 175, 22, juce::Justification::centredLeft);

    const int eqDivX = 554;
    g.setColour (juce::Colour (0xff4c5450));
    g.drawVerticalLine (eqDivX, eqPanel.getY() + 12.0f, eqPanel.getBottom() - 12.0f);

    g.setColour (shelfRoute == BarloPadishahCobraAudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", eqDivX + 12, 384, 112, 22, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff2c3330));
    g.drawHorizontalLine (442, eqPanel.getX() + 12.0f, eqPanel.getRight() - 12.0f);

    const float gridTop    = static_cast<float> (bandSliders[0].getY() + PadishahLookAndFeel::kThumbRadius);
    const float gridBottom = static_cast<float> (bandSliders[0].getBottom() - PadishahLookAndFeel::kThumbRadius);
    const float scaleLeft  = 58.0f;
    const float scaleRight = eqPanel.getRight() - 14.0f;

    const std::array<int, 7> dbMarks = { 15, 10, 5, 0, -5, -10, -15 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff838b87) : juce::Colour (0xff2e3432));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleLeft, scaleRight);

        g.setColour (isZero ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff9da3ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, 22, static_cast<int> (std::round (yPos)) - 7, 30, 14, juce::Justification::centredRight);
    }

    const int ge7LvlDivX = bandSliders[6].getRight() + 11;
    g.setColour (juce::Colour (0xff3a423e));
    g.drawVerticalLine (ge7LvlDivX, 454.0f, 692.0f);

    const int labelY = bandSliders[0].getBottom() + 10;
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));

    const float ge7LblAlpha = (ge7Route == BarloPadishahCobraAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xfff4f1e6).withAlpha (ge7LblAlpha));
    for (int i = 0; i < BarloPadishahCobraAudioProcessor::kNumBands; ++i)
    {
        const auto& s = bandSliders[static_cast<size_t> (i)];
        g.drawText (BarloPadishahCobraAudioProcessor::kBandLabels[static_cast<size_t> (i)],
                    s.getX() - 4, labelY, s.getWidth() + 8, 20, juce::Justification::centred);
    }
    g.setColour (juce::Colour (0xff56ccff).withAlpha (ge7LblAlpha));
    g.drawText ("LVL", ge7LevelSlider.getX() - 4, labelY, ge7LevelSlider.getWidth() + 8, 20, juce::Justification::centred);

    const float shLblAlpha = (shelfRoute == BarloPadishahCobraAudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xffffb84d).withAlpha (shLblAlpha));
    g.drawText ("<666", shelfLowSlider.getX() - 4, labelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, labelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // 5. Dynamic Live Signal Flow Footer Bar
    const auto flowBar = juce::Rectangle<float> (18.0f, 724.0f, w - 36.0f, 26.0f);
    g.setColour (juce::Colour (0xff111614).withAlpha (0.96f));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xffb68c3a));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "SIGNAL FLOW:  IN";
    if (ge7Route == BarloPadishahCobraAudioProcessor::kRoutePre)    flowStr += " -> [GE-7 PRE]";
    if (shelfRoute == BarloPadishahCobraAudioProcessor::kRoutePre)  flowStr += " -> [666 PRE]";
    flowStr += " -> [" + routeStr + (isEqBypass ? " -> RAW" : " -> TMB") + " -> " + piStr + "+CUT -> " + pwrStr + "]";
    if (ge7Route == BarloPadishahCobraAudioProcessor::kRoutePost)   flowStr += " -> [GE-7 POST]";
    if (shelfRoute == BarloPadishahCobraAudioProcessor::kRoutePost) flowStr += " -> [666 POST]";
    flowStr += " -> OUT";

    g.setColour (isActive ? juce::Colour (0xfff9e4ae) : juce::Colour (0xff8a8372));
    g.setFont (juce::Font (juce::FontOptions (9.8f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void BarloPadishahCobraAudioProcessorEditor::resized()
{
    os2xBtn.setBounds   (430, 22, 34, 24);
    os4xBtn.setBounds   (466, 22, 34, 24);
    os8xBtn.setBounds   (502, 22, 34, 24);
    autoHqBtn.setBounds (544, 22, 128, 24);
    powerBtn.setBounds  (680, 22, 68, 24);

    // 9 Knobs: VOL1, ROTARY, VOL2 | BASS, MIDDLE, TREBLE | CUT, MASTER, OUT LVL
    const int knobSize = 64;
    const int knobY = 120;
    vol1Knob.setBounds   (110, knobY, knobSize, knobSize);
    rotaryKnob.setBounds (180, knobY, knobSize, knobSize);
    vol2Knob.setBounds   (250, knobY, knobSize, knobSize);

    bassKnob.setBounds   (326, knobY, knobSize, knobSize);
    midKnob.setBounds    (396, knobY, knobSize, knobSize);
    trebKnob.setBounds   (466, knobY, knobSize, knobSize);

    cutKnob.setBounds    (542, knobY, knobSize, knobSize);
    masterKnob.setBounds (612, knobY, knobSize, knobSize);
    outKnob.setBounds    (682, knobY, knobSize, knobSize);

    // Sub-row A: V1 Tube (3) | Preamp Routing (3) | V1 Cathode Bypass Cap (3)
    const int rowAY = 230;
    const int rowAH = 24;
    tubeEf86Btn.setBounds      (110, rowAY, 56, rowAH);
    tube5879Btn.setBounds      (169, rowAY, 56, rowAH);
    tube12ax7Btn.setBounds     (228, rowAY, 66, rowAH);

    routeSingleBtn.setBounds   (306, rowAY, 68, rowAH);
    routeParallelBtn.setBounds (377, rowAY, 77, rowAH);
    routeCascadeBtn.setBounds  (457, rowAY, 77, rowAH);

    cap068Btn.setBounds        (546, rowAY, 66, rowAH);
    cap22Btn.setBounds         (616, rowAY, 66, rowAH);
    cap220Btn.setBounds        (686, rowAY, 66, rowAH);

    // Sub-row B Left: 3-Way Phase Inverter Buttons (stacked)
    piLtpBtn.setBounds  (110, 284, 134, 20);
    piCathBtn.setBounds (110, 307, 134, 20);
    piParaBtn.setBounds (110, 330, 134, 20);

    // Sub-row B Center: 4 Chrome Mini-Toggles (HI/LO, EQ ON/BYP, EZ81/GZ34 vs SS, 400V/450V)
    const int togY = 272;
    const int togH = 78;
    inputToggleBounds    = juce::Rectangle<int> (256, togY, 63, togH);
    eqBypassToggleBounds = juce::Rectangle<int> (322, togY, 63, togH);
    rectToggleBounds     = juce::Rectangle<int> (388, togY, 63, togH);
    bPlusTapToggleBounds = juce::Rectangle<int> (454, togY, 63, togH);

    // Sub-row B Right: 4-Way Cathode-Biased Power Stage Grid (2x2)
    pwr18Btn.setBounds  (530, 284, 108, 28);
    pwr30LBtn.setBounds (644, 284, 108, 28);
    pwr58Btn.setBounds  (530, 318, 108, 28);
    pwr34Btn.setBounds  (644, 318, 108, 28);

    // EQ Bay Header & Routing Bars
    ge7FlatBtn.setBounds   (486, 384, 54, 22);
    ge7PreBtn.setBounds    (66,  410, 56, 22);
    ge7PostBtn.setBounds   (126, 410, 60, 22);
    ge7OffBtn.setBounds    (190, 410, 52, 22);

    shelfFlatBtn.setBounds (694, 384, 54, 22);
    shelfPreBtn.setBounds  (568, 410, 54, 22);
    shelfPostBtn.setBounds (626, 410, 62, 22);
    shelfOffBtn.setBounds  (692, 410, 56, 22);

    // EQ Faders (204 px height, 12 px thumb radius = exact 180 px travel)
    const int faderY = 460;
    const int faderH = 204;
    const int bandW  = 56;
    const int startX = 66;

    for (int i = 0; i < BarloPadishahCobraAudioProcessor::kNumBands; ++i)
        bandSliders[static_cast<size_t> (i)].setBounds (startX + i * bandW, faderY, bandW, faderH);

    ge7LevelSlider.setBounds (startX + BarloPadishahCobraAudioProcessor::kNumBands * bandW + 24, faderY, 56, faderH);

    shelfLowSlider.setBounds  (582, faderY, 68, faderH);
    shelfHighSlider.setBounds (664, faderY, 68, faderH);
}
