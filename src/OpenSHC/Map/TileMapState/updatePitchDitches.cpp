#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Entities.func.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00511840
    // FUNCTION: STRONGHOLDCRUSADER 0x005114C0
    void TileMapState::updatePitchDitches()
    {
        if (DAT_GameState.gameTicksLoadBalancer % 10 == 3) {
            this->maxPitchDitchCount = 0;
            for (int id = 1; id < countof(this->pitchDitches); id++) {
                if (this->pitchDitches[id].owner != 0) {
                    this->maxPitchDitchCount = id + 1;
                }
            }
        }

        for (int id = 1; id < this->maxPitchDitchCount; id++) {
            if (this->pitchDitches[id].owner == 0) {
                continue;
            }
            int tile = this->pitchDitches[id].tile;
            if ((this->LogicLayer[tile] & L_PLAIN2_AND_PITCH) == 0 || this->pitchDitches[id].state == PDS_REMOVE) {
                this->destroyPitchDitch(id);
            } else if (this->pitchDitches[id].state == PDS_PLACED) {
                this->pitchDitches[id].state += 1;
                this->pitchDitches[id].burnTimer = 0;
            } else if (this->pitchDitches[id].state == PDS_BURNING) {
                this->pitchDitches[id].burnTimer += 1;
                if (this->pitchDitches[id].burnTimer == PDFI_TICKS_BEFORE_SPREADING) {
                    this->pitchDitches[id].state += 1;
                    this->pitchDitches[id].burnTimer = 0;
                    int height = DAT_TileMapState.HeightLayer[tile];
                    for (int i = 0; i < countof(DAT_TerrainDefinedData.PitchDitchSpreadOffsets); i++) {
                        int neighbour = DAT_ViewportRenderState
                                            .translationMatrix[this->pitchDitches[id].y
                                                + DAT_TerrainDefinedData.PitchDitchSpreadOffsets[i].y]
                                            .addXgetTile
                            + this->pitchDitches[id].x + DAT_TerrainDefinedData.PitchDitchSpreadOffsets[i].x;
                        if ((this->LogicLayer[neighbour] & L_PLAIN2_AND_PITCH) == 0) {
                            continue;
                        }
                        int other = this->getPitchDitchIDForTile(neighbour);
                        if (other == 0 || this->pitchDitches[other].state != PDS_READY) {
                            continue;
                        }
                        if (abs(height - DAT_TileMapState.HeightLayer[neighbour]) < PDFI_MAX_SPREAD_HEIGHT_DIFFERENCE) {
                            OpenSHC::Map::Entities::SetPlaceOnFire(this->pitchDitches[other].owner,
                                this->pitchDitches[other].x * 8, this->pitchDitches[other].y * 8,
                                DAT_TileMapState.HeightLayer[this->pitchDitches[other].tile], PDFI_FIRE_STRENGTH);
                            this->pitchDitches[other].state = PDS_BURNING;
                        }
                    }
                }
            } else if (this->pitchDitches[id].state == PDS_BURNT_OUT) {
                this->pitchDitches[id].burnTimer += 1;
                if (this->pitchDitches[id].burnTimer == PDFI_BURNT_OUT_TICKS_BEFORE_REMOVAL) {
                    DAT_TileMapState.HeightLayer[tile] = DAT_TileMapState.DefaultHeightLayer[tile];
                    this->pitchDitches[id].state = PDS_REMOVE;
                }
            }
        }
    }

}
}
