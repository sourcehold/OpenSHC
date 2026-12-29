#include "../IO.func.hpp"

#include "OpenSHC/Globals/DAT_ProtocolDefinedData.hpp"

namespace OpenSHC {

// The language versions have no Base64 encoding (ProtocolDefinedData)
#ifndef UNICODE
// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004871A0
// FUNCTION: STRONGHOLDCRUSADER 0x00487090
char IO::Base64Encode_CharacterLookup(char param_1)
{
    if ('?' < param_1) {
        return '=';
    }
    return DAT_ProtocolDefinedData.base64Alphabet[param_1];
}

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004871C0
// FUNCTION: STRONGHOLDCRUSADER 0x004870B0
int IO::Base64Encode(char* input, int length, char* output, Base64State* state)
{
    char* inputEnd = input + length;
    char* outputRunPtr = output;

    char carryByte = state->carryByte;
    switch (state->phase) {
        for (;;) {
        case 0: {
            if (input == inputEnd) {
                state->phase = 0;
                state->carryByte = carryByte;
                return outputRunPtr - output;
            }
            char currentByte = *input;
            ++input;
            *outputRunPtr = OpenSHC::IO::Base64Encode_CharacterLookup(currentByte >> 2 & 0x3f);
            ++outputRunPtr;
            carryByte = (currentByte & 0x3) << 4;
        }
        case 1: {
            if (input == inputEnd) {
                state->phase = 1;
                state->carryByte = carryByte;
                return outputRunPtr - output;
            }
            char currentByte = *input;
            ++input;
            *outputRunPtr = OpenSHC::IO::Base64Encode_CharacterLookup(currentByte >> 4 & 0xf | carryByte);
            ++outputRunPtr;
            carryByte = (currentByte & 0xf) << 2;
        }
        case 2: {
            if (input == inputEnd) {
                state->phase = 2;
                state->carryByte = carryByte;
                return outputRunPtr - output;
            }
            char currentByte = *input;
            ++input;
            *outputRunPtr = OpenSHC::IO::Base64Encode_CharacterLookup(currentByte >> 6 & 0x3 | carryByte);
            ++outputRunPtr;
            carryByte = currentByte & 0x3f;
            *outputRunPtr = OpenSHC::IO::Base64Encode_CharacterLookup(carryByte);
            ++outputRunPtr;
            ++state->lineCharacterCounter;
            if (state->lineCharacterCounter != 7200) {
                continue;
            }
            *outputRunPtr = '\n';
            ++outputRunPtr;
            state->lineCharacterCounter = 0;
        }
        }
    }
    return 0;
}

#endif
}
