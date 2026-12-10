/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Audio/SFX/SFXState.hpp'
*/

#pragma once

#include "OpenSHC/Audio/SFX/AmbientSFXType.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Audio/SFX/SoundStructure1.hpp"
#include "OpenSHC/Audio/SFX/SoundStructure2.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        using OpenSHC::Audio::SFX::AmbientSFXType;
        using OpenSHC::Audio::SFX::SoundEffectID;
        using OpenSHC::Audio::SFX::SoundStructure1;
        using OpenSHC::Audio::SFX::SoundStructure2;
        using OpenSHC::Audio::SFX::SpeechEffectID;
        using OpenSHC::DE::SHCDE::eSFX;
        using OpenSHC::Map::Units::UnitType;

#pragma pack(push, 1)

        // SIZE: 0x00008E90
        class SFXState {
        public:
            int DAT_SFXCounter1; // 0x00000000 length: 4
            int highestSFXCounter; // 0x00000004 length: 4
            char* DAT_SoundFileNameArrayMemoryPointer; // 0x00000008 length: 4
            char* DAT_SoundFileNamePointersArray[1000]; // 0x0000000C length: 4000
            int DAT_SoundVolumeArray[1000]; // 0x00000FAC length: 4000
            int DAT_SoundTotalCount; // 0x00001F4C length: 4
            SoundStructure1 DAT_SoundStructures[1000]; // 0x00001F50 length: 24000
            SoundStructure2 DAT_SoundStructures2[270]; // 0x00007D10 length: 4320
            int ambientEventCounters[10][4]; // 0x00008DF0 length: 160

        private:
            SFXState(SFXState const&);
            void operator=(SFXState const&);

        public:
            SFXState() {};
            ~SFXState() {};

            // Constructor
            SFXState* Constructor_SFXState();

            void Destructor_SFXState();

            void loadWavSounds(char* param_1);

            void setUpSFXToPlayUnk(SoundEffectID sfxOffsetInArray);

            void setSoundWithVariation(int unknownSfxID, int volumePercentage);

            void scheduleSFXVariation(int sfxGroupID, int variationIndex);

            void playSFXAtLocation(int xPosition, int yPosition, eSFX sfxOffsetInArray);

            void playSFXAtLocationFullVolume(int xPosition, int yPosition, int sfxOffsetInArray);

            void resetScheduledSoundRequests();

            void Constructor_SFXState_resetAmbientEventCounters();

            void notifyAmbientSoundEvent(int ambientSoundType);

            void playAmbientSoundStreamUnk(AmbientSFXType ambientSoundIndexUnk);

            void playAmbientSoundStream2Unk(int ambientSoundIndexUnk);

            int getSoundVolumeForFilename(char const* soundFileName);

            void playUnitSpeechEffect(uint speechEffectID);

            void playSpeechSFX(SpeechEffectID speechID);

            void playWAVSFX(char const* wav_filename);

            void playOnSpeechSfxStream(char* filename);

            void playSpeechSFXFile(char* filename);

            void playVictoryMusic678();

            void playSFXWeAreUnderAttack();

            void tweakVolume(int param_1, float param_2, int currentStreamID);

            void readVolumeFileAndSetupSoundVolumes();

            void playUnitSpeech(UnitType unitType, int actionID);

            void loadSFX(int param_1);

            void updateAmbientSoundStream();

            void playSFXVoices();

            void soundRelatedMethod1();
        };

        static_assert_cpp98_obj(sizeof(SFXState) == 36496, SFXState);

#pragma pack(pop)

    } // namespace SFX
} // namespace Audio
} // namespace OpenSHC
