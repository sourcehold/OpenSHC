#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"

#include "OpenSHC/Global.hpp"
#include "OpenSHC/Map/Entities.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::Map::Entities::EntityDefinedData DAT_EntityDefinedData = {
    { -50, -35, -17, -5, 5, 20, 35, 50, 90 }, // field_0x0
    { &OpenSHC::Global::DoNothing, &OpenSHC::Map::Entities::UpdateArrowEntity,
        &OpenSHC::Map::Entities::UpdateCatapultProjectileEntity,
        &OpenSHC::Map::Entities::UpdateCatapultProjectileEntity, &OpenSHC::Map::Entities::UpdatePebbleEntity,
        &OpenSHC::Map::Entities::UpdateFirethrowSecondaryEntity, &OpenSHC::Map::Entities::UpdateArrowsSecondaryEntity,
        &OpenSHC::Map::Entities::UpdateCrossbowArrowEntity, &OpenSHC::Map::Entities::UpdateBoilingOilEntity,
        &OpenSHC::Map::Entities::UpdateFireEntity, &OpenSHC::Map::Entities::UpdateFlag_1_2_4_Entity,
        &OpenSHC::Map::Entities::UpdateFlag_1_2_4_Entity, &OpenSHC::Map::Entities::UpdateFlag_1_2_4_Entity,
        &OpenSHC::Map::Entities::UpdateFlag3Entity, &OpenSHC::Map::Entities::UpdateBrazierEntity,
        &OpenSHC::Map::Entities::UpdateHeadsOnSpikesEntity, &OpenSHC::Map::Entities::UpdateEntityType16,
        &OpenSHC::Global::DoNothing,
        &OpenSHC::Global::DoNothing, &OpenSHC::Global::DoNothing, &OpenSHC::Map::Entities::UpdateBallistaBoltEntity,
        &OpenSHC::Map::Entities::UpdateDustCloudEntity, &OpenSHC::Map::Entities::UpdateEntity_PoisonCloud,
        &OpenSHC::Map::Entities::UpdateEntity_CowFlying, &OpenSHC::Map::Entities::UpdateArrowEntity,
        &OpenSHC::Map::Entities::UpdateCrossbowArrowEntity, &OpenSHC::Map::Entities::UpdateExplosionEntity,
        &OpenSHC::Map::Entities::UpdateImpactDebrisEntity, &OpenSHC::Map::Entities::UpdateCrowEntity,
        &OpenSHC::Map::Entities::UpdateSeagullEntity, &OpenSHC::Map::Entities::UpdateSmokePuffEntity,
        &OpenSHC::Map::Entities::UpdateSplashEntity, &OpenSHC::Map::Entities::UpdateFireEmberEntity,
        &OpenSHC::Map::Entities::UpdatePebbleEntity, &OpenSHC::Map::Entities::UpdateFirethrowEntity,
        &OpenSHC::Map::Entities::UpdatePebbleEntity, &OpenSHC::Map::Entities::UpdateFirethrowEntity,
        &OpenSHC::Map::Entities::UpdateBallistaBoltEntity, &OpenSHC::Global::DoNothing, &OpenSHC::Global::DoNothing,
        &OpenSHC::Map::Entities::UpdateGoldPopupEntity, &OpenSHC::Map::Entities::UpdatePopularityPopupEntity,
        &OpenSHC::Map::Entities::UpdateTradePopupEntity,
        &OpenSHC::Map::Entities::UpdateTradePopupEntity }, // EntityCallbacks
    { 34, 34, 34, 34, 34, 34, 34, 34, 116, 118, 76, 76, 76, 201, 138, 187, 76, 76, 76, 76, 122, 125, 134, 135, 34, 34,
        141, 158, 168, 167, 169, 170, 158, 158, 158, 158, 158, 122, 0, 0, 202, 202, 202, 202,
        202 }, // EntityPropertyArray_1
    "!\"#$%&'()*+,-./0", // FireAnimationFrames1
    { 1, 1, 169, 177, 161, 0, 1, 1, 1, 1, 1, 33, 65, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 25, 4, 1,
        4, 1, 1, 0, 0, 1, 1, 1, 1, 1 }, // EntityPropertyArray_2
    { 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64 }, // FireAnimationFrames2
    { 0, 0, 0, 0, 0, 0, 350, 350, 480, 480, 0, 0, 350 }, // field_0x270
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 500, 0, 0, 350, 250, 250, 0, 0, 0, 0, 0, 0, 0, 150, 80, 130, 80,
        350 }, // field_0x2ac
    { 17, 18, 19, 20, 21, 22, 23, 24 }, // FireAnimationFrames3
    { 0, 54, 75, 85, 70, 0, 0, 54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85, 0, 0, 75, 54, 54, 0, 0, 0, 0, 0, 0, 0, 22,
        11, 22, 11, 54 }, // EntityTypeArrayForProjectileRange
    { 0 }, // padding_0x3ec
    { 25, 26, 27, 28, 29, 30, 31, 32 }, // FireAnimationFrames4
    { 0, 0, 2, 1, 1, 0, 0, 0, 3, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0, 0, 4, 5, 1, 6, 6, 7, 8, 9, 9, 10, 7, 8, 0, 0, 6,
        6 }, // EntityArrayCurveTypeForProjectileType
    { 1, 2, 3, 4, 5, 6, 7, 8 }, // FireAnimationFrames5
    { 100, 125, 10, 30, 15, 100, 100, 125, 100, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 170, 0, 0, 30, 81, 81, 0, 0, 20, 10,
        0, 0, 0, 100, 80, 70, 60, 125 }, // EntityArrayProjectileVelocityForProjectileType
    "*+,-./01", // FireAnimationFrames6
    { 0.2f, 0.18f, 0.08f, 0.14f, 0.1f, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.18f, 0, 0, 0.14f,
        0.14f, 0.16f, 0, 0.18f, 0.2f, 0.2f, 0, 0, 0.18f, 0.2f, 0.2f, 0.14f, 0.14f,
        0.18f }, // ProjectileGravityPerEntityType
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 3, 3, 3, 3, 5, 1, 0, 0, 0, 0, 1, 1, 4, 4, 1, 1, 1, 1, 2, 4, 3, 4, 1, 1, 1, 1, 1, 1,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 3, 3 }, // EntityPropertyArray_3
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 3, 3 }, // field_0x75c
    { 0, 8, 4 }, // field_0x7ec
    4, // field_0x7f8
    { 4, 0, 0, 6, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 8, 6, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 4,
        4 }, // field_0x7fc
    { 0, 5, 3 }, // field_0x8a4
    3, // field_0x8b0
    { 3, 0, 0, 5, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 5, 5, 0, 0, 0, 0, 0, 0, 0, 4, 4, 0, 4,
        4 }, // field_0x8b4
    { 34, 125, 62, 62, 83, 34, 34, 34, 116, 118, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        158, 125, 0, 125, 125 }, // EntityGmIDs
    { 1, 11, 705, 705, 481, 1, 1, 153, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 3,
        0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, -90, -90, 0, 0, 0, -90, -90, -90, -90, -90, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -90,
        0, 0, 0, -90, -90, 0, 0, 0, 0, 0, 0, 0, -90, -90, -90, -90, -90 }, // EntityGraphicOffsets
    { { 14 }, { 0 }, { 16 }, { 1 }, { 18 }, { 2 }, { 20 }, { 3 }, { 22 }, { 4 }, { 24 }, { 5 }, { 26 }, { 6 }, { 28 },
        { 7 }, { 12 }, { 1 }, { 14 }, { 2 }, { 16 }, { 3 }, { 18 }, { 4 }, { 20 }, { 5 }, { 22 }, { 6 }, { 24 }, { 7 },
        { 26 }, { 8 }, { 10 }, { 2 }, { 12 }, { 3 }, { 14 }, { 4 }, { 16 }, { 5 }, { 18 }, { 6 }, { 20 }, { 7 }, { 22 },
        { 8 }, { 24 }, { 9 }, { 8 }, { 3 }, { 10 }, { 4 }, { 12 }, { 5 }, { 14 }, { 6 }, { 16 }, { 7 }, { 18 }, { 8 },
        { 20 }, { 9 }, { 22 }, { 10 }, { 6 }, { 4 }, { 8 }, { 5 }, { 10 }, { 6 }, { 12 }, { 7 }, { 14 }, { 8 }, { 16 },
        { 9 }, { 18 }, { 10 }, { 20 }, { 11 }, { 4 }, { 5 }, { 6 }, { 6 }, { 8 }, { 7 }, { 10 }, { 8 }, { 12 }, { 9 },
        { 14 }, { 10 }, { 16 }, { 11 }, { 18 }, { 12 }, { 2 }, { 6 }, { 4 }, { 7 }, { 6 }, { 8 }, { 8 }, { 9 }, { 10 },
        { 10 }, { 12 }, { 11 }, { 14 }, { 12 }, { 16 }, { 13 }, { 0 }, { 7 }, { 2 }, { 8 }, { 4 }, { 9 }, { 6 }, { 10 },
        { 8 }, { 11 }, { 10 }, { 12 }, { 12 }, { 13 }, { 14 }, { 14 } }, // EntitySubTileDrawOffsets
    { { -2, -2 }, { -1, -2 }, { 0, -2 }, { 1, -2 }, { 2, -2 }, { -2, -1 }, { 2, -1 }, { -2 }, { 2 }, { -2, 1 },
        { 2, 1 }, { -2, 2 }, { -1, 2 }, { 0, 2 }, { 1, 2 }, { 2, 2 } }, // EntityBlastTileOffsets
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 25, 26, 27, 28, 29, 20, 21, 22, 23,
        24 }, // FireAnimationFrames7
    { 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37,
        38, 39, 40, 41 }, // FireAnimationFrames8
    { { 0 }, { 1 }, { 2 }, { 3 }, { 4 }, { 5 }, { 6 }, { 7 }, { -1 }, { -2 }, { -3 }, { -4 }, { -5 }, { -6 }, { -7 },
        { -8 }, { 0 }, { 0, 1 }, { 0, 2 }, { 0, 3 }, { 0, 4 }, { 0, 5 }, { 0, 6 }, { 0, 7 }, { 0, -1 }, { 0, -2 },
        { 0, -3 }, { 0, -4 }, { 0, -5 }, { 0, -6 }, { 0, -7 }, { 0, -8 }, { 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 },
        { 5, 5 }, { 6, 6 }, { 7, 7 }, { -1, -1 }, { -2, -2 }, { -3, -3 }, { -4, -4 }, { -5, -5 }, { -6, -6 },
        { -7, -7 }, { -8, -8 }, { 0 }, { -1, 1 }, { -2, 2 }, { -3, 3 }, { -4, 4 }, { -5, 5 }, { -6, 6 }, { -7, 7 },
        { 1, -1 }, { 2, -2 }, { 3, -3 }, { 4, -4 }, { 5, -5 }, { 6, -6 }, { 7, -7 },
        { 8, -8 } }, // XYOffsetsInAllDirections
    { 16, 17, 18, 17 }, // field_0x106c
    { 24, 18, 12, 6, 1, 1, 1, 1, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 18, 20, 22, 24, 26, 28, 30,
        32 }, // SharedEntityAnimationFrames
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1 }, // FlagAnimationFrames1
    { 1, 1, 1, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28,
        29, 30, 31, 32 }, // FlagAnimationFrames2
    { 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
        22, 23, 24, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 }, // FlagAnimationFrames3
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 }, // Flag3AnimationFrames1
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 }, // Flag3AnimationFrames2
};

} // namespace OpenSHC
