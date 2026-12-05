#include "../../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Audio::SFX::SpeechEffectID;

        /*
          When a catapult or trebuchet has no stone, the original plays only the
          out-of-ammunition speech and returns: it tail-calls playSpeechSFX and never
          reaches the unit speech. The import played both.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00521EF0
        void TribesState::playUnitMoveSpeech(undefined4 param_1)
        {
            int _unitID;
            UnitType _unitTypeID;
            _unitID
                = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
            /*
              The selected count is written into a block-scoped local that nothing reads
              afterwards. MSVC packs it into the parameter's home, and because its scope has
              ended, the two out-of-ammunition plays can be tail calls (`mov [esp + 4], 0x2e;
              jmp playSpeechSFX`). Passing `&param_1` keeps an address-taken variable alive
              and blocks the tail call.
             */
            {
                int selectedCount;
                _unitTypeID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getMajoritySelectedUnitType, this)(
                    param_1, &selectedCount);
            }
            switch (_unitTypeID) {
            case Map::Units::UT_E_ARCHER:
            case Map::Units::UT_E_XBOW:
            case Map::Units::UT_A_ARCHER:
            case Map::Units::UT_A_SLINGER:
            case Map::Units::UT_A_HARCHER:
            case Map::Units::UT_A_FIRETHROWER:
                /*
                  Any other ranged unit
                 */
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(_unitTypeID, 0x1d);
                return;
            case Map::Units::UT_S_CATAPULT:
                /*
                  Catapult
                 */
                if (DAT_UnitsState::instance.units[_unitID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    if (DAT_UnitsState::instance.units[_unitID].stoneAmmunition < 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSpeechSFX, DAT_SFXState::ptr)(
                            Audio::SFX::SEID_RESOURCE_NEED25);
                        return;
                    }
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(_unitTypeID, 0x10);
                }
                break;
            case Map::Units::UT_S_TREBUCHET:
                /*
                  Trebuchet
                 */
                if (DAT_UnitsState::instance.units[_unitID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    if (DAT_UnitsState::instance.units[_unitID].stoneAmmunition < 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSpeechSFX, DAT_SFXState::ptr)(
                            Audio::SFX::SEID_RESOURCE_NEED25);
                        return;
                    }
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(_unitTypeID, 0x11);
                }
                break;
            case Map::Units::UT_S_MANGONEL:
                /*
                  Mangonel
                 */
                if (DAT_UnitsState::instance.units[_unitID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(_unitTypeID, 0xf);
                }
                break;
            case Map::Units::UT_S_BALLISTA:
            case Map::Units::UT_S_FBALLISTA:
                /*
                  Ballista and fire ballista
                 */
                if (DAT_UnitsState::instance.units[_unitID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(_unitTypeID, 0x12);
                }
                break;
            case Map::Units::UT_S_BATTERINGRAM:
                /*
                  Battering ram
                 */
                if (DAT_UnitsState::instance.units[_unitID]
                        .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(_unitTypeID, 0x13);
                }
            }
        }

    }
}
}
