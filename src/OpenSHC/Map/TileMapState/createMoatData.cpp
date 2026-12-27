#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00511430
    // FUNCTION: STRONGHOLDCRUSADER 0x005110B0
    int TileMapState::createMoatData(undefined4 playerID, uint x, uint y, int filled)
    {
        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
            return 0;
        }

        int existingMoatID = this->returnOwnedMoatAtTile(DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x);
        if (existingMoatID != 0) {
            return existingMoatID;
        }
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT && !DAT_BuildingsState.hasEnoughGoldForMoat()) {
            return 0;
        }

        for (int moatID = 1; moatID < countof(this->moats); moatID++) {
            if (this->moats[moatID].owner != 0) {
                continue;
            }

            if (moatID >= this->currentMoatCount) {
                this->currentMoatCount = moatID + 1;
            }
            this->moats[moatID].owner = playerID;
            this->moats[moatID].x = x;
            this->moats[moatID].y = y;
            this->moats[moatID].tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            this->moats[moatID].zeroOrTwo = 2;
            if (filled) {
                this->moats[moatID].stage = 2;
                this->moats[moatID].fillProgress = MDIG_STEPS_PER_TILE;
            } else {
                this->moats[moatID].stage = 1;
                this->moats[moatID].fillProgress = 0;
            }
            this->moatTileCount += 1;
            return moatID;
        }
        return 0;
    }

}
}
