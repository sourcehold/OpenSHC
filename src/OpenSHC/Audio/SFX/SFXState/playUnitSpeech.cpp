// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../SFXState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_LastSpeechSFXFilename.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_SpeechDefinedData.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044B440
        // FUNCTION: STRONGHOLDCRUSADER 0x0044B210
        void SFXState::playUnitSpeech(UnitType unitType, int actionID)
        {
            int variationIndex = 0;

            int _soundSet;
            switch (unitType) {

            case Map::Units::UT_A_ARCHER:
                _soundSet = 11;
                break;
            case Map::Units::UT_A_SLINGER:
                _soundSet = 12;
                break;
            case Map::Units::UT_A_ASSASSIN:
                _soundSet = 13;
                break;
            case Map::Units::UT_A_SLAVE:
                _soundSet = 14;
                break;
            case Map::Units::UT_A_FIRETHROWER:
                _soundSet = 15;
                break;
            case Map::Units::UT_A_SWORDSMAN:
                _soundSet = 16;
                break;
            case Map::Units::UT_A_HARCHER:
                _soundSet = 17;
                break;
            case Map::Units::UT_E_ARCHER:
                _soundSet = 0;
                break;
            case Map::Units::UT_E_XBOW:
                _soundSet = 1;
                break;
            case Map::Units::UT_E_SPEAR:
                _soundSet = 2;
                break;
            case Map::Units::UT_E_PIKE:
                _soundSet = 4;
                break;
            case Map::Units::UT_E_MACE:
                _soundSet = 3;
                break;
            case Map::Units::UT_E_SWORD:
                _soundSet = 5;
                break;
            case Map::Units::UT_E_KNIGHT:
                _soundSet = 6;
                break;
            case Map::Units::UT_E_LADDER:
                _soundSet = 9;
                break;
            case Map::Units::UT_TUNNELER:
                _soundSet = 8;
                break;
            case Map::Units::UT_E_MONK:
                _soundSet = 7;
                break;
            case Map::Units::UT_E_ENGINEER:
                _soundSet = 10;
                break;
            case Map::Units::UT_S_CATAPULT:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(1);
                    return;
                }
                if (actionID == 6) {
                    this->playUnitSpeechEffect(7);
                    return;
                }
                if (actionID == 16) {
                    this->playUnitSpeechEffect(16);
                    return;
                }
                _soundSet = 10;
                break;
            case Map::Units::UT_S_TREBUCHET:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(2);
                    return;
                }
                if (actionID == 17) {
                    this->playUnitSpeechEffect(17);
                    return;
                }
                if (actionID == 6) {
                    return;
                }
                _soundSet = 10;
                break;
            case Map::Units::UT_S_MANGONEL:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(0);
                    return;
                }
                if (actionID == 15) {
                    this->playUnitSpeechEffect(15);
                    return;
                }
                if (actionID == 6) {
                    return;
                }
                _soundSet = 10;
                break;
            case Map::Units::UT_S_TOWER:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(3);
                    return;
                }
                if (actionID == 6) {
                    this->playUnitSpeechEffect(8);
                    return;
                }
                _soundSet = 10;
                break;
            case Map::Units::UT_S_BATTERINGRAM:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(4);
                    return;
                }
                if (actionID == 6) {
                    this->playUnitSpeechEffect(9);
                    return;
                }
                if (actionID == 19) {
                    this->playUnitSpeechEffect(19);
                    return;
                }
                _soundSet = 10;
                break;
            case Map::Units::UT_S_SHIELD:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(5);
                    return;
                }
                if (actionID == 6) {
                    this->playUnitSpeechEffect(10);
                    return;
                }
                _soundSet = 10;
                break;
            case Map::Units::UT_S_BALLISTA:
            case Map::Units::UT_S_FBALLISTA:
                if (actionID == 0) {
                    this->playUnitSpeechEffect(6);
                    return;
                }
                if (actionID == 18) {
                    this->playUnitSpeechEffect(18);
                    return;
                }
                if (actionID == 6) {
                    return;
                }
                _soundSet = 10;
                break;
            default:
                return;
            }

            if (actionID < 0 || _soundSet >= 18 || actionID >= 42
                || !DAT_SpeechDefinedData.UnitSpeech[actionID].numberOfVariations) {
                return;
            }

            int const numberOfVariations = DAT_SpeechDefinedData.UnitSpeech[actionID].numberOfVariations;
            if (1 < numberOfVariations) {
                /* Calculate action speech variation. */
                variationIndex = DAT_SpeechDefinedData.UnitSpeech[actionID].variationCounter[_soundSet]++;
                if (DAT_SpeechDefinedData.UnitSpeech[actionID].variationCounter[_soundSet] >= numberOfVariations) {
                    DAT_SpeechDefinedData.UnitSpeech[actionID].variationCounter[_soundSet] = 0;
                }
            }
            char _filename[64];
            OS::_sprintf(_filename, s_fx_speech_s_005a4d68,
                DAT_SpeechDefinedData.UnitSpeech[variationIndex + actionID].filenames[_soundSet]);
            if (OS::__stricmp(_filename, DAT_LastSpeechSFXFilename)
                || (!DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_1)
                    && !DAT_SoundSystemState.isSampleOrStreamPlaying(MSS::enums::SND_STR_SPEECH_2))) {
                strcpy(DAT_LastSpeechSFXFilename, _filename);
                DAT_SoundSystemState.playSoundOnSpeechStream(_filename);
            }
        }

    }
}
}
