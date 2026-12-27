#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode2;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500FA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00500C20
    void WallAndPitchState::startBuildingDestructionConfirmation(int buildingID)
    {
        if ((DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER)
            && (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT)) {
            int buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
            if (buildingType >= OpenSHC::Map::Buildings::BT_MANORHOUSE
                && buildingType <= OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                this->countdown = 0;
                return;
            }
            this->state = 0;
            this->countdown = QDRF_WINDOW_TICKS;
            this->id = buildingID;
            this->uid = DAT_BuildingsState.buildings[buildingID].uid;
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        }
    }

}
}
