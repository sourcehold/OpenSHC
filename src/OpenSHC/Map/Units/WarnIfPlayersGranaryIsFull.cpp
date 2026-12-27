#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/BOOLEnum_00ee0fd0.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DWORD_00ee0fcc.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00531220
    // FUNCTION: STRONGHOLDCRUSADER 0x00530E00
    void Units::WarnIfPlayersGranaryIsFull()
    {
        // guard of the function-local static holding the last warning time
        if (!(BOOLEnum_00ee0fd0 & TRUE)) {
            BOOLEnum_00ee0fd0 |= TRUE;
            DWORD_00ee0fcc = timeGetTime() - 60000;
        }
        if (timeGetTime() - DWORD_00ee0fcc <= 60000) {
            return;
        }
        int const currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
        for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState == OpenSHC::Map::Buildings::BLS_NORMAL
                && DAT_BuildingsState.buildings[buildingID].buildingType == OpenSHC::Map::Buildings::BT_GRANARY
                && DAT_BuildingsState.buildings[buildingID].owner == currentPlayer) {
                // "The granary is full my lord"
                DAT_SFXState.playWAVSFX(s_placement_warning10_wav_005abbd8);
                DWORD_00ee0fcc = timeGetTime() - SEC_RNG.currentNumber2 % 5000;
                return;
            }
        }
    }

}
}
