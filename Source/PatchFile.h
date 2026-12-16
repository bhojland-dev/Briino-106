#pragma once
#include <juce_core/juce_core.h>
#include "Patch.h"

// The TAPE buttons' file: all 128 patches as readable JSON (extension .briino106).
namespace briino::patchfile
{
    juce::var toVar (const Patch&);
    Patch fromVar (const juce::var&);

    juce::String toJson (const Bank&);
    bool fromJson (const juce::String& text, Bank& out, juce::String& error);

    // VERIFY: true if the file holds exactly these patches.
    bool sameAs (const Bank& a, const Bank& b);

    inline const char* extension() { return ".briino106"; }
}
