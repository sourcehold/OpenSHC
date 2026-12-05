#include "../../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitType;

        /*
          Arms from the byte table at 0x521a60 (indexed by unitType - 0x1b) and the jump
          table at 0x521a48: swordsman 0x521819, knight 0x5218aa, engineer 0x521a11,
          catapult / tower / battering ram 0x521983, horse archer 0x521915, and every other
          type the bare return at 0x521876. The import had the knight's arm on the ladderman,
          the knight sharing the swordsman's arm, the miner on the engineer's arm and the
          mangonel in place of the catapult.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x005217E0
        void TribesState::playUnitSelectionSound(int param_1)
        {
            int const unitID
                = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
            {
                /*
                  The selected count is address-taken, and MSVC does not tail-call while an
                  address-taken local is in scope. The siege and engineer arms end in tail
                  calls in the original, so they sit past the end of this block and the
                  switch reaches them through a goto.
                 */
                int selectedCount;
                switch (MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getMajoritySelectedUnitType, this)(
                    param_1, &selectedCount)) {
                case Map::Units::UT_E_SWORD:
                    if (selectedCount == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0xad);
                    } else if (selectedCount == 2) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0xae);
                    } else if (selectedCount >= 3) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0xaf);
                    }
                    return;
                case Map::Units::UT_E_KNIGHT: {
                    int const count = selectedCount;
                    if (count == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0x56);
                    } else {
                        if (count == 2 || count == 3) {
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume,
                                DAT_SFXState::ptr)(DAT_UnitsState::instance.units[unitID].x,
                                DAT_UnitsState::instance.units[unitID].y, 0x57);
                        }
                        if (count >= 4) {
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume,
                                DAT_SFXState::ptr)(DAT_UnitsState::instance.units[unitID].x,
                                DAT_UnitsState::instance.units[unitID].y, 0x58);
                        }
                    }
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0x59);
                    return;
                }
                case Map::Units::UT_A_HARCHER: {
                    if (selectedCount == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0xea);
                    } else if (selectedCount <= 4) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0xeb);
                    } else {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0xec);
                    }
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0x59);
                    return;
                }
                case Map::Units::UT_S_CATAPULT:
                case Map::Units::UT_S_TOWER:
                case Map::Units::UT_S_BATTERINGRAM:
                    goto siegeEngine;
                case Map::Units::UT_E_ENGINEER:
                    goto engineer;
                default:
                    return;
                }
            }
        siegeEngine: {
            int const requiredEngineers = MACRO_CALL_MEMBER(
                Map::Units::UnitsState_Func::getRemainingRequiredEngineers, DAT_UnitsState::ptr)(unitID);
            if (requiredEngineers > 0) {
                if (DAT_UnitsState::instance.units[unitID]
                            .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                        == 0
                    || requiredEngineers > 3) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(0xe);
                    return;
                }
                if (requiredEngineers == 1) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(0xb);
                    return;
                }
                if (requiredEngineers == 2) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(0xc);
                    return;
                }
                if (requiredEngineers == 3) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(0xd);
                }
                return;
            }
            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y, 0x68);
            return;
        }
        engineer:
            if (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_ENGINEER) {
                return;
            }
            if (DAT_UnitsState::instance.units[unitID].resourceToDeposit == 0) {
                return;
            }
            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(0x24);
        }
    }
}
}
