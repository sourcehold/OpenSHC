#include "../AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Buildings::BuildingTypeShort;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00463480
        // FUNCTION: STRONGHOLDCRUSADER 0x00463270
        void AlphaAndButtonSurface::processBuildingClickBonus(int buildingIndex)
        {
            if (buildingIndex <= 0) {
                return;
            }
            int const _playerIndex = DAT_BuildingsState.buildings[buildingIndex].owner;
            if (DAT_GameState.mapAndTime.playerTeams[_playerIndex]
                    != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                && (DAT_GameSynchronyState.currentPlayerFullIDArray[_playerIndex] != -1
                    || DAT_GameSynchronyState.currentAIArray[_playerIndex] == 0)) {
                return;
            }
            DAT_BuildingsState.extendResourceCountdownForPlayerBuildingsOfType(
                (BuildingType)DAT_BuildingsState.buildings[buildingIndex].buildingType, 1, _playerIndex);
            BuildingTypeShort const _buildingType = DAT_BuildingsState.buildings[buildingIndex].buildingType;
            if (_buildingType == OpenSHC::Map::Buildings::BT_MANORHOUSE
                || _buildingType == OpenSHC::Map::Buildings::BT_STONEKEEP
                || _buildingType == OpenSHC::Map::Buildings::BT_STRONGHOLD
                || _buildingType == OpenSHC::Map::Buildings::BT_CAMPGROUND) {
                DAT_BuildingsState.displayPopularityAndGoldPopups(buildingIndex, 0, 0, 0);
            }
        }

    }
}
}
