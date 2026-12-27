#include "../Trees.func.hpp"

#include "OpenSHC/Map/Trees/TreeType.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3C30
    // FUNCTION: STRONGHOLDCRUSADER 0x004F38A0
    void Trees::VersionUpgradeOfCertainTypes()
    {
        for (int treeID = 1; treeID < 2000; ++treeID) {
            if (DAT_LandscapeState.trees[treeID].state == 2
                && (DAT_LandscapeState.trees[treeID].treeType == Trees::TT_SHRUB_PIPE_CACTUS
                    || DAT_LandscapeState.trees[treeID].treeType == Trees::TT_SHRUB_SUCCULENT
                    || DAT_LandscapeState.trees[treeID].treeType == Trees::TT_SHRUB_CYCAD
                    || DAT_LandscapeState.trees[treeID].treeType == Trees::TT_SHRUB_PRICKLYPEAR)) {
                DAT_LandscapeState.trees[treeID].state = 4;
                DAT_CurrentTreeID = treeID;
                DAT_OrganismDefinedData.UpdateTree[DAT_LandscapeState.trees[treeID].treeType]();
            }
        }
    }

}
}
