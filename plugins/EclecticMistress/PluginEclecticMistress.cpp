/*
 * Eclectic Mistress - Electro-Harmonix Electric Mistress flanger emulation
 * DPF plugin wrapper around the faust-generated DSP class.
 *
 * Copyright (C) 2026 Dataforte
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "DistrhoPlugin.hpp"

#include <cstring>
#include <initializer_list>
#include <vector>

// Faust/dsp2cc generated DSP (global namespace, binds controls by PortIndex)
#include "../../src/em_glue.h"
#include "../../src/eclecticmistress.h"
#include "../../src/eclecticmistress.cc"

// Preset table and parameter defaults, generated from presets/eclecticmistress.json
#include "Presets.hpp"

START_NAMESPACE_DISTRHO

static_assert(preset_data::kParamCount == kParamBypass, "preset table and parameter list differ");

// --------------------------------------------------------------------
// Presets come from presets/eclecticmistress.json via Presets.hpp
// (make presets). DPF exports them to LV2 presets.ttl and to the
// VST3/CLAP program lists.

// --------------------------------------------------------------------

class PluginEclecticMistress : public Plugin
{
public:
    PluginEclecticMistress()
        : Plugin(kParamCount, preset_data::kCount, 0),
          fDsp(eclecticmistress::plugin())
    {
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kDefaults.value[i];
        fParams[kParamBypass] = 0.0f;

        for (uint32_t i = 0; i < kParamBypass; ++i)
            fDsp->connect_ports(i, &fParams[i], fDsp);

        fDsp->set_samplerate(static_cast<uint32_t>(getSampleRate()), fDsp);
        fDry.resize(getBufferSize());
        fFadeStep = 1.0f / (0.010f * static_cast<float>(getSampleRate()));
    }

    ~PluginEclecticMistress() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
        fDsp->delete_instance(fDsp);
    }

protected:
    const char* getLabel() const override { return "eclecticmistress"; }
    const char* getDescription() const override
    {
        return "Emulation of the Electro-Harmonix Electric Mistress family: the 1976 18 V V2, "
               "the 1979 mains-powered big box, the 1981 9 V V6 and the 1999 RD5106A reissue, "
               "plus an original modern flanger/chorus mode. A BBD comb is swept by a triangle "
               "LFO, with COLOR feedback and the Filter Matrix mode. Controls are pot positions "
               "as on the pedal; MODEL selects the circuit, VOLUME trims the output and STEREO "
               "routes a mono, split (flanged/direct) or wide (dry +/- wet) pair.";
    }
    const char* getMaker() const override { return "Dataforte"; }
    const char* getHomePage() const override { return "https://github.com/dataforte-audio/eclectic-mistress"; }
    const char* getLicense() const override { return "GPL-2.0-or-later"; }
    uint32_t getVersion() const override { return d_version(0, 11, 0); }
    int64_t getUniqueId() const override { return d_cconst('D', 'e', 'M', 's'); }

    void initAudioPort(const bool input, const uint32_t index, AudioPort& port) override
    {
        port.groupId = input ? kPortGroupMono : kPortGroupStereo;
        Plugin::initAudioPort(input, index, port);
        // keep the symbols of the pre-DPF plugin: pedalboards store them
        if (input) {
            port.symbol = "in";
            port.name   = "In";
        } else if (index == 0) {
            port.symbol = "out";
            port.name   = "Out";
        } else {
            port.symbol = "out_r";
            port.name   = "Out R";
        }
    }

    void initParameter(const uint32_t index, Parameter& p) override
    {
        p.hints = kParameterIsAutomatable;
        p.ranges.min = 0.0f;
        p.ranges.max = 10.0f;

        switch (index)
        {
        case kParamRate:
            p.name = "RATE"; p.symbol = "rate";
            p.ranges.def = preset_data::kDefaults.value[kParamRate];
            break;
        case kParamRange:
            p.name = "RANGE"; p.symbol = "range";
            p.ranges.def = preset_data::kDefaults.value[kParamRange];
            break;
        case kParamColor:
            p.name = "COLOR"; p.symbol = "color";
            p.ranges.def = preset_data::kDefaults.value[kParamColor];
            break;
        case kParamMix:
            p.name = "MIX"; p.symbol = "mix"; p.unit = "%";
            p.ranges.max = 100.0f;
            p.ranges.def = preset_data::kDefaults.value[kParamMix];
            break;
        case kParamMatrix:
            p.hints |= kParameterIsBoolean | kParameterIsInteger;
            p.name = "MATRIX"; p.symbol = "matrix";
            p.ranges.max = 1.0f;
            p.ranges.def = preset_data::kDefaults.value[kParamMatrix];
            break;
        case kParamModel:
            p.hints |= kParameterIsInteger;
            p.name = "MODEL"; p.symbol = "model";
            p.ranges.max = 4.0f;
            p.ranges.def = preset_data::kDefaults.value[kParamModel];
            setEnum(p, { "1976 18 V", "1979 mains", "1981 9 V",
                         "1999 reissue", "modern" });
            break;
        case kParamVolume:
            p.name = "VOLUME"; p.symbol = "volume"; p.unit = "dB";
            p.ranges.min = -18.0f;
            p.ranges.max = 12.0f;
            p.ranges.def = preset_data::kDefaults.value[kParamVolume];
            break;
        case kParamStereo:
            p.hints |= kParameterIsInteger;
            p.name = "STEREO"; p.symbol = "stereo";
            p.ranges.max = 2.0f;
            p.ranges.def = preset_data::kDefaults.value[kParamStereo];
            setEnum(p, { "Mono", "Split", "Wide" });
            break;
        case kParamBypass:
            p.initDesignation(kParameterDesignationBypass);
            break;
        }
    }

    void initProgramName(const uint32_t index, String& name) override
    {
        if (index < preset_data::kCount)
            name = preset_data::kEntries[index].name;
    }

    void loadProgram(const uint32_t index) override
    {
        if (index >= preset_data::kCount)
            return;
        for (uint32_t i = 0; i < kParamBypass; ++i)
            fParams[i] = preset_data::kEntries[index].value[i];
    }

    float getParameterValue(const uint32_t index) const override
    {
        return index < kParamCount ? fParams[index] : 0.0f;
    }

    void setParameterValue(const uint32_t index, const float value) override
    {
        if (index < kParamCount)
            fParams[index] = value;
    }

    void activate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(true, fDsp);
        fWet = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
    }

    void deactivate() override
    {
        if (fDsp->activate_plugin != nullptr)
            fDsp->activate_plugin(false, fDsp);
    }

    void bufferSizeChanged(const uint32_t newBufferSize) override
    {
        fDry.resize(newBufferSize);
    }

    void sampleRateChanged(const double newSampleRate) override
    {
        fDsp->set_samplerate(static_cast<uint32_t>(newSampleRate), fDsp);
        fFadeStep = 1.0f / (0.010f * static_cast<float>(newSampleRate));
    }

    void run(const float** inputs, float** outputs, const uint32_t frames) override
    {
        AVOIDDENORMALS();

        const float* const in = inputs[0];
        float* const out = outputs[0];
        float* const outR = outputs[1];
        if (frames == 0)
            return;

        const float target = fParams[kParamBypass] > 0.5f ? 0.0f : 1.0f;
        const bool fading = fWet != target;

        // keep the DSP running while bypassed so that re-engaging is seamless
        if (fading || target == 0.0f)
            std::memcpy(fDry.data(), in, sizeof(float) * frames);

        // the DSP is a 2-in/2-out class; the pedal is mono in, so the same
        // input feeds both DSP channels (the DSP averages them)
        fDsp->stereo_audio(static_cast<int>(frames),
                           const_cast<float*>(in), const_cast<float*>(in),
                           out, outR, fDsp);

        if (!fading && target == 1.0f)
            return;
        if (!fading)
        {
            std::memcpy(out, fDry.data(), sizeof(float) * frames);
            std::memcpy(outR, fDry.data(), sizeof(float) * frames);
            return;
        }
        for (uint32_t i = 0; i < frames; ++i)
        {
            if (fWet < target)
                fWet = std::min(target, fWet + fFadeStep);
            else if (fWet > target)
                fWet = std::max(target, fWet - fFadeStep);
            out[i]  = fDry[i] + fWet * (out[i] - fDry[i]);
            outR[i] = fDry[i] + fWet * (outR[i] - fDry[i]);
        }
    }

private:
    PluginLV2* const fDsp;
    float fParams[kParamCount];
    std::vector<float> fDry;
    float fWet = 1.0f;
    float fFadeStep = 0.002f;

    static void setEnum(Parameter& p, std::initializer_list<const char*> labels)
    {
        const uint32_t n = static_cast<uint32_t>(labels.size());
        ParameterEnumerationValue* const values = new ParameterEnumerationValue[n];
        uint32_t i = 0;
        for (const char* label : labels)
        {
            values[i].value = static_cast<float>(i);
            values[i].label = label;
            ++i;
        }
        p.enumValues.count = n;
        p.enumValues.values = values;
        p.hints |= kParameterIsInteger;
    }

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEclecticMistress)
};

Plugin* createPlugin()
{
    return new PluginEclecticMistress();
}

END_NAMESPACE_DISTRHO
