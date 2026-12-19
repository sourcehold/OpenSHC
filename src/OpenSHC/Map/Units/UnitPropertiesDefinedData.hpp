/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/UnitPropertiesDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/Map/AnimationFrameData.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/Util/FunctionTypes/NoArgCallback.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::AnimationFrameData;
        using OpenSHC::Map::Navigation::Algorithms::XYPair;
        using OpenSHC::Util::FunctionTypes::NoArgCallback;

#pragma pack(push, 1)
        // SIZE: 0x0001226C
        typedef struct UnitPropertiesDefinedData {

            char unitClimbingDown[20]; // 0x00000000 length: 20
            NoArgCallback* UpdateUnitFunctions[80]; // 0x00000014 length: 320
            int SPRITE_ID[80]; // 0x00000154 length: 320
            int GRAPHIC_SIZE[80]; // 0x00000294 length: 320
            int COMPUTER_CONTROLLED[80]; // 0x000003D4 length: 320
            int COMPUTER_MANAGED[80]; // 0x00000514 length: 320
            int UNIT_MOVEMENT_SPEED_ARRAY[80]; // 0x00000654 length: 320
            int ABLE_TO_CLIMB_TOWERS[80]; // 0x00000794 length: 320
            int UNIT_MOVABLE[80]; // 0x000008D4 length: 320
            int BASE_HP[80]; // 0x00000A14 length: 320
            int ARROW_DAMAGE[80]; // 0x00000B54 length: 320
            int STONE_DAMAGE[80]; // 0x00000C94 length: 320
            int BOLT_DAMAGE[80]; // 0x00000DD4 length: 320
            int MELEE_DAMAGE[80][80]; // 0x00000F14 length: 25600
            int EuroUnitResourceCosts[7][4]; // 0x00007314 length: 112
            undefined1 padding_0x7384[48]; // 0x00007384 length: 48
            int UNIT_CLIMB[80]; // 0x000073B4 length: 320
            int SomeUnitStatMatrix4[80]; // 0x000074F4 length: 320
            int field_0x7634[80]; // 0x00007634 length: 320
            int field_0x7774[80]; // 0x00007774 length: 320
            int SomeUnitStatMatrix5[80]; // 0x000078B4 length: 320
            int NotBlessableUnits[80]; // 0x000079F4 length: 320
            int UNIT_CAN_MELEE[80]; // 0x00007B34 length: 320
            int UNIT_ENEMY_NOTICE_RANGE[80]; // 0x00007C74 length: 320
            int UnitClimbStateFlags[7][80]; // 0x00007DB4 length: 2240
            int UNIT_SPRITE_DIMENSIONS[80][2]; // 0x00008674 length: 640
            int FadeAlpha_Values_1_2[46]; // 0x000088F4 length: 184
            int FadeAlpha_Values_3[54]; // 0x000089AC length: 216
            int FadeAlpha_Values_4[61]; // 0x00008A84 length: 244
            AnimationFrameData animationFrames; // 0x00008B78 length: 33748
            int microPositionOffsets[328][2]; // 0x00010F4C length: 2624
            int UnitOrientationRelatedOffset[8][2]; // 0x0001198C length: 64
            int field_0x119cc[22]; // 0x000119CC length: 88
            int field_0x11a24[18]; // 0x00011A24 length: 72
            int field_0x11a6c[110]; // 0x00011A6C length: 440
            int lordLootResourceTypes[20]; // 0x00011C24 length: 80
            XYPair childPlayTileOffsets[8]; // 0x00011C74 length: 64
            int field_0x11cb4[8]; // 0x00011CB4 length: 32
            undefined1 padding_0x11cd4[32]; // 0x00011CD4 length: 32
            int meleeSearchSlotsByFacing[9][24]; // 0x00011CF4 length: 864
            XYPair meleeSlotHeightNeighbours[24]; // 0x00012054 length: 192
            int UnitVisionBonus[10]; // 0x00012114 length: 40
            XYPair northTileCheckOffsets[9]; // 0x0001213C length: 72
            XYPair eastTileCheckOffsets[9]; // 0x00012184 length: 72
            XYPair southTileCheckOffsets[9]; // 0x000121CC length: 72
            XYPair westTileCheckOffsets[9]; // 0x00012214 length: 72
            int lastWorstPopularityReason; // 0x0001225C length: 4
            int rationsSpeechWeightBonus; // 0x00012260 length: 4
            int taxesSpeechWeightBonus; // 0x00012264 length: 4
            int productivitySpeechWeightBonus; // 0x00012268 length: 4

        } UnitPropertiesDefinedData;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(UnitPropertiesDefinedData) == 74348, UnitPropertiesDefinedData);
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
