// Crusader Extreme keeps the long map name in the lobby settings and has no upgrade of the old ones
#ifndef OPENSHC_EXTREME
#include "../Synchrony.func.hpp"

#include "OpenSHC/Globals/DAT_SkirmishLobbySetupStructureLongMapName.hpp"
#include "OpenSHC/Globals/SEC_SkirmishLobbySetupStructure.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADER 0x00486AD0
void Synchrony::VersionUpgradeOldSection1124()
{
    SEC_SkirmishLobbySetupStructure.mapu4int2 = DAT_SkirmishLobbySetupStructureLongMapName.mapu4int2;
    SEC_SkirmishLobbySetupStructure.mbr_0x4 = DAT_SkirmishLobbySetupStructureLongMapName.mbr_0x4;
    strcpy(SEC_SkirmishLobbySetupStructure.mapName, DAT_SkirmishLobbySetupStructureLongMapName.mapName);
    for (int i = 0; i < 9; ++i) {
        SEC_SkirmishLobbySetupStructure.roundTableOrderArray[i]
            = DAT_SkirmishLobbySetupStructureLongMapName.roundTableOrderArray[i];
        SEC_SkirmishLobbySetupStructure.playerGroupArray[i]
            = DAT_SkirmishLobbySetupStructureLongMapName.playerGroupArray[i];
        SEC_SkirmishLobbySetupStructure.currentAIArray[i]
            = DAT_SkirmishLobbySetupStructureLongMapName.currentAIArray[i];
        SEC_SkirmishLobbySetupStructure.aiVariationArray[i]
            = DAT_SkirmishLobbySetupStructureLongMapName.aiVariationArray[i];
    }
    memcpy(
        &SEC_SkirmishLobbySetupStructure.slot1Position, &DAT_SkirmishLobbySetupStructureLongMapName.slot1Position, 8);
    SEC_SkirmishLobbySetupStructure.currentPlayerSlotID
        = DAT_SkirmishLobbySetupStructureLongMapName.currentPlayerSlotID;
    SEC_SkirmishLobbySetupStructure.currentAdvantageBalance
        = DAT_SkirmishLobbySetupStructureLongMapName.currentAdvantageBalance;
    SEC_SkirmishLobbySetupStructure.currentAdvantageGroup
        = DAT_SkirmishLobbySetupStructureLongMapName.currentAdvantageGroup;
    SEC_SkirmishLobbySetupStructure.mbr_0x80 = DAT_SkirmishLobbySetupStructureLongMapName.mbr_0x80;
    for (int i = 0; i < 9; ++i) {
        SEC_SkirmishLobbySetupStructure.playerLordTypeArray[i]
            = DAT_SkirmishLobbySetupStructureLongMapName.playerLordTypeArray[i];
    }
    SEC_SkirmishLobbySetupStructure.mbr_0xf0 = DAT_SkirmishLobbySetupStructureLongMapName.mbr_0xf0;
    SEC_SkirmishLobbySetupStructure.selectedLordType = DAT_SkirmishLobbySetupStructureLongMapName.selectedLordType;
    SEC_SkirmishLobbySetupStructure.popularity = DAT_SkirmishLobbySetupStructureLongMapName.popularity;
    SEC_SkirmishLobbySetupStructure.mapSelectionRelativeSelected
        = DAT_SkirmishLobbySetupStructureLongMapName.mapSelectionRelativeSelected;
    SEC_SkirmishLobbySetupStructure.mapSelectionScrollOffset
        = DAT_SkirmishLobbySetupStructureLongMapName.mapSelectionScrollOffset;
    SEC_SkirmishLobbySetupStructure.mbr_0xfc = DAT_SkirmishLobbySetupStructureLongMapName.mbr_0xfc;
}

}
#endif
