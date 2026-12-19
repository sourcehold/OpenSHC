/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Audio/SFX/SFXDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/Audio/SFX/MusicSfx.hpp"

#include "mmsystem.h"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        using OpenSHC::Audio::SFX::MusicSfx;

#pragma pack(push, 1)
        // SIZE: 0x000004EC
        typedef struct SFXDefinedData {

            MMRESULT SomeTimerIdentifier; // 0x00000000 length: 4
            MusicSfx Pointers[116]; // 0x00000004 length: 928
            int battleTrackTransitions[8][8]; // 0x000003A4 length: 256
            int battleTrackMoods[8]; // 0x000004A4 length: 32
            uint MusicDelays[6]; // 0x000004C4 length: 24
            int lastUsedSpeechStream; // 0x000004DC length: 4
            int speechStreamCursor; // 0x000004E0 length: 4
            int tutorialSpeechStream; // 0x000004E4 length: 4
            undefined1 padding_0x4e8[4]; // 0x000004E8 length: 4

        } SFXDefinedData;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(SFXDefinedData) == 1260, SFXDefinedData);
    } // namespace SFX
} // namespace Audio
} // namespace OpenSHC
