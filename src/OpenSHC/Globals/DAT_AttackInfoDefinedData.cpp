#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::AI::AttackInfo::AttackInfoDefinedData DAT_AttackInfoDefinedData = {
    { 0, 0, 100, 4, 0, 0, 5, 5, 5, 5 }, // AICasDisThreshold
    { 0, 0, 800, 300, 0, 0, 200, 200, 200, 200 }, // AIAttackWaveAdvanceDelay
    { 0, 0, 0, 100, 400, 0, 0, 200, 200, 200 }, // AttackWaveDurationPerAttacker
    { 0, 0, 300, 400, 0, 0, 400, 400, 400, 400 }, // AIAttackWaveTargetDelay
    { 0, 0, 0, 2, 0, 0, 400, 400, 400, 400 }, // AIReservedTroopBudget
    { (OpenSHC::Map::MappersEnum)190, (OpenSHC::Map::MappersEnum)191, (OpenSHC::Map::MappersEnum)193,
        (OpenSHC::Map::MappersEnum)192, (OpenSHC::Map::MappersEnum)194, (OpenSHC::Map::MappersEnum)0,
        (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)358 }, // field_0xc8
    { { 0, -2 }, { 2, -1 }, { -2, 2 }, { 2, 1 }, { -2, -1 }, { 2 }, { -2, 1 }, { 2, 2 }, { -2, -2 }, { 1, -2 },
        { 0, 2 }, { -1, -2 }, { 2, -2 }, { -1, 2 }, { 1, 2 }, { -2 } }, // SiegeCrewPositionOffsets
    { 8, 6, 9, 5, 12, 30, 28, 26 }, // field_0x12c
    { 10, 9, 5, 3, 7, 12, 6, 4, 11, 8, 25, 26, 27, 28, 29, 30, 31 }, // field_0x17c
    { 10, 9, 5, 3, 7, 12, 6, 4, 11, 8, 2, 25, 26, 27, 28, 29, 30, 31 }, // field_0x1cc
    { 5, 9, 8, 6, 30, 3, 7, 25, 26, 27 }, // field_0x21c
    { 19, 8, 30, 6, 9, 5 }, // field_0x26c
    { 19 }, // field_0x2bc
    { 20 }, // field_0x30c
    { 4 }, // field_0x35c
    { 11 }, // field_0x3ac
    { 2 }, // field_0x3fc
    { 5, 9 }, // field_0x44c
    { 5, 9, 11, 3, 6, 26 }, // field_0x49c
    { 9, 5, 3 }, // field_0x4ec
    { 26, 12, 10, 9, 5, 6, 8, 30, 28 }, // field_0x53c
    { 12, 10, 9, 5, 6, 8, 30, 28, 26 }, // field_0x58c
    { 31, 10, 12, 9, 8, 6, 5, 3, 7, 27 }, // field_0x5dc
    { 8, 9, 5, 6, 12, 28, 30 }, // field_0x62c
    { 3, 7, 25, 29, 27, 31 }, // field_0x67c
    { 9, 5, 8, 6, 30, 28, 26 }, // field_0x6cc
    { 28 }, // field_0x71c
    { 3, 7, 25, 31 }, // field_0x76c
    { 3, 7, 25, 29, 27, 31 }, // field_0x7bc
    { 31 }, // field_0x80c
    { 29 }, // field_0x85c
    { 3, 7, 25, 29, 27 }, // field_0x8ac
    { 3, 7, 25, 29, 27 }, // field_0x8fc
    { 21 }, // field_0x94c
    { 10 }, // field_0x99c
};

} // namespace OpenSHC
