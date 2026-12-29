#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class PadishahLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloPadishahCobraAudioProcessorEditor : public juce::AudioProcessorEditor,
                                               private juce::Timer
{
public:
    explicit BarloPadishahCobraAudioProcessorEditor (BarloPadishahCobraAudioProcessor&);
    ~BarloPadishahCobraAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;
    void configureKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix, bool isRotarySwitch = false);
    void configureFader (juce::Slider& fader, juce::Colour capColour);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncButtonsFromParams();
    void resetGe7Flat();
    void resetShelfFlat();
    void drawMiniToggle (juce::Graphics& g,
                         juce::Rectangle<int> area,
                         const juce::String& topLabel,
                         const juce::String& bottomLabel,
                         bool isBottomSelected,
                         juce::Colour activeCol,
                         bool isEnabledToggle = true);

    BarloPadishahCobraAudioProcessor& audioProcessor;
    PadishahLookAndFeel lnf;

    // 9 Knobs: VOL 1, ROTARY (1-6), VOL 2 | BASS, MIDDLE, TREBLE | CUT, MASTER, OUT LVL
    juce::Slider vol1Knob;
    juce::Slider rotaryKnob;
    juce::Slider vol2Knob;
    juce::Slider bassKnob;
    juce::Slider midKnob;
    juce::Slider trebKnob;
    juce::Slider cutKnob;
    juce::Slider masterKnob;
    juce::Slider outKnob;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> vol1Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> rotaryAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> vol2Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trebAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cutAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAttach;

    // V1 Tube Selector (EF86 / 5879 / 12AX7 //)
    juce::TextButton tubeEf86Btn  { "EF86" };
    juce::TextButton tube5879Btn  { "5879" };
    juce::TextButton tube12ax7Btn { "12AX7 //" };

    // Preamp Routing Selector (SINGLE / PARALLEL / CASCADE)
    juce::TextButton routeSingleBtn   { "SINGLE" };
    juce::TextButton routeParallelBtn { "PARALLEL" };
    juce::TextButton routeCascadeBtn  { "CASCADE" };

    // V1 Cathode Bypass Cap (0.68 uF / 2.2 uF / 22 uF)
    juce::TextButton cap068Btn { "0.68 uF" };
    juce::TextButton cap22Btn  { "2.2 uF" };
    juce::TextButton cap220Btn { "22 uF" };

    // 3-Way Phase Inverter Selector (LTP / CATHODYNE / PARAPHASE)
    juce::TextButton piLtpBtn  { "LTP (AC/MAZ)" };
    juce::TextButton piCathBtn { "CATHODYNE (5E3)" };
    juce::TextButton piParaBtn { "PARAPHASE (GA40)" };

    // 4-Way Cathode-Biased Power Stage Grid (2x2)
    juce::TextButton pwr18Btn  { "18W 2xEL84" };
    juce::TextButton pwr30LBtn { "30W 4xEL84" };
    juce::TextButton pwr58Btn  { "30W 2x5881" };
    juce::TextButton pwr34Btn  { "36W 2xEL34" };

    // Top Utility Bar Controls
    juce::TextButton os2xBtn   { "2x" };
    juce::TextButton os4xBtn   { "4x" };
    juce::TextButton os8xBtn   { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton powerBtn  { "ACTIVE" };

    // Split-routed EQ controls
    juce::TextButton ge7PreBtn  { "PRE" };
    juce::TextButton ge7PostBtn { "POST" };
    juce::TextButton ge7OffBtn  { "OFF" };
    juce::TextButton ge7FlatBtn { "FLAT" };

    juce::TextButton shelfPreBtn  { "PRE" };
    juce::TextButton shelfPostBtn { "POST" };
    juce::TextButton shelfOffBtn  { "OFF" };
    juce::TextButton shelfFlatBtn { "FLAT" };

    std::array<juce::Slider, BarloPadishahCobraAudioProcessor::kNumBands> bandSliders;
    juce::Slider ge7LevelSlider;
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,
               BarloPadishahCobraAudioProcessor::kNumBands> bandAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ge7LevelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // 4 Hardware Chrome Mini-Toggle Hitboxes (HI/LO, EQ ON/BYP, EZ81/GZ34 vs SS, 400V/450V B+ Tap)
    juce::Rectangle<int> inputToggleBounds;
    juce::Rectangle<int> eqBypassToggleBounds;
    juce::Rectangle<int> rectToggleBounds;
    juce::Rectangle<int> bPlusTapToggleBounds;

    // Cached UI state
    int  rotaryPos    = 4;
    bool isHiInput    = true;
    int  v1Tube       = 0;
    int  preRoute     = 0;
    int  cathodeCap   = 1;
    bool isEqBypass   = false;
    int  piMode       = 0;
    int  powerMode    = 3;
    bool isSSRect     = false;
    bool isHiBPlusTap = false;
    bool isActive     = true;
    int  ge7Route     = BarloPadishahCobraAudioProcessor::kRoutePre;
    int  shelfRoute   = BarloPadishahCobraAudioProcessor::kRoutePost;
    int  osMode       = 0;
    bool autoHq       = true;
    float displaySag  = 0.0f;
    float displayVolt = 380.7f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloPadishahCobraAudioProcessorEditor)
};
