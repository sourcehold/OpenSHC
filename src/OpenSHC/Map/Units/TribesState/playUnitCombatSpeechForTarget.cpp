#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521E10
        // FUNCTION: STRONGHOLDCRUSADER 0x00521A90
        void TribesState::playUnitCombatSpeechForTarget(int selectionID, int unitID)
        {
            int selectedCount;
            int const otherUnitID = DAT_UnitsState.selectionContainsCombatUnit(1);
            UnitType const unitType = this->getMajoritySelectedUnitType(selectionID, &selectedCount);
            int const tribeSize = DAT_TribesState.tribes[selectionID].size;
            switch (unitType) {
            case Map::Units::UT_E_ARCHER:
            case Map::Units::UT_E_XBOW:
            case Map::Units::UT_A_ARCHER:
            case Map::Units::UT_A_SLINGER:
            case Map::Units::UT_A_HARCHER:
            case Map::Units::UT_A_FIRETHROWER: {
                // fixme: range stays unassigned for any other type, as in the original, which then reads the
                // unitID parameter's stack slot. The six types of this case group cover every way in.
                int range;
                if (unitType == Map::Units::UT_E_ARCHER) {
                    range = DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_ARROW_AND_DEFAULT]
                        * DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_ARROW_AND_DEFAULT];
                } else if (unitType == Map::Units::UT_E_XBOW) {
                    range = DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_CROSSBOWARROW]
                        * DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_CROSSBOWARROW];
                } else if (unitType == Map::Units::UT_A_ARCHER) {
                    range = DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_ARROW_AND_DEFAULT]
                        * DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_ARROW_AND_DEFAULT];
                } else if (unitType == Map::Units::UT_A_SLINGER) {
                    range = DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_SLINGER]
                        * DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_SLINGER];
                } else if (unitType == Map::Units::UT_A_HARCHER) {
                    range = DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_ARROW_AND_DEFAULT]
                        * DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_ARROW_AND_DEFAULT];
                } else if (unitType == Map::Units::UT_A_FIRETHROWER) {
                    range = DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_FIRETHROWER]
                        * DAT_EntityDefinedData.EntityTypeArrayForProjectileRange[Map::Entities::ET_FIRETHROWER];
                }
                int const otherX = DAT_UnitsState.units[otherUnitID].x;
                int const otherY = DAT_UnitsState.units[otherUnitID].y;
                int const unitX = DAT_UnitsState.units[unitID].x;
                int const unitY = DAT_UnitsState.units[unitID].y;
                if ((otherX - unitX) * (otherX - unitX) + (otherY - unitY) * (otherY - unitY) > range) {
                    DAT_SFXState.playUnitSpeech(unitType, 30);
                } else {
                    DAT_SFXState.playUnitSpeech(unitType, 25);
                }
                if (unitType != Map::Units::UT_A_HARCHER) {
                    return;
                }
                if (selectedCount == 1) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSE_ARCHER1);
                } else if (selectedCount <= 4) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSE_ARCHER2);
                } else {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSE_ARCHER3);
                }
                DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                    DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSE_WHINNY);
                return;
            }
            case Map::Units::UT_E_KNIGHT: {
                // volatile: a plain copy costs an extra move
                int const count = *(int volatile*)&selectedCount;
                if (count == 1) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSES_1);
                } else {
                    if (count == 2 || count == 3) {
                        DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                            DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSES_3);
                    }
                    if (count >= 4) {
                        DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                            DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSES_4);
                    }
                }
                DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                    DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSE_WHINNY);
                DAT_SFXState.playUnitSpeech(unitType, 21);
                if (tribeSize >= 15) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_HORSE_ARMY_CHARGE);
                }
                return;
            }
            case Map::Units::UT_E_SWORD:
                if (selectedCount == 1) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_SWORDWALK_1);
                } else if (selectedCount == 2) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_SWORDWALK_2);
                } else if (selectedCount >= 3) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_SWORDWALK_3);
                }
                DAT_SFXState.playUnitSpeech(unitType, 21);
                if (tribeSize >= 15) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_ARMY_CHARGE);
                }
                return;
            case Map::Units::UT_E_SPEAR:
                DAT_SFXState.playUnitSpeech(unitType, 21);
                if (tribeSize >= 15) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_ARMY_CHARGE);
                }
                return;
            case Map::Units::UT_E_PIKE:
            case Map::Units::UT_E_MACE:
            case Map::Units::UT_E_MONK: {
                UnitTypeShort const targetType = DAT_UnitsState.units[unitID].unitType;
                if (targetType == Map::Units::UT_E_KNIGHT || targetType == Map::Units::UT_E_SWORD
                    || targetType == Map::Units::UT_LORD) {
                    DAT_SFXState.playUnitSpeech(unitType, 17);
                } else {
                    DAT_SFXState.playUnitSpeech(unitType, 21);
                }
                if (tribeSize >= 15) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_ARMY_CHARGE);
                }
                return;
            }
            case Map::Units::UT_A_SWORDSMAN:
                if (tribeSize >= 15) {
                    DAT_SFXState.playSFXAtLocationFullVolume(DAT_UnitsState.units[otherUnitID].x,
                        DAT_UnitsState.units[otherUnitID].y, DE::SHCDE::FX_ARMY_CHARGE);
                }
                return;
            default: {
                UnitTypeShort const targetType = DAT_UnitsState.units[unitID].unitType;
                if (targetType != Map::Units::UT_E_KNIGHT && targetType != Map::Units::UT_E_SWORD
                    && targetType != Map::Units::UT_E_MACE && targetType != Map::Units::UT_E_PIKE
                    && targetType != Map::Units::UT_LORD) {
                    DAT_SFXState.playUnitSpeech(unitType, 21);
                    return;
                }
                DAT_SFXState.playUnitSpeech(unitType, 17);
                return;
            }
            case Map::Units::UT_E_ENGINEER:
                return;
            }
        }

    }
}
}
