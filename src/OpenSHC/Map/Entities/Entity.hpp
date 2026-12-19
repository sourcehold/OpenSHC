/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/Entity.hpp'
*/

#pragma once

#include "OpenSHC/Map/Entities/EntityTypeShort.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalStateShort.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using OpenSHC::Map::Entities::EntityTypeShort;
        using OpenSHC::Map::Entities::Enums::EntityLogicalStateShort;

#pragma pack(push, 1)
        // SIZE: 0x000000E8
        typedef struct Entity {

            int graphicType2; // 0x00000000 length: 4
            short graphicType2Base; // 0x00000004 length: 2
            short gmID; // 0x00000006 length: 2
            int renderColorPlayerID; // 0x00000008 length: 4
            short x1; // 0x0000000C length: 2
            short y1; // 0x0000000E length: 2
            short ticksPerAnimationFrame; // 0x00000010 length: 2
            short animationTickCounter; // 0x00000012 length: 2
            short animationFrame; // 0x00000014 length: 2
            short animationFrameCount; // 0x00000016 length: 2
            short originX; // 0x00000018 length: 2
            short originY; // 0x0000001A length: 2
            short screenDirection; // 0x0000001C length: 2
            short nextEntityOnThisTileByID; // 0x0000001E length: 2
            short imageID; // 0x00000020 length: 2
            byte unused_0x22[6]; // 0x00000022 length: 6
            EntityLogicalStateShort logicalState; // 0x00000028 length: 2
            EntityTypeShort entityType; // 0x0000002A length: 2
            short owner; // 0x0000002C length: 2
            byte unused_0x2e[2]; // 0x0000002E length: 2
            int uid; // 0x00000030 length: 4
            int spawnTick; // 0x00000034 length: 4
            short microX; // 0x00000038 length: 2
            short microY; // 0x0000003A length: 2
            short height; // 0x0000003C length: 2
            short targetX; // 0x0000003E length: 2
            short targetY; // 0x00000040 length: 2
            short targetZ; // 0x00000042 length: 2
            short xPosition; // 0x00000044 length: 2
            short yPosition; // 0x00000046 length: 2
            byte unused_0x48[4]; // 0x00000048 length: 4
            int tile; // 0x0000004C length: 4
            short x_2; // 0x00000050 length: 2
            short y_2; // 0x00000052 length: 2
            short startingHeight_2; // 0x00000054 length: 2
            short height_2; // 0x00000056 length: 2
            short startingHeight; // 0x00000058 length: 2
            short field_0x5a; // 0x0000005A length: 2
            short pathTargetX; // 0x0000005C length: 2
            short pathDeltaX; // 0x0000005E length: 2
            short microStepX; // 0x00000060 length: 2
            short pathTargetY; // 0x00000062 length: 2
            short pathDeltaY; // 0x00000064 length: 2
            short microStepY; // 0x00000066 length: 2
            short pathDeltaZ; // 0x00000068 length: 2
            short rotationFrameIndex; // 0x0000006A length: 2
            short impactCountdown_OR_burnCounter; // 0x0000006C length: 2
            short pathErrorStepStraight; // 0x0000006E length: 2
            short pathErrorStepDiagonal; // 0x00000070 length: 2
            short pathError; // 0x00000072 length: 2
            short pathAxisCase; // 0x00000074 length: 2
            byte unused_0x76[2]; // 0x00000076 length: 2
            float flightTime; // 0x00000078 length: 4
            float vCos; // 0x0000007C length: 4
            float vSin; // 0x00000080 length: 4
            short travelledDistance; // 0x00000084 length: 2
            byte field_0x86[2]; // 0x00000086 length: 2
            int orientation; // 0x00000088 length: 4
            short totalFlightDistance; // 0x0000008C length: 2
            undefined1 padding_0x8e[2]; // 0x0000008E length: 2
            int heightDifference; // 0x00000090 length: 4
            short field_0x94; // 0x00000094 length: 2
            short launchVelocity; // 0x00000096 length: 2
            float flightTimeStep; // 0x00000098 length: 4
            short startingAngle; // 0x0000009C length: 2
            short currentAngle; // 0x0000009E length: 2
            short unitID; // 0x000000A0 length: 2
            short shooterUnitID_OR_seagullID; // 0x000000A2 length: 2
            undefined1 padding_0xa4[2]; // 0x000000A4 length: 2
            short gmLookupValue; // 0x000000A6 length: 2
            short field_0xa8; // 0x000000A8 length: 2
            EntityTypeShort entityType2; // 0x000000AA length: 2
            int rng_1; // 0x000000AC length: 4
            short blendStrength; // 0x000000B0 length: 2
            short hasDoneEffectUnk; // 0x000000B2 length: 2
            short firePhase_OR_flagState; // 0x000000B4 length: 2
            short fireStrength; // 0x000000B6 length: 2
            short spreadNeighbourIndex; // 0x000000B8 length: 2
            short clearanceStepsRemaining; // 0x000000BA length: 2
            short rng_2; // 0x000000BC length: 2
            ushort overlayGmID; // 0x000000BE length: 2
            ushort overlayGmPictureIndex; // 0x000000C0 length: 2
            byte unused_0xc2[2]; // 0x000000C2 length: 2
            int displayValue; // 0x000000C4 length: 4
            ushort overlayOffsetX; // 0x000000C8 length: 2
            ushort overlayOffsetY; // 0x000000CA length: 2
            ushort displayValueOffsetX; // 0x000000CC length: 2
            ushort displayValueOffsetY; // 0x000000CE length: 2
            short isFireBallistaBolt; // 0x000000D0 length: 2
            short unitID_healer; // 0x000000D2 length: 2
            int unitUID; // 0x000000D4 length: 4
            short fireIntensity; // 0x000000D8 length: 2
            short nearbyClaimedCloudID; // 0x000000DA length: 2
            int uidRef; // 0x000000DC length: 4
            byte unused_0xe0[8]; // 0x000000E0 length: 8

        } Entity;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(Entity) == 232, Entity);
    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
