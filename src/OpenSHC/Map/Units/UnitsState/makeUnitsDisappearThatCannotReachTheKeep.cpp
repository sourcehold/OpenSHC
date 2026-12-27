#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530A70
        // FUNCTION: STRONGHOLDCRUSADER 0x00530650
        void UnitsState::makeUnitsDisappearThatCannotReachTheKeep(int playerID)
        {
            dword _areaOfKeep = DAT_TileMapState.PathConnectionLayer[DAT_GameState.playerDataArray[playerID]
                    .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                    .tileEntry];
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].owner != playerID) {
                    continue;
                }
                if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[unitID].isSelectable_OR_matchTime != 0) {
                    continue;
                }
                if (this->units[unitID].dying) {
                    continue;
                }
                if (this->units[unitID].isStalked != 0) {
                    continue;
                }
                if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        playerID, _areaOfKeep, DAT_TileMapState.PathConnectionLayer[this->units[unitID].tile], 0)
                    != 0) {
                    continue;
                }
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                this->units[unitID].animationCycleNumber = 0;
                this->units[unitID].disappearFadeAlphaCountdown = 0;
                this->units[unitID].dying = 1;
            }
        }

    }
}
}
