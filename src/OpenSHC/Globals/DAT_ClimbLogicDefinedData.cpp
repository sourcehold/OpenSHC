#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"

#include "OpenSHC/Global.hpp"
#include "OpenSHC/Map/Navigation.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany)
__declspec(align(4)) OpenSHC::Map::Units::Climbing::ClimbLogicDefinedData DAT_ClimbLogicDefinedData = {
    { &OpenSHC::Global::DoNothing, &OpenSHC::Map::Navigation::UpdateClimbDataLadder, &OpenSHC::Global::DoNothing,
        &OpenSHC::Map::Navigation::UpdateClimbDataGatehouseLarge,
        &OpenSHC::Map::Navigation::UpdateClimbDataGatehouseSmall, &OpenSHC::Map::Navigation::UpdateClimbDataState05,
        &OpenSHC::Global::DoNothing, &OpenSHC::Map::Navigation::UpdateClimbDataState07, &OpenSHC::Global::DoNothing,
        &OpenSHC::Global::DoNothing }, // updateFunctions
    { 0 }, // padding_0x28
    { (OpenSHC::Map::Enums::CardinalDirection)0, (OpenSHC::Map::Enums::CardinalDirection)1,
        (OpenSHC::Map::Enums::CardinalDirection)7, (OpenSHC::Map::Enums::CardinalDirection)2,
        (OpenSHC::Map::Enums::CardinalDirection)6, (OpenSHC::Map::Enums::CardinalDirection)3,
        (OpenSHC::Map::Enums::CardinalDirection)5, (OpenSHC::Map::Enums::CardinalDirection)4 }, // neighbourSearchOrder
    { 1, 2, 0, 3, 7, 4, 6, 5, 2, 3, 1, 4, 0, 5, 7, 6, 3, 4, 2, 5, 1, 6, 0, 7, 4, 5, 3, 6, 2, 7, 1, 0, 5, 6, 4, 7, 3, 0,
        2, 1, 6, 7, 5, 0, 4, 1, 3, 2, 7, 0, 6, 1, 5, 2, 4 }, // field_0x4c
    3, // field_0x128
    0, // field_0x129
    0, // field_0x12a
    0, // field_0x12b
    { 1, 2, 4, 8, 16, 32, 64, 128 }, // BitFlagHelperForPathLinkage
    { 0, 4, 2, 6, 1, 3, 5, 7 }, // DirectionArray
    { { 0, 1, 7 }, { 1, 0, 2 }, { 2, 1, 3 }, { 3, 2, 4 }, { 4, 3, 5 }, { 5, 4, 6 }, { 6, 7, 5 },
        { 7, 0, 6 } }, // field_0x13c
    { { 1 }, { -1 }, { 0, 1 }, { 0, -1 } }, // CardinalHorizontalFirstSearchOrder
    { { { 0, -1 }, { -1 }, { 1 }, { 0, 1 } }, { { 0, -1 }, { 1 }, { -1 }, { 0, 1 } },
        { { 1 }, { 0, -1 }, { 0, 1 }, { -1 } }, { { 1 }, { 0, 1 }, { 0, -1 }, { -1 } },
        { { 0, 1 }, { 1 }, { -1 }, { 0, -1 } }, { { 0, 1 }, { -1 }, { 1 }, { 0, -1 } },
        { { -1 }, { 0, 1 }, { 0, -1 }, { 1 } },
        { { -1 }, { 0, -1 }, { 0, 1 }, { 1 } } }, // OrderedOrientationBasedCardinalDirectionList
};

} // namespace OpenSHC
