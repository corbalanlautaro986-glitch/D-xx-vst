#include "PluginProcessor.h"

// ---------------------------------------------------------------- presets
struct Preset { const char* name; std::vector<std::pair<int, float>> v; };

static const std::vector<Preset>& getPresets()
{
    using namespace P;
    static const std::vector<Preset> presets =
    {
        { "Init", {} },

        { "Stadium Lead (supersaw)", {
            { osc1Wave, 1 }, { osc2Wave, 1 }, { osc2Fine, 10 }, { osc2Lvl, 0.8f },
            { uniVoices, 7 }, { uniDetune, 28 }, { uniSpread, 0.9f },
            { cutoff, 7000 }, { reso, 1.0f }, { ampA, 0.01f }, { ampS, 0.85f }, { ampR, 0.35f },
            { chorusMix, 0.3f }, { delayMix, 0.18f }, { delayTime, 0.375f }, { revMix, 0.3f }, { revSize, 0.7f } } },

        { "Industrial Saw (distorted)", {
            { osc1Wave, 1 }, { osc2Wave, 2 }, { osc2Semi, -12 }, { osc2Lvl, 0.6f },
            { uniVoices, 3 }, { uniDetune, 12 }, { cutoff, 3500 }, { reso, 3.0f }, { envAmt, 2.5f },
            { fltA, 0.001f }, { fltD, 0.25f }, { fltS, 0.2f },
            { ampA, 0.001f }, { ampD, 0.4f }, { ampS, 0.6f }, { ampR, 0.1f },
            { drive, 0.8f }, { revMix, 0.1f } } },

        { "808 Glide", {
            { osc1Wave, 0 }, { osc2Lvl, 0 }, { subLvl, 0.5f }, { monoMode, 1 }, { glide, 0.12f },
            { ampA, 0.001f }, { ampD, 2.5f }, { ampS, 0.6f }, { ampR, 0.25f },
            { cutoff, 1500 }, { drive, 0.35f }, { masterGain, 0.8f } } },

        { "Cold Strings", {
            { osc1Wave, 1 }, { osc2Wave, 1 }, { osc2Fine, 12 }, { osc2Lvl, 0.7f },
            { uniVoices, 5 }, { uniDetune, 14 }, { cutoff, 3200 }, { reso, 0.9f },
            { ampA, 0.25f }, { ampD, 1.0f }, { ampS, 0.8f }, { ampR, 0.8f },
            { chorusMix, 0.5f }, { revMix, 0.35f }, { revSize, 0.8f } } },

        { "Dark Pad", {
            { osc1Wave, 1 }, { osc2Wave, 3 }, { osc2Lvl, 0.6f },
            { uniVoices, 6 }, { uniDetune, 22 }, { cutoff, 1400 }, { envAmt, 1.0f },
            { fltA, 1.2f }, { fltD, 2.0f }, { fltS, 0.5f }, { fltR, 1.5f },
            { lfoRate, 0.3f }, { lfoCut, 0.6f },
            { ampA, 0.8f }, { ampS, 0.9f }, { ampR, 2.5f },
            { chorusMix, 0.4f }, { delayMix, 0.15f }, { delayTime, 0.45f }, { revMix, 0.55f }, { revSize, 0.9f } } },

        { "Dark Bell", {
            { osc1Wave, 0 }, { osc2Wave, 0 }, { osc2Semi, 19 }, { osc2Fine, 12 }, { osc2Lvl, 0.6f },
            { ampA, 0.001f }, { ampD, 2.2f }, { ampS, 0 }, { ampR, 1.5f },
            { delayMix, 0.3f }, { delayTime, 0.5f }, { delayFb, 0.5f }, { revMix, 0.45f } } },

        { "Funk Bass", {
            { osc1Wave, 1 }, { osc2Wave, 2 }, { osc2Semi, -12 }, { osc2Lvl, 0.5f },
            { monoMode, 1 }, { glide, 0.03f }, { cutoff, 500 }, { reso, 2.5f }, { envAmt, 3.0f },
            { fltA, 0.001f }, { fltD, 0.18f }, { fltS, 0.15f }, { fltR, 0.1f },
            { ampA, 0.001f }, { ampD, 0.3f }, { ampS, 0.7f }, { ampR, 0.08f }, { drive, 0.25f } } },

        { "Pluck Keys", {
            { osc1Wave, 2 }, { osc2Wave, 1 }, { osc2Semi, 12 }, { osc2Lvl, 0.3f },
            { cutoff, 2200 }, { envAmt, 3.0f }, { fltA, 0.001f }, { fltD, 0.3f }, { fltS, 0.1f },
            { ampA, 0.001f }, { ampD, 0.45f }, { ampS, 0 }, { ampR, 0.3f },
            { delayMix, 0.2f }, { delayTime, 0.25f }, { revMix, 0.25f } } },

        { "Choir-ish Pad", {
            { osc1Wave, 3 }, { osc2Wave, 1 }, { osc2Semi, 12 }, { osc2Lvl, 0.3f },
            { uniVoices, 4 }, { uniDetune, 10 }, { filtType, 2 }, { cutoff, 1000 }, { reso, 1.5f },
            { ampA, 0.5f }, { ampS, 0.9f }, { ampR, 1.5f },
            { lfoRate, 5 }, { lfoPitch, 12 }, { chorusMix, 0.3f }, { revMix, 0.6f }, { revSize, 0.85f } } },

        { "Bright Soul Keys", {
            { osc1Wave, 3 }, { osc2Wave, 1 }, { osc2Semi, 12 }, { osc2Lvl, 0.35f },
            { cutoff, 6000 }, { ampD, 0.8f }, { ampS, 0.4f }, { ampR, 0.3f },
            { chorusMix, 0.4f }, { revMix, 0.2f } } },

        { "Wobble Bass", {
            { osc1Wave, 1 }, { osc2Wave, 2 }, { osc2Semi, -12 }, { osc2Lvl, 0.5f },
            { monoMode, 1 }, { cutoff, 600 }, { reso, 4.0f },
            { lfoRate, 2.5f }, { lfoCut, 2.5f }, { drive, 0.4f }, { ampS, 1.0f } } },
    };
    return presets;
}

// ---------------------------------------------------------------- processor
juce::AudioProcessorValueTreeState::ParameterLayout SynthProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& d : paramDefs)
    {
        const juce::ParameterID pid { d.id, 1 };
        if (d.type == 2)
            layout.add (std::make_unique<juce::AudioParameterChoice> (
                pid, d.name, juce::StringArray::fromTokens (d.choices, "|", ""), (int) d.def));
        else if (d.type == 1)
            layout.add (std::make_unique<juce::AudioParameterBool> (pid, d.name, d.def > 0.5f));
        else
            layout.add (std::make_unique<juce::AudioParameterFloat> (
                pid, d.name, juce::NormalisableRange<float> (d.mn, d.mx, d.step, d.skew), d.def));
    }
    return layout;
}

SynthProcessor::SynthProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
    for (int i = 0; i < P::NumParams; ++i)
        pv[(size_t) i] = apvts.getRawParameterValue (paramDefs[i].id);

    for (int i = 0; i < 8; ++i)
        synth.addVoice (new SynthVoice (pv, shared));
    synth.addSound (new SynthSound());
}

bool SynthProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void SynthProcessor::prepareToPlay (double sr, int samplesPerBlock)
{
    sampleRate = sr;
    synth.setCurrentPlaybackSampleRate (sr);

    chorus.prepare ({ sr, (juce::uint32) samplesPerBlock, 2 });
    chorus.setRate (0.8f);
    chorus.setDepth (0.3f);
    chorus.setCentreDelay (8.0f);
    chorus.setFeedback (0.0f);

    delayLen = (int) (sr * 1.1) + 1;
    for (auto& b : delayBuf) b.assign ((size_t) delayLen, 0.0f);
    writePos = 0;

    reverb.setSampleRate (sr);
    reverb.reset();
}

void SynthProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    const int n = buffer.getNumSamples();

    // Mono mode: each new note first releases the previous ones
    const bool mono = pv[P::monoMode]->load() > 0.5f;
    juce::MidiBuffer in;
    for (const auto meta : midi)
    {
        const auto m = meta.getMessage();
        if (mono && m.isNoteOn())
            in.addEvent (juce::MidiMessage::allNotesOff (m.getChannel()), meta.samplePosition);
        in.addEvent (m, meta.samplePosition);
    }

    synth.renderNextBlock (buffer, in, 0, n);

    float* L = buffer.getWritePointer (0);
    float* R = buffer.getWritePointer (1);

    // Drive
    const float drv = pv[P::drive]->load();
    if (drv > 0.001f)
    {
        const float g = 1.0f + drv * 12.0f;
        const float comp = 1.0f / (1.0f + drv * 1.5f);
        for (int i = 0; i < n; ++i)
        {
            L[i] = std::tanh (L[i] * g) * comp;
            R[i] = std::tanh (R[i] * g) * comp;
        }
    }

    // Chorus
    chorus.setMix (pv[P::chorusMix]->load());
    if (pv[P::chorusMix]->load() > 0.001f)
    {
        juce::dsp::AudioBlock<float> block (buffer);
        juce::dsp::ProcessContextReplacing<float> ctx (block);
        chorus.process (ctx);
    }

    // Ping-pong delay
    {
        const float dm = pv[P::delayMix]->load();
        const float fb = pv[P::delayFb]->load();
        const int ds = juce::jlimit (1, delayLen - 1, (int) (pv[P::delayTime]->load() * sampleRate));
        for (int i = 0; i < n; ++i)
        {
            const int rp = (writePos - ds + delayLen) % delayLen;
            const float dL = delayBuf[0][(size_t) rp], dR = delayBuf[1][(size_t) rp];
            const float xl = L[i], xr = R[i];
            delayBuf[0][(size_t) writePos] = xl + dR * fb;
            delayBuf[1][(size_t) writePos] = xr + dL * fb;
            L[i] = xl + dL * dm;
            R[i] = xr + dR * dm;
            writePos = (writePos + 1) % delayLen;
        }
    }

    // Reverb
    const float rm = pv[P::revMix]->load();
    if (rm > 0.001f)
    {
        juce::Reverb::Parameters rp;
        rp.roomSize = pv[P::revSize]->load();
        rp.damping = 0.5f;
        rp.wetLevel = rm * 0.6f;
        rp.dryLevel = 1.0f - rm * 0.4f;
        rp.width = 1.0f;
        reverb.setParameters (rp);
        reverb.processStereo (L, R, n);
    }

    // Master
    const float gain = pv[P::masterGain]->load();
    for (int i = 0; i < n; ++i)
    {
        L[i] = juce::jlimit (-1.0f, 1.0f, L[i] * gain);
        R[i] = juce::jlimit (-1.0f, 1.0f, R[i] * gain);
    }
}

juce::AudioProcessorEditor* SynthProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor (*this);
}

// ---------------------------------------------------------------- programs
int SynthProcessor::getNumPrograms() { return (int) getPresets().size(); }

const juce::String SynthProcessor::getProgramName (int index)
{
    const auto& p = getPresets();
    return (index >= 0 && index < (int) p.size()) ? juce::String (p[(size_t) index].name) : juce::String();
}

void SynthProcessor::setCurrentProgram (int index)
{
    const auto& presets = getPresets();
    if (index < 0 || index >= (int) presets.size())
        return;
    currentProgram = index;

    for (int i = 0; i < P::NumParams; ++i)
        if (auto* p = apvts.getParameter (paramDefs[i].id))
            p->setValueNotifyingHost (p->getDefaultValue());

    for (const auto& [id, val] : presets[(size_t) index].v)
        if (auto* p = apvts.getParameter (paramDefs[id].id))
            p->setValueNotifyingHost (p->convertTo0to1 (val));
}

// ---------------------------------------------------------------- state
void SynthProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void SynthProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SynthProcessor();
}
