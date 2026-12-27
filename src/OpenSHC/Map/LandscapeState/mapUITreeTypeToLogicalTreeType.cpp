#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::MappersEnum;
    using OpenSHC::Map::Trees::TreeType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F1DF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F1A60
    TreeType LandscapeState::mapUITreeTypeToLogicalTreeType(MappersEnum mapperType)
    {
        switch (mapperType) {
        case Map::M_MAPPER_TREE_OLIVE:
            return Trees::TT_TREE_OLIVE;
        case Map::M_MAPPER_TREE_DATE:
            return Trees::TT_TREE_DATE;
        case Map::M_MAPPER_TREE_COCONUT:
            return Trees::TT_TREE_COCONUT;
        case Map::M_MAPPER_TREE_CHERRY:
            return Trees::TT_TREE_CHERRY;
        case Map::M_MAPPER_SHRUB_NEEDLE_PALM_A:
            return Trees::TT_SHRUB_NEEDLE_PALM_A;
        case Map::M_MAPPER_SHRUB_NEEDLE_PALM_B:
            return Trees::TT_SHRUB_NEEDLE_PALM_B;
        case Map::M_MAPPER_SHRUB_NEEDLE_PALM_C:
            return Trees::TT_SHRUB_NEEDLE_PALM_C;
        case Map::M_MAPPER_SHRUB_NEEDLE_PALM_D:
            return Trees::TT_SHRUB_NEEDLE_PALM_D;
        case Map::M_MAPPER_SHRUB_NEEDLE_PALM_E:
            return Trees::TT_SHRUB_NEEDLE_PALM_E;
        case Map::M_MAPPER_SHRUB_PYGMY_A:
            return Trees::TT_SHRUB_PYGMY_A;
        case Map::M_MAPPER_SHRUB_PYGMY_B:
            return Trees::TT_SHRUB_PYGMY_B;
        case Map::M_MAPPER_SHRUB_PYGMY_C:
            return Trees::TT_SHRUB_PYGMY_C;
        case Map::M_MAPPER_SHRUB_PYGMY_D:
            return Trees::TT_SHRUB_PYGMY_D;
        case Map::M_MAPPER_SHRUB_PYGMY_E:
            return Trees::TT_SHRUB_PYGMY_E;
        case Map::M_MAPPER_SHRUB_PIPE_CACTUS:
            return Trees::TT_SHRUB_PIPE_CACTUS;
        case Map::M_MAPPER_SHRUB_SUCCULENT:
            return Trees::TT_SHRUB_SUCCULENT;
        case Map::M_MAPPER_SHRUB_CYCAD:
            return Trees::TT_SHRUB_CYCAD;
        case Map::M_MAPPER_SHRUB_PRICKLYPEAR:
            return Trees::TT_SHRUB_PRICKLYPEAR;
        default:
            return Trees::TT_DEFAULT;
        }
    }

}
}
