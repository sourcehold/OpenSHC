#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::Resources::ResourceType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005011A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00500E20
    void WallAndPitchState::destroyWall(int playerID, int count, int amount, int param_4)
    {
        if (param_4 == 0) {
            DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_STONE, amount);
        } else {
            DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_WOOD, amount);
        }
        for (int i = 0; i < count; i++) {
            int const _tile = this->receivedWallPlacementInfoArray[i].tile_OR_pitchID;
            int const _y = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
            DAT_TileMapState.DamageLayer[_tile] = this->receivedWallPlacementInfoArray[i].damage;
            DAT_TileMapState.HeightLayer[_tile] = this->receivedWallPlacementInfoArray[i].height;
            DAT_TileMapState.LogicLayer[_tile] &= ~(LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_CRENEL
                | LogicHelpers::L_STAIRS | LogicHelpers::L_LOW_WALL | LogicHelpers::L_BOULDERS | LogicHelpers::L_PEBBLES
                | LogicHelpers::L_CRENEL_MERLON);
            DAT_TileMapState.LogicLayer[_tile] |= this->receivedWallPlacementInfoArray[i].logic;
            int const _tileDelta = _tile - DAT_ViewportRenderState.translationMatrix[_y].addXgetTile;
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(_y, _tile);
            DAT_PathFindingState.updateWalkAndPathLayer(9, (uint)_tileDelta, _y);
        }
        DAT_MinimapViewState.triggerMinimapRedraw(1);
    }

}
}
