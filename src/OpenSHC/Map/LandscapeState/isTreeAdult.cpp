#include "../LandscapeState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3370
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2FE0
    BOOLEnum LandscapeState::isTreeAdult(int treeID, int treeUID)
    {
        if (this->trees[treeID].uid != treeUID) {
            return FALSE;
        }
        return (short)this->trees[treeID].woodChunksLeft > 0;
    }

}
}
