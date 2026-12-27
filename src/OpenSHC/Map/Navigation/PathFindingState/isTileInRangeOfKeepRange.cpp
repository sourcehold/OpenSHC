#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Game::Player::Enums::BEIE_KEEP;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A1DB0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A1C40
        BOOLEnum PathFindingState::isTileInRangeOfKeepRange(int playerID, uint x, uint y, int range)
        {
            bool const onMap = DAT_ViewportRenderState.xyAreValid(x, y);
            if (!onMap) {
                return FALSE;
            }
            if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_KEEP].id != 0) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(x, y,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_KEEP].xEntry,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_KEEP].yEntry);
                if (DAT_DirectionAlgorithmState.distanceHigh <= range) {
                    return FALSE;
                }
            }
            for (int player = 1; player < countof(DAT_GameState.mapAndTime.playerTeams); ++player) {
                if (DAT_GameState.mapAndTime.playerTeams[player] == DAT_GameState.mapAndTime.playerTeams[playerID]
                    && DAT_GameState.playerDataArray[player].buildingEntryInfos[BEIE_KEEP].id != 0) {
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(x, y,
                        DAT_GameState.playerDataArray[player].buildingEntryInfos[BEIE_KEEP].xEntry,
                        DAT_GameState.playerDataArray[player].buildingEntryInfos[BEIE_KEEP].yEntry);
                    if (DAT_DirectionAlgorithmState.distanceHigh <= range / 2) {
                        return FALSE;
                    }
                }
            }
            DAT_TileMapState.buildingPlacementFailReason = OpenSHC::Map::Buildings::BFRE_TOO_FAR_FROM_CASTLE;
            return TRUE;
        }

    }
}
}
