#include "../GameStateStructures.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004569D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004567A0
    void GameStateStructures::clearSignpostData()
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(
            sizeof(this->mapAndTime.signpostIDs), '\0', this->mapAndTime.signpostIDs);
        DAT_LowLevelMemory.fillMemory_ByteValue(
            sizeof(this->mapAndTime.signpostEntryData), '\0', this->mapAndTime.signpostEntryData);
        DAT_LowLevelMemory.fillMemory_ByteValue(
            sizeof(this->mapAndTime.signpostsMapEdge), '\0', this->mapAndTime.signpostsMapEdge);
        DAT_LowLevelMemory.fillMemory_ByteValue(
            sizeof(this->mapAndTime.unitMoveDestinationXYPairs), '\0', this->mapAndTime.unitMoveDestinationXYPairs);
    }

}
}
