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

        // FUNCTION: STRONGHOLDCRUSADER 0x004A1C40
        BOOLEnum PathFindingState::isTileInRangeOfKeepRange(int playerID, uint x, uint y, int range)
        {
            bool const onMap = x <= MC_MAP_XY_LIMIT_MIN_1 && y <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] != 0;
            if (!onMap) {
                return FALSE;
            }
            if (DAT_GameState::instance.playerDataArray[playerID].buildingEntryInfos[BEIE_KEEP].id != 0) {
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                    DAT_DirectionAlgorithmState::ptr)(x, y,
                    DAT_GameState::instance.playerDataArray[playerID].buildingEntryInfos[BEIE_KEEP].xEntry,
                    DAT_GameState::instance.playerDataArray[playerID].buildingEntryInfos[BEIE_KEEP].yEntry);
                if (DAT_DirectionAlgorithmState::instance.distanceHigh <= range) {
                    return FALSE;
                }
            }
            for (int player = 1; player < countof(DAT_GameState::instance.mapAndTime.playerTeams); ++player) {
                if (DAT_GameState::instance.mapAndTime.playerTeams[player]
                        == DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                    && DAT_GameState::instance.playerDataArray[player].buildingEntryInfos[BEIE_KEEP].id != 0) {
                    MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::setAxisBasedDistanceResult,
                        DAT_DirectionAlgorithmState::ptr)(x, y,
                        DAT_GameState::instance.playerDataArray[player].buildingEntryInfos[BEIE_KEEP].xEntry,
                        DAT_GameState::instance.playerDataArray[player].buildingEntryInfos[BEIE_KEEP].yEntry);
                    if (DAT_DirectionAlgorithmState::instance.distanceHigh <= range / 2) {
                        return FALSE;
                    }
                }
            }
            DAT_TileMapState::instance.buildingPlacementFailReason = OpenSHC::Map::Buildings::BRE_UNKNOWN_18;
            return TRUE;
        }

    }
}
}
