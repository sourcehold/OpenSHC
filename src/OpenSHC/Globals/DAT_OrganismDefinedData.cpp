#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

#include "OpenSHC/Global.hpp"
#include "OpenSHC/Map/Rocks.hpp"
#include "OpenSHC/Map/Trees.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::Map::OrganismDefinedData DAT_OrganismDefinedData = {
    { 0 }, // padding_0x0
    { &OpenSHC::Global::DoNothing, &OpenSHC::Map::Trees::UpdateFruitTree, &OpenSHC::Map::Trees::UpdateFruitTree,
        &OpenSHC::Map::Trees::UpdateFruitTree, &OpenSHC::Map::Trees::UpdateFruitTree,
        &OpenSHC::Map::Trees::UpdatePalmShrub, &OpenSHC::Map::Trees::UpdatePalmShrub,
        &OpenSHC::Map::Trees::UpdatePalmShrub, &OpenSHC::Map::Trees::UpdatePalmShrub,
        &OpenSHC::Map::Trees::UpdatePalmShrub, &OpenSHC::Map::Trees::UpdatePalmShrub, &OpenSHC::Global::DoNothing,
        &OpenSHC::Global::DoNothing, &OpenSHC::Global::DoNothing, &OpenSHC::Global::DoNothing,
        &OpenSHC::Map::Trees::UpdateAppleTree, &OpenSHC::Map::Trees::UpdatePipeCactus,
        &OpenSHC::Map::Trees::UpdateSucculent, &OpenSHC::Map::Trees::UpdateCycad,
        &OpenSHC::Map::Trees::UpdatePricklyPear }, // UpdateTree
    { &OpenSHC::Global::DoNothing, &OpenSHC::Map::Rocks::UpdateRock1x1A, &OpenSHC::Map::Rocks::UpdateRock1x1B,
        &OpenSHC::Map::Rocks::UpdateRock1x1C, &OpenSHC::Map::Rocks::UpdateRock1x1D,
        &OpenSHC::Map::Rocks::UpdateRock2x2A, &OpenSHC::Map::Rocks::UpdateRock2x2B,
        &OpenSHC::Map::Rocks::UpdateRock2x2C, &OpenSHC::Map::Rocks::UpdateRock2x2D,
        &OpenSHC::Map::Rocks::UpdateRock3x3A, &OpenSHC::Map::Rocks::UpdateRock3x3B,
        &OpenSHC::Map::Rocks::UpdateRock3x3C, &OpenSHC::Map::Rocks::UpdateRock3x3D,
        &OpenSHC::Map::Rocks::UpdateRock4x4A, &OpenSHC::Map::Rocks::UpdateRock4x4B,
        &OpenSHC::Map::Rocks::UpdateRock4x4C, &OpenSHC::Map::Rocks::UpdateRock4x4D, &OpenSHC::Global::DoNothing,
        &OpenSHC::Global::DoNothing, &OpenSHC::Global::DoNothing }, // RockTypeFunctions
    { { 0 }, { 1, 2, 4, 9, 9 }, { 1, 2, 4, 9, 9 }, { 1, 2, 4, 9, 9 }, { 1, 2, 4, 9, 9 } }, // TreeRelated1
    { { 0 }, { 2, 3, 4, 5, 5 }, { 2, 3, 4, 5, 5 }, { 2, 3, 4, 5, 5 }, { 2, 3, 4, 5, 5 } }, // TreeRelated2
    { { 0 }, { 0, 24, 48, 72, 96, 120, 130 }, { 0, 24, 48, 72, 96, 120, 130 }, { 0, 20, 40, 60, 80, 100, 110 },
        { 0, 16, 32, 48, 64, 80, 90 }, { 0, 24, 48, 72, 96, 120, 130 }, { 0, 24, 48, 72, 96, 120, 130 },
        { 0, 24, 48, 72, 96, 120, 130 }, { 0, 24, 48, 72, 96, 120, 130 }, { 0, 24, 48, 72, 96, 120, 130 }, { 0 }, { 0 },
        { 0 }, { 0 }, { 0 }, { 0, 500, 300, 200, 1000, 40, 40 } }, // TreeStageLevels
    { 31, 31, 70, 30, 29, 71, 71, 71, 71, 71, 72, 72, 72, 72, 72, 97, 200, 200, 200, 200 }, // TreeTypeBasedValueMapping
    { 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56, 56 }, // Rock_field0xe
    { 529, 533, 537, 541, 465, 481, 497, 513, 321, 357, 393, 429, 65, 129, 193, 257 }, // RandomRockImageGMImageOffsets
    1, // field_0x814
    1, // field_0x818
    1, // field_0x81c
    1, // field_0x820
    2, // field_0x824
    2, // field_0x828
    2, // field_0x82c
    2, // field_0x830
    3, // field_0x834
    3, // field_0x838
    3, // field_0x83c
    3, // field_0x840
    4, // field_0x844
    4, // field_0x848
    4, // field_0x84c
    4, // field_0x850
    { 100, 50, 50, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100 }, // field_0x854
    { 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8 }, // Tree_2_B
    { 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6 }, // Tree_2_A
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 22, 23, 23, 24, 24, 24, 25, 25, 25,
        25, 23, 23, 22, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 3, 2, 2,
        1 }, // Tree_1_A
    { 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 23, 21, 19, 17, 15, 13, 11, 9, 7, 5, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
        15, 16, 17, 18, 19, 20, 21, 22, 22, 23, 23, 24, 24, 24, 25, 25, 25, 25, 23, 23, 22, 22, 21, 20, 19, 18, 17, 16,
        15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 3, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 23, 21, 19,
        17, 15, 13, 11, 9, 7, 5, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 22, 23, 23, 24, 24, 24, 25,
        25, 25, 25, 23, 23, 22, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 3, 2, 2, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 5,
        7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 23, 21, 19, 17, 15, 13, 11, 9, 7, 5, 3, 1 }, // Tree_1_B
    { { -4 }, { 4 }, { 0, -4 }, { 0, 4 }, { -6, -6 }, { -6, 6 }, { 6, -6 }, { 6, 6 } }, // TreeSpreadOffsets
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 1, 1,
        1 }, // WindRelatedArray
};

} // namespace OpenSHC
