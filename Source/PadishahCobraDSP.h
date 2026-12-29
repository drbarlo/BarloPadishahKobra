#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Padishah Cobra v1.0 - Pure Algorithmic White-Box Zero-NFB Boutique Flagship
 *
 * Authentic Circuit-Level Architecture (NO static IRs, NO neural weights, ZERO global NFB):
 *   1. Real Mode-Dependent Static + Dynamic B+ Power Supply Ladder (Ref 1.00 = 355V 4xEL84 SS):
 *        - 18W 2xEL84: 345V SS / ~307V EZ81 (0.89 static drop, EL84 SAFE locked)
 *        - 30W 4xEL84: 355V SS / ~334V GZ34 (0.94 static drop, EL84 SAFE locked)
 *        - 30W 2x5881 & 36W 2xEL34: Selectable 400V (Default) / 450V Power Transformer B+ Tap!
 *            400V Tap: ~400-405V SS / ~376-381V GZ34 (liquid British/Matchless feel)
 *            450V Tap: ~448-452V SS / ~421-425V GZ34 (maximum power-stage clarity, punch & bass authority,
 *                      with balanced RC dropping resistors keeping PI & Preamp lively and choke-free!)
 *        - Dynamic B+ sag propagates upstream through RC decoupling constants (Power -> PI -> Preamp).
 *   2. Selectable V1 Preamp Tube + Pre-Clipping Cathode Bypass + 6-Position Matchless Rotary:
 *        - HI / LO (-6 dB, 136k Z) Input
 *        - V1 Tube: EF86 (British pentode sparkle) / 5879 (fat creamy American pentode) / 12AX7 // (tight parallel dual triode)
 *        - 3-Way V1 Cathode Bypass Cap: 0.68 uF (Tight) / 2.2 uF (Punch) / 22 uF (Fat) - acts BEFORE clipping!
 *        - 6-Position Matchless Coupling Rotary (580 Hz -> 30 Hz, pos 1..6) - acts AFTER V1a plate!
 *   3. 3-Way Preamp Routing (SINGLE / PARALLEL / CASCADE):
 *        - SINGLE:   Pure V1a -> 6-Pos Rotary -> VOL 1 (classic King Cobra / AC15 / AC20 purity)
 *        - PARALLEL: 100% IN-PHASE Plexi-style dual parallel:
 *                      Branch A = V1a (selected tube) -> 6-Pos Rotary -> VOL 1
 *                      Branch B = V1b (identical tube) -> Tight Bass Cut (265 Hz HPF + upper-mid bite) -> VOL 2
 *        - CASCADE:  Hot-Rod series:
 *                      V1a (selected tube) -> 6-Pos Rotary -> VOL 1 -> Anti-Flub Bass Cut (240 Hz)
 *                      -> Warm 12AX7 Triode (V2a) -> VOL 2
 *   4. Zero-Choke High-Z Tone Stack (BASS / MIDDLE / TREBLE) + EQ BYPASS + Pre-PI MASTER:
 *        - EQ BYPASS instantly removes T/M/B for raw Rotary + Cut purity (+2.2 dB open lift).
 *        - MASTER at 10.0 is completely out of circuit (unity 1.00).
 *   5. 3-Way Zero-NFB Phase Inverter + Authentic Differential CUT:
 *        - LTP (AC15/AC20/Maz 18/Matchless): tight, punchy, balanced
 *        - CATHODYNE (5E3): level-matched pre-PI recovery + chewy asymmetric split-load compression
 *        - PARAPHASE (1958 AC15/GA-40/Supro): thick, woody, asymmetric 2nd-arm harmonic grind
 *        - Differential CUT sits across PI outputs A & B, working authentically on ALL 3 PI topologies!
 *   6. 4 Cathode-Biased Power Modes + ClassicTone Plexi/Matchless OT (on 5881 & EL34) + RS/Matchless EL84 OTs.
 *   7. Studio EQ Bay:
 *        - Independent PRE / POST / OFF 7-Band ZDF Gyrator GE-7 + 666 Hz Complementary Butterworth Split Shelf.
 */

class PcbOnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 10.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class PcbShelfF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc / sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc * sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return G * lp + (x - lp);
    }

private:
    float z = 0.0f;
};

class PcbPeakF
{
public:
    void reset() noexcept { ic1 = 0.0f; ic2 = 0.0f; }

    inline float processPeak (float x, float fc, float Q, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 25.0f), fs * 0.45f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float k = 1.0f / (std::max (Q, 0.25f) * A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + k * (A * A - 1.0f) * v1;
    }

private:
    float ic1 = 0.0f;
    float ic2 = 0.0f;
};

namespace PcbMath
{
// Classic 12AX7 triode curve
static inline float triodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + un * un));
}

// EF86 British small-signal pentode: dense harmonic bloom, crisp knee, rich odd+even chime
static inline float ef86PentodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.90f));

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 1.12f * un * un));
}

// 5879 American small-signal pentode: oilier, fatter lower-mid saturation, lush asymmetric roll
static inline float p5879PentodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.86f));

    const float un = u / (cNeg * 1.08f);
    return (cNeg * 1.08f) * (un / std::sqrt (1.0f + 1.25f * un * un));
}

// Parallel 12AX7 // (two triodes in parallel): lower Rp, stiffer attack, cleaner knee & tighter bass
static inline float parallel12AX7Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.06f));

    const float un = u / (cNeg * 1.04f);
    return (cNeg * 1.04f) * (un / std::sqrt (1.0f + 0.80f * un * un));
}

static inline float el84Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 0.96f));

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 0.86f * un * un));
}

static inline float p5881Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.10f));

    const float un = u / (cNeg * 1.06f);
    return (cNeg * 1.06f) * (un / std::sqrt (1.0f + 0.68f * un * un));
}

static inline float el34Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.02f));

    const float un = u / (cNeg * 1.04f);
    return (cNeg * 1.04f) * (un / std::sqrt (1.0f + 0.78f * un * un));
}
} // namespace PcbMath

class PcbSelectableV1Stage
{
public:
    static constexpr int kTubeEF86      = 0;
    static constexpr int kTube5879      = 1;
    static constexpr int kTube12AX7Par  = 2;

    static constexpr int kCap068uF = 0; // Tight (pre-clipping shelf above ~280 Hz)
    static constexpr int kCap2_2uF = 1; // Punch (pre-clipping shelf above ~95 Hz)
    static constexpr int kCap22uF  = 2; // Fat   (full-spectrum cathode bypass)

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.0055f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.058f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        cathodeShelf.reset();
        voicePeak.reset();
        dcHp.reset();
        millerLp.reset();
    }

    // Inverting preamp stage (180 deg) with real pre-clipping cathode bypass cap and live B+4 rail!
    inline float process (float x, int tubeType, int cathodeCapMode, float bPlusRail) noexcept
    {
        const float rail = std::clamp (bPlusRail, 0.55f, 1.30f);

        // 1. Pre-Clipping Cathode Bypass Frequency-Dependent Gain (0.68 uF / 2.2 uF / 22 uF)
        float xPre = x;
        if (cathodeCapMode == kCap068uF)
            xPre = cathodeShelf.processHighShelf (x, 285.0f, 3.4f, fs);
        else if (cathodeCapMode == kCap2_2uF)
            xPre = cathodeShelf.processHighShelf (x, 100.0f, 2.5f, fs) * 1.05f;
        else
            xPre = x * 1.36f; // 22 uF full-band cathode bypass -> fat lows & mids into V1!

        // 2. Tube-specific electrical parameters
        float gain      = 4.45f;
        float baseGrid  = 0.52f;
        float cPosBase  = 1.75f;
        float cNegBase  = 2.12f;
        float millerFc  = 16800.0f;
        float biasDepth = 0.22f;

        if (tubeType == kTube5879)
        {
            gain      = 4.20f;
            baseGrid  = 0.54f;
            cPosBase  = 1.68f;
            cNegBase  = 2.02f;
            millerFc  = 14200.0f;
            biasDepth = 0.25f;
        }
        else if (tubeType == kTube12AX7Par)
        {
            gain      = 3.80f;
            baseGrid  = 0.70f;
            cPosBase  = 2.12f;
            cNegBase  = 2.68f;
            millerFc  = 18500.0f;
            biasDepth = 0.17f;
        }

        const float gridThresh = baseGrid * rail;
        float xGrid = xPre;
        float gCur = 0.0f;
        if (xPre > gridThresh)
        {
            const float over = xPre - gridThresh;
            const float knee = (tubeType == kTube12AX7Par) ? 0.52f : 0.44f;
            xGrid = gridThresh + knee * (over / (1.0f + over / knee));
            gCur = over;
        }

        biasEnv += ((gCur > biasEnv) ? atkCoeff : relCoeff) * (gCur - biasEnv);
        const float biasShift = biasDepth * std::tanh (biasEnv * 1.05f);

        const float u = (xGrid - biasShift) * gain;
        const float cPos = cPosBase * rail;
        const float cNeg = cNegBase * rail;

        float y = 0.0f;
        if (tubeType == kTubeEF86)
            y = -PcbMath::ef86PentodeSat (u, cPos, cNeg);
        else if (tubeType == kTube5879)
            y = -PcbMath::p5879PentodeSat (u, cPos, cNeg);
        else
            y = -PcbMath::parallel12AX7Sat (u, cPos, cNeg);

        // Subtle physical voicing per tube family (NO treble choke!)
        if (tubeType == kTubeEF86)
            y = voicePeak.processPeak (y, 2900.0f, 0.85f, 1.35f, fs);   // Classic EF86 shimmering British chime
        else if (tubeType == kTube5879)
            y = voicePeak.processPeak (y, 380.0f, 0.75f, 1.45f, fs);    // Classic 5879 oily lower-mid thickness
        else
            y = voicePeak.processPeak (y, 1250.0f, 0.80f, 0.75f, fs);   // Crisp parallel 12AX7 // focus

        y = dcHp.processHP (y, 26.0f, fs);
        y = millerLp.processLP (y, millerFc, fs);
        return y;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float biasEnv = 0.0f;

    PcbShelfF   cathodeShelf;
    PcbPeakF    voicePeak;
    PcbOnePoleF dcHp;
    PcbOnePoleF millerLp;
};

class PcbTriodeStage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.006f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.060f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        dcHp.reset();
        millerLp.reset();
    }

    inline float process (float x, float gain, float baseGridThresh,
                          float cPosBase, float cNegBase,
                          float hpFc, float lpFc, float bPlusRail) noexcept
    {
        const float rail = std::clamp (bPlusRail, 0.55f, 1.30f);
        const float gridThresh = baseGridThresh * rail;

        float xGrid = x;
        float gCur = 0.0f;
        if (x > gridThresh)
        {
            const float over = x - gridThresh;
            xGrid = gridThresh + 0.46f * (over / (1.0f + over / 0.46f));
            gCur = over;
        }

        biasEnv += ((gCur > biasEnv) ? atkCoeff : relCoeff) * (gCur - biasEnv);
        const float biasShift = 0.21f * std::tanh (biasEnv * 1.05f);

        const float u = (xGrid - biasShift) * gain;
        float y = -PcbMath::triodeSat (u, cPosBase * rail, cNegBase * rail);
        y = dcHp.processHP (y, hpFc, fs);
        y = millerLp.processLP (y, lpFc, fs);
        return y;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float biasEnv = 0.0f;

    PcbOnePoleF dcHp;
    PcbOnePoleF millerLp;
};

class PcbBoutiqueToneStack
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        bassShelf.reset();
        midPeak.reset();
        trebleShelf.reset();
        airPeak.reset();
    }

    // High-Z Zero-Choke Maz 18 / Matchless T/M/B Tone Stack:
    //   Flat and lively at 5/5/5; zero pentode loading choke!
    inline float process (float x, float bass01, float mid01, float treb01) noexcept
    {
        const float b = std::clamp (bass01, 0.0f, 1.0f);
        const float m = std::clamp (mid01,  0.0f, 1.0f);
        const float t = std::clamp (treb01, 0.0f, 1.0f);

        const float bassDb = (b - 0.50f) * 11.5f;
        const float midFc  = 580.0f + t * 175.0f;
        const float midDb  = (m - 0.50f) * 12.5f - (1.0f - m) * 1.4f;
        const float trebDb = (t - 0.50f) * 11.5f;

        float y = bassShelf.processLowShelf (x, 140.0f, bassDb, fs);
        y = midPeak.processPeak (y, midFc, 0.92f, midDb, fs);
        y = trebleShelf.processHighShelf (y, 2050.0f, trebDb, fs);

        const float airDb = std::max (0.0f, t - 0.45f) * 3.0f;
        y = airPeak.processPeak (y, 3800.0f, 1.05f, airDb, fs);

        const float stackDrive = 0.88f + 0.10f * b + 0.14f * m + 0.14f * t;
        return y * stackDrive;
    }

private:
    float fs = 88200.0f;
    PcbShelfF bassShelf;
    PcbPeakF  midPeak;
    PcbShelfF trebleShelf;
    PcbPeakF  airPeak;
};

class PcbThreeWayPIWithCut
{
public:
    static constexpr int kPiLTP       = 0; // AC15 / AC20 / Maz 18 / Matchless Long-Tailed Pair
    static constexpr int kPiCathodyne = 1; // 5E3 Tweed Split-Load (with level-matched pre-PI recovery)
    static constexpr int kPiParaphase = 2; // 1958 EF86 AC15 / Gibson GA-40 / Supro 1624T Paraphase

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.008f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.075f * fs));
        cathDriver.prepare (sampleRate);
        paraStageA.prepare (sampleRate);
        paraStageB.prepare (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        tailEnv = 0.0f;
        cathEnv = 0.0f;
        cathDriver.reset();
        paraStageA.reset();
        paraStageB.reset();
        hpA.reset(); hpB.reset();
        lpA.reset(); lpB.reset();
        cutDiffLp.reset();
    }

    // All 3 PI topologies are ZERO GLOBAL NFB, driven by live B+3 rail, level-matched at small signal,
    // and feed the authentic Vox/Matchless/Maz 18 differential CUT control across lines A & B!
    inline void process (float x, int piMode, float cut01, float bPlusLtp, float& outA, float& outB) noexcept
    {
        const float rail = std::clamp (bPlusLtp, 0.58f, 1.25f);
        float a = 0.0f;
        float b = 0.0f;

        if (piMode == kPiLTP)
        {
            const float absX = std::abs (x);
            tailEnv += ((absX > tailEnv) ? atkCoeff : relCoeff) * (absX - tailEnv);
            const float tailShift = 0.14f * std::tanh (tailEnv * 0.88f);

            const float uA =  (x - tailShift) * 1.50f;
            const float uB = -(x + tailShift * 0.85f) * 1.56f;

            a = PcbMath::triodeSat (uA, 1.48f * rail, 1.72f * rail);
            b = PcbMath::triodeSat (uB, 1.54f * rail, 1.66f * rail);
        }
        else if (piMode == kPiCathodyne)
        {
            // Authentic 5E3-style recovery triode into unity-gain split-load Cathodyne:
            // Clean gain matched to LTP (~1.53x), but earlier asymmetric grid-blocking knee gives
            // rich even-order H2 bloom & chewy 5E3 compression when driven!
            const float driven = cathDriver.process (x, 1.56f, 0.34f, 1.15f, 1.85f, 32.0f, 15500.0f, rail);

            float gCur = 0.0f;
            const float gridLim = 0.38f * rail;
            float xCath = driven;
            if (driven > gridLim)
            {
                const float over = driven - gridLim;
                xCath = gridLim + 0.34f * (over / (1.0f + over / 0.34f));
                gCur = over;
            }
            cathEnv += ((gCur > cathEnv) ? atkCoeff : relCoeff) * (gCur - cathEnv);
            const float shift = 0.22f * std::tanh (cathEnv * 1.15f);

            // Distinct Cathodyne plate-vs-cathode asymmetry (strong 2nd harmonic + soft chewy bloom)
            a =  PcbMath::triodeSat ((xCath - shift) * 1.04f, 0.92f * rail, 1.62f * rail);
            b = -PcbMath::triodeSat ((xCath + shift * 0.35f) * 0.94f, 1.42f * rail, 1.05f * rail);
        }
        else // kPiParaphase (1958 AC15 / Gibson GA-40 / Supro 1624T)
        {
            // Triode A drives power tube A directly; attenuated tap feeds inverting Triode B.
            // Under drive, Triode B's asymmetric half-cycle compression lags Triode A, preventing
            // full push-pull H2 cancellation and producing that woody, vocal GA-40 / '58 AC15 roar!
            a = paraStageA.process (x, 1.54f, 0.42f, 1.32f, 1.68f, 30.0f, 14200.0f, rail);
            const float tapToB = a * 0.56f;
            b = paraStageB.process (tapToB, 1.78f, 0.18f, 0.72f, 1.62f, 34.0f, 11200.0f, rail);
        }

        // Clean coupling bandwidth (wide open -> zero treble choke!)
        a = lpA.processLP (hpA.processHP (a, 32.0f, fs), 16500.0f, fs);
        b = lpB.processLP (hpB.processHP (b, 32.0f, fs), 15800.0f, fs);

        // Authentic Vox / Matchless / Maz 18 Differential CUT across PI lines A & B:
        //   At CUT = 0 (knob at 1): 100% open, zero high-end loss!
        //   Turning CUT clockwise shunts HF differential signal between grids A & B smoothly down to ~1.3 kHz.
        const float cutAmt = std::clamp (cut01, 0.0f, 1.0f);
        if (cutAmt > 0.005f)
        {
            const float vDiff = 0.5f * (a - b);
            const float vCm   = 0.5f * (a + b);
            const float cutFc = 11500.0f * std::pow (0.115f, cutAmt); // 11.5 kHz -> 1.32 kHz smooth log sweep
            const float diffLow = cutDiffLp.processLP (vDiff, cutFc, fs);
            const float diffHigh = vDiff - diffLow;
            const float vDiffCut = diffLow + (1.0f - 0.86f * cutAmt) * diffHigh;
            a = vCm + vDiffCut;
            b = vCm - vDiffCut;
        }

        outA = a;
        outB = b;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f, relCoeff = 0.0001f;
    float tailEnv = 0.0f;
    float cathEnv = 0.0f;

    PcbTriodeStage cathDriver;
    PcbTriodeStage paraStageA;
    PcbTriodeStage paraStageB;

    PcbOnePoleF hpA, hpB;
    PcbOnePoleF lpA, lpB;
    PcbOnePoleF cutDiffLp;
};

class PcbPowerStage
{
public:
    static constexpr int kPower18_2xEL84 = 0; // 18W 2xEL84 + RS/Drake 18W OT        + EZ81 (or SS)
    static constexpr int kPower30_4xEL84 = 1; // 30W 4xEL84 + Matchless/AC30 OT      + GZ34 (or SS)
    static constexpr int kPower30_2x5881 = 2; // 30W 2x5881 + ClassicTone Plexi OT   + GZ34 (or SS) [400V / 450V]
    static constexpr int kPower36_2xEL34 = 3; // 36W 2xEL34 + ClassicTone Plexi OT   + GZ34 (or SS) [400V / 450V]

    static constexpr float kRefVolts = 355.0f;

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        biasAtk = 1.0f - std::exp (-1.0f / (0.013f * fs));
        biasRel = 1.0f - std::exp (-1.0f / (0.092f * fs));
        rcLtpCoeff = 1.0f - std::exp (-1.0f / (0.024f * fs));
        rcPreCoeff = 1.0f - std::exp (-1.0f / (0.045f * fs));
        reset();
    }

    void reset() noexcept
    {
        sagEnv = 0.0f;
        cathodeBiasEnv = 0.0f;
        bPlus1 = 0.94f;
        bPlusPi = 0.94f;
        bPlusPre = 0.94f;
        lastDynSagFrac = 0.0f;
        lastLiveVolts = 334.0f;
        otBassLp.reset();
        otTopLp.reset();
        otVoiceShelf.reset();
        otPresencePeak.reset();
        dcHp.reset();
        spkLp1.reset();
        spkLp2.reset();
    }

    static inline float getRectifierFactor (int powerMode, bool isSSRect) noexcept
    {
        if (isSSRect)
            return 1.00f;
        return (powerMode == kPower18_2xEL84) ? 0.89f : 0.94f; // EZ81 on 18W, GZ34 on 30-36W
    }

    static inline float getNominalSSVolts (int powerMode, bool isHiBPlusTap) noexcept
    {
        switch (powerMode)
        {
            case kPower18_2xEL84: return 345.0f;
            case kPower30_4xEL84: return 355.0f;
            case kPower30_2x5881: return isHiBPlusTap ? 448.0f : 400.0f;
            case kPower36_2xEL34: return isHiBPlusTap ? 452.0f : 405.0f;
            default:              return 355.0f;
        }
    }

    static inline float getIdleVolts (int powerMode, bool isSSRect, bool isHiBPlusTap) noexcept
    {
        return getNominalSSVolts (powerMode, isHiBPlusTap) * getRectifierFactor (powerMode, isSSRect);
    }

    inline float getBPlusPre() const noexcept { return bPlusPre; }
    inline float getBPlusPi()  const noexcept { return bPlusPi; }
    inline float getLastDynSagFraction() const noexcept { return lastDynSagFrac; }
    inline float getLiveBPlusVolts()     const noexcept { return lastLiveVolts; }

    inline float process (float driveA, float driveB, int powerMode, bool isSSRect, bool isHiBPlusTap) noexcept
    {
        const int mode = std::clamp (powerMode, 0, 3);
        const bool hiTapActive = (mode >= kPower30_2x5881) && isHiBPlusTap;

        // Real Mode-Dependent Static B+ Ladder
        const float rectFactor = getRectifierFactor (mode, isSSRect);
        const float modeVoltRatio = getNominalSSVolts (mode, isHiBPlusTap) / kRefVolts;
        const float vStaticPower = modeVoltRatio * rectFactor;

        float piModeRatio  = modeVoltRatio;
        float preModeRatio = modeVoltRatio;
        if (mode >= kPower30_2x5881)
        {
            if (hiTapActive)
            {
                piModeRatio  = 1.20f; // Regulated higher PI headroom under 450V tap
                preModeRatio = 1.12f; // Regulated higher Preamp clarity under 450V tap (zero gain choke)
            }
            else
            {
                piModeRatio  = 1.09f; // 400V tap PI
                preModeRatio = 1.05f; // 400V tap Preamp
            }
        }
        const float vStaticPi  = piModeRatio  * rectFactor;
        const float vStaticPre = preModeRatio * rectFactor;

        float sagAtkMs = 11.0f;
        float sagRelMs = 74.0f;
        float sagDepth = 0.068f; // GZ34
        if (isSSRect)
        {
            sagAtkMs = 8.0f;
            sagRelMs = 46.0f;
            sagDepth = 0.012f;   // SS
        }
        else if (mode == kPower18_2xEL84)
        {
            sagAtkMs = 13.0f;
            sagRelMs = 96.0f;
            sagDepth = 0.115f;   // EZ81
        }

        float pwrDrive = 3.50f;
        float kBiasDepth = 0.27f;
        if (mode == kPower18_2xEL84)      { pwrDrive = 3.85f; kBiasDepth = 0.30f; }
        else if (mode == kPower30_4xEL84) { pwrDrive = 3.45f; kBiasDepth = 0.27f; }
        else if (mode == kPower30_2x5881) { pwrDrive = hiTapActive ? 2.55f : 3.00f; kBiasDepth = hiTapActive ? 0.18f : 0.22f; }
        else                              { pwrDrive = hiTapActive ? 2.85f : 3.35f; kBiasDepth = hiTapActive ? 0.20f : 0.25f; }

        const float uA = driveA * pwrDrive;
        const float uB = driveB * pwrDrive;

        const float curSum = std::max (0.0f, uA) + std::max (0.0f, uB);
        cathodeBiasEnv += ((curSum > cathodeBiasEnv) ? biasAtk : biasRel) * (curSum - cathodeBiasEnv);
        const float kBias = kBiasDepth * std::tanh (cathodeBiasEnv * 0.72f);

        const float sAtk = 1.0f - std::exp (-1.0f / (sagAtkMs * 0.001f * fs));
        const float sRel = 1.0f - std::exp (-1.0f / (sagRelMs * 0.001f * fs));
        const float curDraw = std::max (0.0f, 0.5f * (std::abs (uA) + std::abs (uB)) - 0.34f);
        sagEnv += ((curDraw > sagEnv) ? sAtk : sRel) * (curDraw - sagEnv);

        const float dynFactor = 1.0f / (1.0f + sagDepth * std::min (sagEnv, 3.0f));
        bPlus1 = vStaticPower * dynFactor;
        lastDynSagFrac = 1.0f - dynFactor;
        lastLiveVolts = kRefVolts * bPlus1;

        const float targetPi  = vStaticPi  * (1.0f - 0.68f * lastDynSagFrac);
        const float targetPre = vStaticPre * (1.0f - 0.42f * lastDynSagFrac);
        bPlusPi  += rcLtpCoeff * (targetPi  - bPlusPi);
        bPlusPre += rcPreCoeff * (targetPre - bPlusPre);

        float iA = 0.0f;
        float iB = 0.0f;
        if (mode == kPower18_2xEL84)
        {
            iA = PcbMath::el84Sat  (uA - kBias, 0.88f * bPlus1, 1.28f * bPlus1);
            iB = PcbMath::el84Sat  (uB - kBias, 0.86f * bPlus1, 1.26f * bPlus1);
        }
        else if (mode == kPower30_4xEL84)
        {
            iA = PcbMath::el84Sat  (uA - kBias, 0.98f * bPlus1, 1.38f * bPlus1);
            iB = PcbMath::el84Sat  (uB - kBias, 0.96f * bPlus1, 1.36f * bPlus1);
        }
        else if (mode == kPower30_2x5881)
        {
            iA = PcbMath::p5881Sat (uA - kBias, 1.06f * bPlus1, 1.46f * bPlus1);
            iB = PcbMath::p5881Sat (uB - kBias, 1.04f * bPlus1, 1.44f * bPlus1);
        }
        else
        {
            iA = PcbMath::el34Sat  (uA - kBias, 1.00f * bPlus1, 1.38f * bPlus1);
            iB = PcbMath::el34Sat  (uB - kBias, 0.98f * bPlus1, 1.36f * bPlus1);
        }

        float y = 0.5f * (iA - iB);
        y = dcHp.processHP (y, (mode <= kPower30_4xEL84) ? 35.0f : 30.0f, fs);

        // ClassicTone Plexi / Matchless Output Transformer Voicing (Woody & Muscular, Zero Treble Choke!)
        //   18W 2xEL84: Radiospares / Drake 18W OT (150 Hz core, 10.6 kHz open top)
        //   30W 4xEL84: Matchless DC-30 / AC30 OT  (126 Hz core, 11.2 kHz open top, lush chime)
        //   30W 2x5881: ClassicTone Plexi OT       (104/92 Hz core, 11.6/12.4 kHz open top, warm 300 Hz muscle)
        //   36W 2xEL34: ClassicTone Plexi OT       (108/96 Hz core, 12.0/12.8 kHz open top, woody 2.3 kHz roar)
        float otBassFc   = 126.0f;
        float otCoreCeil = 0.96f;
        float otTopFc    = 11200.0f;
        if (mode == kPower18_2xEL84)      { otBassFc = 150.0f; otCoreCeil = 0.80f; otTopFc = 10600.0f; }
        else if (mode == kPower30_4xEL84) { otBassFc = 126.0f; otCoreCeil = 0.98f; otTopFc = 11200.0f; }
        else if (mode == kPower30_2x5881) { otBassFc = hiTapActive ? 92.0f : 104.0f; otCoreCeil = hiTapActive ? 1.30f : 1.14f; otTopFc = hiTapActive ? 12400.0f : 11600.0f; }
        else                              { otBassFc = hiTapActive ? 96.0f : 108.0f; otCoreCeil = hiTapActive ? 1.24f : 1.08f; otTopFc = hiTapActive ? 12800.0f : 12000.0f; }

        const float lowFlux = otBassLp.processLP (y, otBassFc, fs);
        const float highPart = y - lowFlux;
        const float satLow = otCoreCeil * std::tanh (lowFlux / otCoreCeil);
        float yOt = satLow + highPart;

        if (mode == kPower18_2xEL84)
            yOt = otPresencePeak.processPeak (yOt, 1900.0f, 0.85f, 1.2f, fs);
        else if (mode == kPower30_4xEL84)
            yOt = otPresencePeak.processPeak (yOt, 2150.0f, 0.85f, 1.3f, fs);
        else if (mode == kPower30_2x5881)
            yOt = otVoiceShelf.processLowShelf (yOt, 310.0f, 1.4f, fs); // Thick ClassicTone Plexi/5881 low-mid punch
        else
            yOt = otPresencePeak.processPeak (yOt, 2350.0f, 0.88f, 1.5f, fs); // ClassicTone Plexi EL34 British bite

        yOt = otTopLp.processLP (yOt, otTopFc, fs);

        // Subtle electrical speaker-load impedance resonance (~100 Hz, NOT a cab IR)
        const float resLp = spkLp1.processLP (yOt, 128.0f, fs);
        const float resBp = resLp - spkLp2.processLP (resLp, 76.0f, fs);

        const float modeTrim = (mode == kPower18_2xEL84) ? 1.04f
                             : ((mode == kPower30_4xEL84) ? 0.94f
                             : ((mode == kPower30_2x5881) ? 0.84f : 0.88f));
        return (yOt + 0.14f * resBp) * modeTrim;
    }

private:
    float fs = 88200.0f;
    float biasAtk = 0.001f, biasRel = 0.0001f;
    float rcLtpCoeff = 0.001f, rcPreCoeff = 0.0005f;

    float sagEnv = 0.0f;
    float cathodeBiasEnv = 0.0f;
    float bPlus1 = 0.94f;
    float bPlusPi = 0.94f;
    float bPlusPre = 0.94f;
    float lastDynSagFrac = 0.0f;
    float lastLiveVolts = 334.0f;

    PcbOnePoleF otBassLp, otTopLp;
    PcbShelfF   otVoiceShelf;
    PcbPeakF    otPresencePeak;
    PcbOnePoleF dcHp;
    PcbOnePoleF spkLp1, spkLp2;
};

class PcbAmpChannel
{
public:
    static constexpr int kRouteSingle   = 0; // Pure V1a -> Rotary -> VOL 1
    static constexpr int kRouteParallel = 1; // In-Phase Parallel: V1a (Rotary + VOL 1) || V1b (Same Tube + Bass Cut + VOL 2)
    static constexpr int kRouteCascade  = 2; // Series Hot-Rod: V1a (Rotary + VOL 1) -> Bass Cut -> 12AX7 (V2a) -> VOL 2

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        v1a.prepare (sampleRate);
        v1bPar.prepare (sampleRate);
        v2aCasc12AX7.prepare (sampleRate);
        toneStack.prepare (sampleRate);
        pi.prepare (sampleRate);
        power.prepare (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        inLp.reset();
        rotaryHp.reset();
        rotaryAir.reset();
        vol1BrightHp.reset();
        parBassCutHp.reset();
        parBitePeak.reset();
        vol2BrightHp.reset();
        cascBassCutHp.reset();
        cascStopperLp.reset();
        v1a.reset();
        v1bPar.reset();
        v2aCasc12AX7.reset();
        toneStack.reset();
        pi.reset();
        power.reset();
    }

    // rotaryPos: 0..5 (corresponding to Matchless positions 1..6: thin/sparkly -> full/fat)
    inline float processSample (float input,
                                float vol1_01,
                                int rotaryPos,
                                float vol2_01,
                                float bass01,
                                float mid01,
                                float treb01,
                                float cut01,
                                float master01,
                                bool isHiInput,
                                int v1TubeType,
                                int preampRoute,
                                int cathodeCapMode,
                                bool isEqBypass,
                                int piMode,
                                int powerMode,
                                bool isSSRect,
                                bool isHiBPlusTap) noexcept
    {
        const float bPre = power.getBPlusPre();
        const float bPi  = power.getBPlusPi();

        // 1. Input Jack (HI = 1M, LO = -6 dB & 136k Z subtle passive top softening)
        const float inPad = isHiInput ? 1.0f : 0.50f;
        float x = input * 2.15f * inPad;
        x = inHp.processHP (x, 26.0f, fs);
        x = inLp.processLP (x, isHiInput ? 20000.0f : 14000.0f, fs);

        // 2. Main Preamp Arm (V1a: EF86 / 5879 / 12AX7 // + Pre-Clip Cathode Cap + 6-Pos Matchless Rotary)
        float yA = v1a.process (x, v1TubeType, cathodeCapMode, bPre);

        // 6-Position Matchless Coupling Capacitor Rotary (Pos 1..6: 580 Hz -> 30 Hz, zero treble choke!)
        static constexpr std::array<float, 6> kRotaryHpHz = { 480.0f, 270.0f, 165.0f, 95.0f, 55.0f, 28.0f };
        const int rIdx = std::clamp (rotaryPos, 0, 5);
        yA = rotaryHp.processHP (yA, kRotaryHpHz[static_cast<size_t> (rIdx)], fs);
        if (rIdx <= 1)
            yA = rotaryAir.processHighShelf (yA, 2800.0f, (rIdx == 0) ? 1.6f : 0.8f, fs);

        // Smooth vintage audio taper for VOL 1 (no Vol-5 dead zone!)
        const float v1c = std::clamp (vol1_01, 0.0f, 1.0f);
        const float v1Taper = std::pow (v1c, 1.78f) * 1.48f;
        const float v1Bright = (1.0f - v1c) * std::sqrt (v1c + 0.02f) * 0.16f;
        float armA = yA * v1Taper + v1Bright * vol1BrightHp.processHP (yA, 2700.0f, fs);

        // 3. Preamp Routing: SINGLE / PARALLEL (same V1 tube + Bass Cut) / CASCADE (Bass Cut -> 12AX7)
        float preOut = armA;

        if (preampRoute == kRouteParallel)
        {
            // Second identical V1 tube -> Tight Bass Cut (230 Hz HPF + upper-mid bite) -> VOL 2
            // Both V1a and V1b are single-inverting (180 deg) -> 100% IN-PHASE parallel Plexi-jumped blend!
            float yB = v1bPar.process (x, v1TubeType, cathodeCapMode, bPre);
            yB = parBassCutHp.processHP (yB, 230.0f, fs);
            yB = parBitePeak.processPeak (yB, 2250.0f, 0.85f, 1.8f, fs);

            const float v2c = std::clamp (vol2_01, 0.0f, 1.0f);
            const float v2Taper = std::pow (v2c, 1.78f) * 1.48f;
            const float v2Bright = (1.0f - v2c) * std::sqrt (v2c + 0.02f) * 0.18f;
            const float armB = yB * v2Taper + v2Bright * vol2BrightHp.processHP (yB, 2600.0f, fs);

            // Realistic passive mixer loading (~0.92x) -> strictly additive in-phase slam into PI!
            preOut = (armA + armB) * 0.92f;
        }
        else if (preampRoute == kRouteCascade)
        {
            // Series Hot-Rod: V1a (Rotary + VOL 1) -> Anti-Flub Bass Cut (155 Hz) -> Warm Hot 12AX7 (V2a) -> VOL 2
            // Zero gain choke! VOL 1 drives the 12AX7 hard (singing preamp saturation even at low MASTER),
            // while VOL 2 smoothly sets the hot-rod output level feeding T/M/B & PI.
            float toCasc = cascBassCutHp.processHP (armA * 1.85f, 155.0f, fs);
            toCasc = cascStopperLp.processLP (toCasc, 14500.0f, fs);

            const float yV2a = v2aCasc12AX7.process (toCasc, 4.15f, 0.42f, 1.52f, 1.98f, 40.0f, 15800.0f, bPre);

            const float v2c = std::clamp (vol2_01, 0.0f, 1.0f);
            const float v2Taper = std::pow (v2c, 1.55f) * 1.35f;
            const float v2Bright = (1.0f - v2c) * std::sqrt (v2c + 0.02f) * 0.12f;
            preOut = yV2a * v2Taper + v2Bright * vol2BrightHp.processHP (yV2a, 2700.0f, fs);
        }

        // 4. High-Z Tone Stack (BASS / MIDDLE / TREBLE) or Raw EQ BYPASS (+2.2 dB open lift)
        float postEq = isEqBypass ? (preOut * 1.28f)
                                  : toneStack.process (preOut, bass01, mid01, treb01);

        // 5. Pre-PI MASTER (10.0 = exact 1.00 completely out of circuit!)
        const float mClamped = std::clamp (master01, 0.0f, 1.0f);
        const float masterGain = std::pow (mClamped, 1.75f);
        const float toPi = postEq * masterGain;

        // 6. 3-Way Zero-NFB Phase Inverter (LTP / CATHODYNE / PARAPHASE) + Differential CUT
        float piA = 0.0f;
        float piB = 0.0f;
        pi.process (toPi, piMode, cut01, bPi, piA, piB);

        // 7. 4-Mode Cathode-Biased Power Stage + ClassicTone Plexi/Matchless OT + Real B+ Ladder
        const float yPwr = power.process (piA, piB, powerMode, isSSRect, isHiBPlusTap);
        return yPwr * 0.43f;
    }

    inline float getLastDynSagFraction() const noexcept { return power.getLastDynSagFraction(); }
    inline float getLiveBPlusVolts()     const noexcept { return power.getLiveBPlusVolts(); }

private:
    float fs = 88200.0f;
    PcbOnePoleF inHp, inLp;
    PcbOnePoleF rotaryHp;
    PcbShelfF   rotaryAir;
    PcbOnePoleF vol1BrightHp;
    PcbOnePoleF parBassCutHp;
    PcbPeakF    parBitePeak;
    PcbOnePoleF vol2BrightHp;
    PcbOnePoleF cascBassCutHp;
    PcbOnePoleF cascStopperLp;

    PcbSelectableV1Stage v1a;
    PcbSelectableV1Stage v1bPar;
    PcbTriodeStage       v2aCasc12AX7;
    PcbBoutiqueToneStack toneStack;
    PcbThreeWayPIWithCut pi;
    PcbPowerStage        power;
};

class PcbGyratorGE7Block
{
public:
    static constexpr int kNumBands = 7;
    static constexpr std::array<float, kNumBands> kBandFreqs = {
        100.0f, 200.0f, 400.0f, 800.0f, 1600.0f, 3200.0f, 6400.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = std::max (sampleRate, 8000.0);
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kBaseQ = 2.20f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const float fc = std::min (kBandFreqs[static_cast<size_t> (i)],
                                       static_cast<float> (fs * 0.45));
            const float g = std::tan (kPi * fc / static_cast<float> (fs));
            const float k = 1.0f / kBaseQ;
            const float a1Val = 1.0f / (1.0f + g * (g + k));
            const float a2Val = g * a1Val;
            const float a3Val = g * a2Val;

            kDamp[static_cast<size_t> (i)] = k;
            a1[static_cast<size_t> (i)] = a1Val;
            a2[static_cast<size_t> (i)] = a2Val;
            a3[static_cast<size_t> (i)] = a3Val;
            gInst[static_cast<size_t> (i)] = k * a2Val;
        }
        reset();
    }

    void reset() noexcept
    {
        ic1Pos.fill (0.0f); ic2Pos.fill (0.0f);
        ic1Neg.fill (0.0f); ic2Neg.fill (0.0f);
    }

    inline float processSample (float x,
                                const std::array<float, kNumBands>& wPos,
                                const std::array<float, kNumBands>& wNeg,
                                float levelGain) noexcept
    {
        float num = x;
        float denom = 1.0f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);
            const float wp = wPos[idx];
            const float wn = wNeg[idx];

            if (wp > 1.0e-6f)
            {
                const float sPos = kDamp[idx] * (a1[idx] * ic1Pos[idx] - a2[idx] * ic2Pos[idx]);
                num += wp * (gInst[idx] * x + sPos);
            }

            if (wn > 1.0e-6f)
            {
                const float sNeg = kDamp[idx] * (a1[idx] * ic1Neg[idx] - a2[idx] * ic2Neg[idx]);
                num -= wn * sNeg;
                denom += wn * gInst[idx];
            }
        }

        const float y = num / denom;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);

            const float v3p = x - ic2Pos[idx];
            const float v1p = a1[idx] * ic1Pos[idx] + a2[idx] * v3p;
            const float v2p = ic2Pos[idx] + a2[idx] * ic1Pos[idx] + a3[idx] * v3p;
            ic1Pos[idx] = 2.0f * v1p - ic1Pos[idx];
            ic2Pos[idx] = 2.0f * v2p - ic2Pos[idx];

            const float v3n = y - ic2Neg[idx];
            const float v1n = a1[idx] * ic1Neg[idx] + a2[idx] * v3n;
            const float v2n = ic2Neg[idx] + a2[idx] * ic1Neg[idx] + a3[idx] * v3n;
            ic1Neg[idx] = 2.0f * v1n - ic1Neg[idx];
            ic2Neg[idx] = 2.0f * v2n - ic2Neg[idx];
        }

        float out = y * levelGain;
        constexpr float kCeiling = 3.8f;
        return kCeiling * std::tanh (out / kCeiling);
    }

private:
    double fs = 88200.0;
    std::array<float, kNumBands> kDamp {}, a1 {}, a2 {}, a3 {}, gInst {};
    std::array<float, kNumBands> ic1Pos {}, ic2Pos {}, ic1Neg {}, ic2Neg {};
};

class PcbSplitShelf666Block
{
public:
    static constexpr double kPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (kPivotHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float processSample (float xIn, float lowDb, float highDb) noexcept
    {
        constexpr double k = 1.4142135623730950488;
        double y = static_cast<double> (xIn);
        {
            const double A = std::pow (10.0, static_cast<double> (lowDb) * 0.025);
            const double g = g0 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            y = y + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }
        {
            const double A = std::pow (10.0, static_cast<double> (highDb) * 0.025);
            const double g = g0 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            y = (A * A) * y + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }
        return static_cast<float> (y);
    }

private:
    double g0 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

struct PcbChannelEngine
{
    PcbAmpChannel amp;
    PcbGyratorGE7Block ge7;
    PcbSplitShelf666Block shelf666;

    void prepare (double sampleRate) noexcept
    {
        amp.prepare (sampleRate);
        ge7.prepare (sampleRate);
        shelf666.prepare (sampleRate);
    }

    void reset() noexcept
    {
        amp.reset();
        ge7.reset();
        shelf666.reset();
    }
};
