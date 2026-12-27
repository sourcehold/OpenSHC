#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_EDGE;
    using OpenSHC::Map::LogicHelpers::MD_RUBBLE_INNER;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500C10
    // FUNCTION: STRONGHOLDCRUSADER 0x00500890
    void TileMapState::destroyPitchDitch(int pitchDitchID)
    {
        this->LogicLayer[this->pitchDitches[pitchDitchID].tile] &= ~L_PLAIN2_AND_PITCH;
        this->MiscDisplayLayer[this->pitchDitches[pitchDitchID].tile] &= ~MD_RUBBLE_EDGE;
        this->MiscDisplayLayer[this->pitchDitches[pitchDitchID].tile] &= ~MD_RUBBLE_INNER;
        if ((this->LogicLayer[this->pitchDitches[pitchDitchID].tile] & L_WALL_OR_GATEHOUSE) == 0
            && this->BuildingLayer[this->pitchDitches[pitchDitchID].tile] == 0) {
            this->HeightLayer[this->pitchDitches[pitchDitchID].tile]
                = this->DefaultHeightLayer[this->pitchDitches[pitchDitchID].tile];
        }
        DAT_PathFindingState.updateWalkAndPathLayer(
            4, this->pitchDitches[pitchDitchID].x, this->pitchDitches[pitchDitchID].y);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(PitchDitch), 0, &this->pitchDitches[pitchDitchID]);
    }

}
}
