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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521B60
        // FUNCTION: STRONGHOLDCRUSADER 0x005217E0
        void TribesState::playUnitSelectionSound(int tribeID)
        {
            int const unitID = DAT_UnitsState.selectionContainsCombatUnit(1);
            bool isSiege;
            {
                int selectedCount;
                switch (this->getMajoritySelectedUnitType(tribeID, &selectedCount)) {
                case Map::Units::UT_E_SWORD:
                    if (selectedCount == 1) {
                        DAT_SFXState.playSFXAtLocationFullVolume(
                            DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_SWORDWALK_1);
                    } else if (selectedCount == 2) {
                        DAT_SFXState.playSFXAtLocationFullVolume(
                            DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_SWORDWALK_2);
                    } else if (selectedCount >= 3) {
                        DAT_SFXState.playSFXAtLocationFullVolume(
                            DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_SWORDWALK_3);
                    }
                    return;
                case Map::Units::UT_E_KNIGHT: {
                    // volatile: a plain copy costs an extra move
                    int const count = *(int volatile*)&selectedCount;
                    if (count == 1) {
                        DAT_SFXState.playSFXAtLocationFullVolume(
                            DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSES_1);
                    } else {
                        if (count == 2 || count == 3) {
                            DAT_SFXState.playSFXAtLocationFullVolume(
                                DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSES_3);
                        }
                        if (count >= 4) {
                            DAT_SFXState.playSFXAtLocationFullVolume(
                                DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSES_4);
                        }
                    }
                    DAT_SFXState.playSFXAtLocationFullVolume(
                        DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSE_WHINNY);
                    return;
                }
                case Map::Units::UT_A_HARCHER: {
                    if (selectedCount == 1) {
                        DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[unitID].x,
                            DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSE_ARCHER1);
                    } else if (selectedCount <= 4) {
                        DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[unitID].x,
                            DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSE_ARCHER2);
                    } else {
                        DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[unitID].x,
                            DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSE_ARCHER3);
                    }
                    DAT_SFXState.playSFXAtLocationFullVolume(
                        DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_HORSE_WHINNY);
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
                int const requiredEngineers = DAT_UnitsState.getRemainingRequiredEngineers(unitID);
                if (requiredEngineers > 0) {
                    if (DAT_UnitsState.units[unitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == 0
                        || requiredEngineers > 3) {
                        DAT_SFXState.playUnitSpeechEffect(14);
                        return;
                    }
                    if (requiredEngineers == 1) {
                        DAT_SFXState.playUnitSpeechEffect(11);
                        return;
                    }
                    if (requiredEngineers == 2) {
                        DAT_SFXState.playUnitSpeechEffect(12);
                        return;
                    }
                    if (requiredEngineers == 3) {
                        DAT_SFXState.playUnitSpeechEffect(13);
                    }
                    return;
                }
                DAT_SFXState.playSFXAtLocationFullVolume(
                    DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, DE::SHCDE::FX_SIEGE_ROLL);
                return;
            }
            if (DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_ENGINEER) {
                return;
            }
            if (DAT_UnitsState.units[unitID].resourceToDeposit == 0) {
                return;
            }
            DAT_SFXState.playUnitSpeechEffect(36);
        }

    }
}
}
