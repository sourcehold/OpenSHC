#include "../TileMapState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_EDGEUnk;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_INNERUnk;

    // FUNCTION: STRONGHOLDCRUSADER 0x005116E0
    int TileMapState::placePitchDitch(int playerID, int x, int y)
    {
        if (x < 0 || x > MC_MAP_XY_LIMIT_INCLUSIVE || y < 0 || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
            return 0;
        }
        if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
            return 0;
        }

        int const existingPitchDitchID
            = this->getPitchDitchIDForTile(DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x);
        if (existingPitchDitchID != 0) {
            return existingPitchDitchID;
        }

        for (int pitchDitchID = 1; pitchDitchID < countof(this->pitchDitches); pitchDitchID++) {
            if (this->pitchDitches[pitchDitchID].owner != 0) {
                continue;
            }

            if (pitchDitchID >= this->maxPitchDitchCount) {
                this->maxPitchDitchCount = pitchDitchID + 1;
            }
            this->pitchDitches[pitchDitchID].owner = playerID;
            this->pitchDitches[pitchDitchID].uid = DAT_GameCore.uniqueGameObjectTracker;
            DAT_GameCore.uniqueGameObjectTracker++;
            this->pitchDitches[pitchDitchID].y = y;
            this->pitchDitches[pitchDitchID].x = x;
            this->pitchDitches[pitchDitchID].tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            this->pitchDitches[pitchDitchID].state = 0;
            this->pitchDitches[pitchDitchID].burnTimer = 0;
            this->pitchDitches[pitchDitchID].rng = SEC_RNG.currentNumber2;
            PitchDitch const& pitchDitch = this->pitchDitches[pitchDitchID];
            if (this->HeightLayer[pitchDitch.tile] > 4) {
                this->HeightLayer[pitchDitch.tile] -= 4;
            } else {
                this->HeightLayer[pitchDitch.tile] = 0;
            }
            SEC_RNG.nextRandomNumber2();
            this->LogicLayer[pitchDitch.tile] |= L_PLAIN2_AND_PITCH;
            this->MiscDisplayLayer[pitchDitch.tile] &= ~MD_RUBBLE_INNERUnk;
            this->MiscDisplayLayer[pitchDitch.tile] &= ~MD_RUBBLE_EDGEUnk;
            this->ChangedLayer[pitchDitch.tile] = 2;
            return pitchDitchID;
        }
        return 0;
    }

}
}
