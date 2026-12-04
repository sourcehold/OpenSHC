#include "../../../Map.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"

#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitType;
        using Map::Units::UnitTypeInt;

        // FUNCTION: STRONGHOLDCRUSADER 0x00521A90
        void TribesState::playUnitCombatSpeechForTarget(int selectionID, int unitID)
        {
            int selectedCount;
            int const otherUnitID
                = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::selectionContainsCombatUnit, DAT_UnitsState::ptr)(1);
            UnitTypeInt const unitType = MACRO_CALL_MEMBER(
                Map::Units::TribesState_Func::getMajoritySelectedUnitType, this)(selectionID, &selectedCount);
            int const tribeSize = DAT_TribesState::instance.tribes[selectionID].size;
            switch (unitType) {
            case Map::Units::UT_E_ARCHER:
            case Map::Units::UT_E_XBOW:
            case Map::Units::UT_A_ARCHER:
            case Map::Units::UT_A_SLINGER:
            case Map::Units::UT_A_HARCHER:
            case Map::Units::UT_A_FIRETHROWER: {
                int range;
                if (unitType == Map::Units::UT_E_ARCHER) {
                    range = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[1]
                        * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[1];
                } else if (unitType == Map::Units::UT_E_XBOW) {
                    range = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[7]
                        * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[7];
                } else if (unitType == Map::Units::UT_A_ARCHER) {
                    range = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[1]
                        * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[1];
                } else if (unitType == Map::Units::UT_A_SLINGER) {
                    range = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[0x21]
                        * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[0x21];
                } else if (unitType == Map::Units::UT_A_HARCHER) {
                    range = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[1]
                        * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[1];
                } else if (unitType == Map::Units::UT_A_FIRETHROWER) {
                    range = DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[0x22]
                        * DAT_EntityDefinedData::instance.EntityTypeArrayForProjectileRange[0x22];
                } else {
                    range = unitID;
                }
                int const otherX = DAT_UnitsState::instance.units[otherUnitID].x;
                int const otherY = DAT_UnitsState::instance.units[otherUnitID].y;
                int const unitX = DAT_UnitsState::instance.units[unitID].x;
                int const unitY = DAT_UnitsState::instance.units[unitID].y;
                if ((otherX - unitX) * (otherX - unitX) + (otherY - unitY) * (otherY - unitY) > range) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                        (UnitType)unitType, 0x1e);
                } else {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                        (UnitType)unitType, 0x19);
                }
                if (unitType != Map::Units::UT_A_HARCHER) {
                    return;
                }
                if (selectedCount == 1) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xea);
                } else if (selectedCount <= 4) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xeb);
                } else {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xec);
                }
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                    DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y, 0x59);
                return;
            }
            case Map::Units::UT_E_KNIGHT: {
                int const count = selectedCount;
                if (count == 1) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0x56);
                } else {
                    if (count == 2 || count == 3) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[otherUnitID].x,
                            DAT_UnitsState::instance.units[otherUnitID].y, 0x57);
                    }
                    if (count >= 4) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                            DAT_UnitsState::instance.units[otherUnitID].x,
                            DAT_UnitsState::instance.units[otherUnitID].y, 0x58);
                    }
                }
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                    DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y, 0x59);
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                    (UnitType)unitType, 0x15);
                if (tribeSize >= 0xf) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xfa);
                }
                return;
            }
            case Map::Units::UT_E_SWORD:
                if (selectedCount == 1) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xad);
                } else if (selectedCount == 2) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xae);
                } else if (selectedCount >= 3) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0xaf);
                }
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                    (UnitType)unitType, 0x15);
                if (tribeSize >= 0xf) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0x14);
                }
                return;
            case Map::Units::UT_E_SPEAR:
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                    (UnitType)unitType, 0x15);
                if (tribeSize >= 0xf) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0x14);
                }
                return;
            case Map::Units::UT_E_PIKE:
            case Map::Units::UT_E_MACE:
            case Map::Units::UT_E_MONK: {
                UnitTypeShort const targetType = DAT_UnitsState::instance.units[unitID].unitType;
                if (targetType == Map::Units::UT_E_KNIGHT || targetType == Map::Units::UT_E_SWORD
                    || targetType == Map::Units::UT_LORD) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                        (UnitType)unitType, 0x11);
                } else {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                        (UnitType)unitType, 0x15);
                }
                if (tribeSize >= 0xf) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0x14);
                }
                return;
            }
            case Map::Units::UT_A_SWORDSMAN:
                if (tribeSize >= 0xf) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocationFullVolume, DAT_SFXState::ptr)(
                        DAT_UnitsState::instance.units[otherUnitID].x, DAT_UnitsState::instance.units[otherUnitID].y,
                        0x14);
                }
                return;
            default: {
                UnitTypeShort const targetType = DAT_UnitsState::instance.units[unitID].unitType;
                if (targetType != Map::Units::UT_E_KNIGHT && targetType != Map::Units::UT_E_SWORD
                    && targetType != Map::Units::UT_E_MACE && targetType != Map::Units::UT_E_PIKE
                    && targetType != Map::Units::UT_LORD) {
                    MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                        (UnitType)unitType, 0x15);
                    return;
                }
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeech, DAT_SFXState::ptr)(
                    (UnitType)unitType, 0x11);
                return;
            }
            case Map::Units::UT_E_ENGINEER:
                return;
            }
        }

    }
}
}
