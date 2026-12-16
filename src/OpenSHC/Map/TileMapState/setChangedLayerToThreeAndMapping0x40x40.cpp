#include "../TileMapState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F6AE0
    void TileMapState::setChangedLayerToThreeAndMapping0x40x40()
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->ChangedLayer), 3, this->ChangedLayer);
        OpenSHC::OS::_memset(this->mapping40x40, 3, sizeof(this->mapping40x40));
        DAT_PathFindingState.setChangedLayerZeroBasedOn40x40Layer(1);
    }

}
}
