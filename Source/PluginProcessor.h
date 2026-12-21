#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <vector>

// ---------------------------------------------------------------- parameters
namespace P
{
    enum
    {
        osc1Wave, osc2Wave, osc2Semi, osc2Fine, osc2Lvl, subLvl, noiseLvl,
        uniVoices, uniDetune, uniSpread,
        filtType, cutoff, reso, envAmt,
        ampA, ampD, ampS, ampR,
        fltA, fltD, fltS, fltR,
        lfoRate, lfoCut, lfoPitch,
        glide, monoMode,
        drive, chorusMix, delayMix, delayTime, delayFb, revMix, revSize,
        masterGain,
        NumParams
    };
}

// type: 0 = float, 1 = bool, 2 = choice
struct ParamDef
{
    const char* id; const char* name;
    float mn, mx, def, skew, step;
    int type; const char* choices;
};

inline const ParamDef paramDefs[P::NumParams] =
{
    { "osc1_wave",  "Osc1 Wave",              0, 3, 1, 1, 1, 2, "Sine|Saw|Square|Triangle" },
    { "osc2_wave",  "Osc2 Wave",              0, 3, 1, 1, 1, 2, "Sine|Saw|Square|Triangle" },
    { "osc2_semi",  "Osc2 Semitones",       -24, 24, 0, 1, 1, 0, "" },
    { "osc2_fine",  "Osc2 Fine (cents)",    -50, 50, 8, 1, 0.1f, 0, "" },
    { "osc2_lvl",   "Osc2 Level",             0, 1, 0.5f, 1, 0.001f, 0, "" },
    { "sub_lvl",    "Sub Level",              0, 1, 0, 1, 0.001f, 0, "" },
    { "noise_lvl",  "Noise Level",            0, 1, 0, 1, 0.001f, 0, "" },
    { "uni_voices", "Unison Voices",          1, 7, 1, 1, 1, 0, "" },
    { "uni_detune", "Unison Detune (cents)",  0, 100, 18, 1, 0.1f, 0, "" },
    { "uni_spread", "Unison Stereo Spread",   0, 1, 0.7f, 1, 0.001f, 0, "" },
    { "filt_type",  "Filter Type",            0, 2, 0, 1, 1, 2, "LowPass|HighPass|BandPass" },
    { "cutoff",     "Cutoff (Hz)",           20, 20000, 9000, 0.3f, 0, 0, "" },
    { "reso",       "Resonance",           0.5f, 10, 0.8f, 0.5f, 0, 0, "" },
    { "env_amt",    "Filter Env Amt (oct)",  -6, 6, 0, 1, 0.01f, 0, "" },
    { "amp_a",      "Amp Attack",         0.001f, 5, 0.005f, 0.3f, 0, 0, "" },
    { "amp_d",      "Amp Decay",          0.001f, 5, 0.3f, 0.3f, 0, 0, "" },
    { "amp_s",      "Amp Sustain",            0, 1, 0.8f, 1, 0.001f, 0, "" },
    { "amp_r",      "Amp Release",        0.005f, 8, 0.2f, 0.3f, 0, 0, "" },
    { "flt_a",      "Filter Attack",      0.001f, 5, 0.005f, 0.3f, 0, 0, "" },
    { "flt_d",      "Filter Decay",       0.001f, 5, 0.3f, 0.3f, 0, 0, "" },
    { "flt_s",      "Filter Sustain",         0, 1, 0.5f, 1, 0.001f, 0, "" },
    { "flt_r",      "Filter Release",     0.005f, 8, 0.2f, 0.3f, 0, 0, "" },
    { "lfo_rate",   "LFO Rate (Hz)",      0.05f, 20, 4, 0.4f, 0, 0, "" },
    { "lfo_cut",    "LFO > Cutoff (oct)",     0, 4, 0, 1, 0.01f, 0, "" },
    { "lfo_pitch",  "LFO > Pitch (cents)",    0, 100, 0, 1, 0.1f, 0, "" },
    { "glide",      "Glide (s)",              0, 1, 0, 0.5f, 0, 0, "" },
    { "mono",       "Mono",                   0, 1, 0, 1, 1, 1, "" },
    { "drive",      "Drive",                  0, 1, 0, 1, 0.001f, 0, "" },
    { "chorus",     "Chorus Mix",             0, 1, 0, 1, 0.001f, 0, "" },
    { "delay_mix",  "Delay Mix",              0, 1, 0, 1, 0.001f, 0, "" },
    { "delay_time", "Delay Time (s)",     0.02f, 1, 0.3f, 1, 0.001f, 0, "" },
    { "delay_fb",   "Delay Feedback",         0, 0.9f, 0.35f, 1, 0.001f, 0, "" },
    { "rev_mix",    "Reverb Mix",             0, 1, 0, 1, 0.001f, 0, "" },
    { "rev_size",   "Reverb Size",            0, 1, 0.5f, 1, 0.001f, 0, "" },
    { "gain",       "Master Gain",            0, 1, 0.7f, 1, 0.001f, 0, "" },
};

// ---------------------------------------------------------------- voice
struct SharedState { float lastFreq = 0.0f; };

struct SynthSound : public juce::SynthesiserSound
{
    bool appliesToNote (int) override    { return true; }
    bool appliesToChannel (int) override { return true; }
};

class SynthVoice : public juce::SynthesiserVoice
{
public:
    using ParamPtrs = std::array<std::atomic<float>*, P::NumParams>;

    SynthVoice (ParamPtrs& params, SharedState& s) : pv (params), shared (s) {}

    bool canPlaySound (juce::SynthesiserSound* s) override
    {
        return dynamic_cast<SynthSound*> (s) != nullptr;
    }

    void setCurrentPlaybackSampleRate (double sr) override
    {
        juce::SynthesiserVoice::setCurrentPlaybackSampleRate (sr);
        if (sr > 0.0)
        {
            ampEnv.setSampleRate (sr);
            fltEnv.setSampleRate (sr);
            filter.prepare (juce::dsp::ProcessSpec { sr, 512u, 2u });
        }
    }

    void startNote (int midiNote, float vel, juce::SynthesiserSound*, int) override
    {
        target = (float) juce::MidiMessage::getMidiNoteInHertz (midiNote);
        cur = (shared.lastFreq > 0.0f && get (P::glide) > 0.001f) ? shared.lastFreq : target;
        shared.lastFreq = target;
        velocity = 0.4f + 0.6f * vel;

        for (int i = 0; i < 7; ++i)
        {
            ph1[i] = i == 0 ? 0.0f : rng.nextFloat();
            ph2[i] = i == 0 ? 0.0f : rng.nextFloat();
        }
        subPh = 0.0f;
        lfoPh = 0.0f;
        filter.reset();
        updateEnvs();
        ampEnv.noteOn();
        fltEnv.noteOn();
    }

    void stopNote (float, bool allowTailOff) override
    {
        if (allowTailOff) { ampEnv.noteOff(); fltEnv.noteOff(); }
        else              { ampEnv.reset(); fltEnv.reset(); clearCurrentNote(); }
    }

    void pitchWheelMoved (int) override {}
    void controllerMoved (int, int) override {}

    void renderNextBlock (juce::AudioBuffer<float>& out, int start, int num) override
    {
        if (! isVoiceActive())
            return;

        updateEnvs();
        const float sr = (float) getSampleRate();
        const float twoPi = juce::MathConstants<float>::twoPi;

        const int   w1 = (int) get (P::osc1Wave), w2 = (int) get (P::osc2Wave);
        const float semiRatio = std::pow (2.0f, (get (P::osc2Semi) + get (P::osc2Fine) / 100.0f) / 12.0f);
        const float lvl2 = get (P::osc2Lvl), subLvl = get (P::subLvl), noiseLvl = get (P::noiseLvl);
        const int   nu = juce::jlimit (1, 7, (int) std::round (get (P::uniVoices)));
        const float uniDet = get (P::uniDetune), spread = get (P::uniSpread);
        const float baseCut = get (P::cutoff), envAmt = get (P::envAmt);
        const float lfoRate = get (P::lfoRate), lfoCut = get (P::lfoCut), lfoPitch = get (P::lfoPitch);
        const float g = get (P::glide);
        const float coef = g > 0.001f ? 1.0f - std::exp (-1.0f / (g * sr * 0.3f)) : 1.0f;

        const int ft = (int) get (P::filtType);
        filter.setType (ft == 0 ? juce::dsp::StateVariableTPTFilterType::lowpass
                      : ft == 1 ? juce::dsp::StateVariableTPTFilterType::highpass
                                : juce::dsp::StateVariableTPTFilterType::bandpass);
        filter.setResonance (get (P::reso));

        float detRatio[7], panL[7], panR[7];
        for (int u = 0; u < nu; ++u)
        {
            const float off = nu > 1 ? ((float) u / (float) (nu - 1) - 0.5f) * 2.0f : 0.0f;
            detRatio[u] = std::pow (2.0f, off * uniDet / 1200.0f);
            const float pan = 0.5f + 0.5f * off * spread;
            panL[u] = std::cos (pan * juce::MathConstants<float>::halfPi);
            panR[u] = std::sin (pan * juce::MathConstants<float>::halfPi);
        }
        const float norm = 0.5f / std::sqrt ((float) nu);

        for (int i = 0; i < num; ++i)
        {
            cur += (target - cur) * coef;

            const float lfo = std::sin (twoPi * lfoPh);
            lfoPh += lfoRate / sr;
            if (lfoPh >= 1.0f) lfoPh -= 1.0f;

            const float pitchMod = lfoPitch > 0.0f ? std::pow (2.0f, lfo * lfoPitch / 1200.0f) : 1.0f;
            const float f = cur * pitchMod;

            float L = 0.0f, R = 0.0f;
            for (int u = 0; u < nu; ++u)
            {
                const float f1 = f * detRatio[u];
                float s = osc (w1, ph1[u], f1 / sr);
                if (lvl2 > 0.0f)
                    s += lvl2 * osc (w2, ph2[u], f1 * semiRatio / sr);
                L += s * panL[u];
                R += s * panR[u];
            }
            L *= norm;
            R *= norm;

            if (subLvl > 0.0f)
            {
                subPh += f * 0.5f / sr;
                if (subPh >= 1.0f) subPh -= 1.0f;
                const float sub = std::sin (twoPi * subPh) * subLvl * 0.5f;
                L += sub;
                R += sub;
            }
            if (noiseLvl > 0.0f)
            {
                const float n = (rng.nextFloat() * 2.0f - 1.0f) * noiseLvl * 0.3f;
                L += n;
                R += n;
            }

            const float fe = fltEnv.getNextSample();
            float c = baseCut * std::pow (2.0f, envAmt * fe + lfoCut * lfo);
            c = juce::jlimit (20.0f, 0.45f * sr, c);
            filter.setCutoffFrequency (c);
            L = filter.processSample (0, L);
            R = filter.processSample (1, R);

            const float a = ampEnv.getNextSample() * velocity;
            out.addSample (0, start + i, L * a);
            if (out.getNumChannels() > 1)
                out.addSample (1, start + i, R * a);

            if (! ampEnv.isActive())
            {
                clearCurrentNote();
                break;
            }
        }
    }

private:
    float get (int id) const { return pv[(size_t) id]->load(); }

    void updateEnvs()
    {
        ampEnv.setParameters ({ get (P::ampA), get (P::ampD), get (P::ampS), get (P::ampR) });
        fltEnv.setParameters ({ get (P::fltA), get (P::fltD), get (P::fltS), get (P::fltR) });
    }

    static float polyBlep (float t, float dt)
    {
        if (t < dt)         { t /= dt;          return t + t - t * t - 1.0f; }
        if (t > 1.0f - dt)  { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
        return 0.0f;
    }

    static float osc (int wave, float& ph, float dt)
    {
        float v;
        switch (wave)
        {
            case 0:  v = std::sin (juce::MathConstants<float>::twoPi * ph); break;
            case 1:  v = 2.0f * ph - 1.0f; v -= polyBlep (ph, dt); break;
            case 2:  v = ph < 0.5f ? 1.0f : -1.0f;
                     v += polyBlep (ph, dt);
                     v -= polyBlep (std::fmod (ph + 0.5f, 1.0f), dt); break;
            default: v = 4.0f * std::abs (ph - 0.5f) - 1.0f; break;
        }
        ph += dt;
        if (ph >= 1.0f) ph -= 1.0f;
        return v;
    }

    ParamPtrs& pv;
    SharedState& shared;
    juce::ADSR ampEnv, fltEnv;
    juce::dsp::StateVariableTPTFilter<float> filter;
    juce::Random rng;
    float ph1[7] {}, ph2[7] {};
    float subPh = 0.0f, lfoPh = 0.0f, cur = 440.0f, target = 440.0f, velocity = 1.0f;
};

// ---------------------------------------------------------------- processor
class SynthProcessor : public juce::AudioProcessor
{
public:
    SynthProcessor();
    ~SynthProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "BeatSynth"; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    SynthVoice::ParamPtrs pv {};
    SharedState shared;
    juce::AudioProcessorValueTreeState apvts;
    juce::Synthesiser synth;

    juce::dsp::Chorus<float> chorus;
    juce::Reverb reverb;
    std::vector<float> delayBuf[2];
    int delayLen = 1, writePos = 0;
    double sampleRate = 44100.0;
    int currentProgram = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthProcessor)
};
