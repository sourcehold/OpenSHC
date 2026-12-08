#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005217E0
        void TribesState::playUnitSelectionSound(int tribeID)
        {
            int const unitID
                = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
            bool isSiege;
            {
                int selectedCount;
                switch (MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getMajoritySelectedUnitType, this)(
                    tribeID, &selectedCount)) {
                case Map::Units::UT_E_SWORD:
                    if (selectedCount == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_SWORDWALK_1);
                    } else if (selectedCount == 2) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_SWORDWALK_2);
                    } else if (selectedCount >= 3) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_SWORDWALK_3);
                    }
                    return;
                case Map::Units::UT_E_KNIGHT: {
                    // The volatile read loads the count straight into its register; a plain copy goes through eax.
                    int const count = *(int volatile*)&selectedCount;
                    if (count == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_HORSES_1);
                    } else {
                        if (count == 2 || count == 3) {
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume,
                                DAT_SFXState::ptr)(DAT_UnitsState::instance.units[unitID].x,
                                DAT_UnitsState::instance.units[unitID].y, DE::SHCDE::FX_HORSES_3);
                        }
                        if (count >= 4) {
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume,
                                DAT_SFXState::ptr)(DAT_UnitsState::instance.units[unitID].x,
                                DAT_UnitsState::instance.units[unitID].y, DE::SHCDE::FX_HORSES_4);
                        }
                    }
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                        DE::SHCDE::FX_HORSE_WHINNY);
                    return;
                }
                case Map::Units::UT_A_HARCHER: {
                    if (selectedCount == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_HORSE_ARCHER1);
                    } else if (selectedCount <= 4) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_HORSE_ARCHER2);
                    } else {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                            DE::SHCDE::FX_HORSE_ARCHER3);
                    }
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                        DE::SHCDE::FX_HORSE_WHINNY);
                    return;
                }
                case Map::Units::UT_S_CATAPULT:
                case Map::Units::UT_S_TOWER:
                case Map::Units::UT_S_BATTERINGRAM:
                    isSiege = true;
                    break;
                case Map::Units::UT_E_ENGINEER:
                    isSiege = false;
                    break;
                default:
                    return;
                }
            }
            if (isSiege) {
                int const requiredEngineers = MACRO_CALL_MEMBER(
                    Map::Units::UnitsState_Func::getRemainingRequiredEngineers, DAT_UnitsState::ptr)(unitID);
                if (requiredEngineers > 0) {
                    if (DAT_UnitsState::instance.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == 0
                        || requiredEngineers > 3) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(14);
                        return;
                    }
                    if (requiredEngineers == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(11);
                        return;
                    }
                    if (requiredEngineers == 2) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(12);
                        return;
                    }
                    if (requiredEngineers == 3) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(13);
                    }
                    return;
                }
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                    DAT_UnitsState::instance.units[unitID].x, DAT_UnitsState::instance.units[unitID].y,
                    DE::SHCDE::FX_SIEGE_ROLL);
                return;
            }
            if (DAT_UnitsState::instance.units[unitID].unitType != Map::Units::UT_E_ENGINEER) {
                return;
            }
            if (DAT_UnitsState::instance.units[unitID].resourceToDeposit == 0) {
                return;
            }
            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(36);
        }

    }
}
}
