#include "PatchFile.h"

namespace briino::patchfile
{
    namespace
    {
        struct FloatField { const char* key; float Patch::*field; };
        const FloatField floats[] = {
            { "lfoRate", &Patch::lfoRate }, { "lfoDelay", &Patch::lfoDelay },
            { "dcoLfo", &Patch::dcoLfo }, { "dcoPwm", &Patch::dcoPwm }, { "sub", &Patch::sub }, { "noise", &Patch::noise },
            { "vcfFreq", &Patch::vcfFreq }, { "vcfRes", &Patch::vcfRes }, { "vcfEnv", &Patch::vcfEnv },
            { "vcfLfo", &Patch::vcfLfo }, { "vcfKybd", &Patch::vcfKybd }, { "vcaLevel", &Patch::vcaLevel },
            { "envA", &Patch::envA }, { "envD", &Patch::envD }, { "envS", &Patch::envS }, { "envR", &Patch::envR },
        };

        float q (float v) { return std::round (juce::jlimit (0.0f, 1.0f, v) * 1000.0f) / 1000.0f; }
    }

    juce::var toVar (const Patch& p)
    {
        auto* o = new juce::DynamicObject();
        o->setProperty ("name", juce::String (p.name));
        for (const auto& f : floats) o->setProperty (f.key, q (p.*(f.field)));
        o->setProperty ("range", p.range);
        o->setProperty ("pulse", p.pulse);
        o->setProperty ("saw", p.saw);
        o->setProperty ("pwmManual", p.pwmManual);
        o->setProperty ("hpf", p.hpf);
        o->setProperty ("envNegative", p.envNegative);
        o->setProperty ("vcaGate", p.vcaGate);
        o->setProperty ("chorus", p.chorus);
        return juce::var (o);
    }

    Patch fromVar (const juce::var& v)
    {
        Patch p;
        p.name = v.getProperty ("name", "").toString().substring (0, 24).toStdString();
        for (const auto& f : floats)
            p.*(f.field) = juce::jlimit (0.0f, 1.0f, (float) v.getProperty (f.key, p.*(f.field)));
        p.range = juce::jlimit (0, 2, (int) v.getProperty ("range", p.range));
        p.pulse = (bool) v.getProperty ("pulse", p.pulse);
        p.saw = (bool) v.getProperty ("saw", p.saw);
        p.pwmManual = (bool) v.getProperty ("pwmManual", p.pwmManual);
        p.hpf = juce::jlimit (0, 3, (int) v.getProperty ("hpf", p.hpf));
        p.envNegative = (bool) v.getProperty ("envNegative", p.envNegative);
        p.vcaGate = (bool) v.getProperty ("vcaGate", p.vcaGate);
        p.chorus = juce::jlimit (0, 2, (int) v.getProperty ("chorus", p.chorus));
        return p;
    }

    juce::String toJson (const Bank& bank)
    {
        auto* root = new juce::DynamicObject();
        root->setProperty ("format", "Briino-106 patches");
        root->setProperty ("version", 1);
        juce::Array<juce::var> list;
        for (const auto& p : bank) list.add (toVar (p));
        root->setProperty ("patches", list);
        return juce::JSON::toString (juce::var (root));
    }

    bool fromJson (const juce::String& text, Bank& out, juce::String& error)
    {
        const auto v = juce::JSON::parse (text);
        if (v.getProperty ("format", "").toString() != "Briino-106 patches")
        {
            error = "Not a Briino-106 patch file";
            return false;
        }
        const auto* list = v.getProperty ("patches", juce::var()).getArray();
        if (list == nullptr || list->size() != numPatches)
        {
            error = "The file does not hold 128 patches";
            return false;
        }
        for (int i = 0; i < numPatches; ++i) out[(size_t) i] = fromVar (list->getReference (i));
        return true;
    }

    bool sameAs (const Bank& a, const Bank& b)
    {
        return toJson (a) == toJson (b);
    }
}
