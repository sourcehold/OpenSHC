/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/RenderingDefinedData2.hpp'
*/

#pragma once

#include "OpenSHC/Map/Units/UnitTypeInt.hpp"

namespace OpenSHC {
namespace Game {

    using OpenSHC::Map::Units::UnitTypeInt;

#pragma pack(push, 1)
    // SIZE: 0x000018B8
    typedef struct RenderingDefinedData2 {

        undefined1 padding_0x0[8]; // 0x00000000 length: 8
        int field_0x8[24]; // 0x00000008 length: 96
        int StartGoldPerFairnessLevel[3][5][2]; // 0x00000068 length: 120
        int SkirmishIntensityRelatedArray[4][5][20]; // 0x000000E0 length: 1600
        undefined1 padding_0x720[440]; // 0x00000720 length: 440
        int SkirmishIntensityRelatedArray2[18][10]; // 0x000008D8 length: 720
        int BuyPricePerResource[26]; // 0x00000BA8 length: 104
        int SalesPricePerResource[25]; // 0x00000C10 length: 100
        int NoRushTicks[5]; // 0x00000C74 length: 20
        int TroopTypeValuesPart; // 0x00000C88 length: 4
        undefined1 padding_0xc8c[84]; // 0x00000C8C length: 84
        int ARCHER; // 0x00000CE0 length: 4
        int CROSSBOW; // 0x00000CE4 length: 4
        int SPEARMAN; // 0x00000CE8 length: 4
        int PIKEMAN; // 0x00000CEC length: 4
        int MACEMAN; // 0x00000CF0 length: 4
        int SWORDSMAN; // 0x00000CF4 length: 4
        int KNIGHT; // 0x00000CF8 length: 4
        int LADDERMAN; // 0x00000CFC length: 4
        int ENGINEER; // 0x00000D00 length: 4
        int MONK; // 0x00000D04 length: 4
        int TUNNELER; // 0x00000D08 length: 4
        int A_ARCHER; // 0x00000D0C length: 4
        int SLAVE; // 0x00000D10 length: 4
        int SLINGER; // 0x00000D14 length: 4
        int ASSASSIN; // 0x00000D18 length: 4
        int HARCHER; // 0x00000D1C length: 4
        int A_SWORDSMAN; // 0x00000D20 length: 4
        int FIRETHROWER; // 0x00000D24 length: 4
        int S_FBALLISTA; // 0x00000D28 length: 4
        int CATAPULT; // 0x00000D2C length: 4
        int siegeSlotBudgetPercentages; // 0x00000D30 length: 4
        int field_0xd34; // 0x00000D34 length: 4
        int field_0xd38; // 0x00000D38 length: 4
        int field_0xd3c; // 0x00000D3C length: 4
        int field_0xd40; // 0x00000D40 length: 4
        int field_0xd44; // 0x00000D44 length: 4
        int field_0xd48; // 0x00000D48 length: 4
        int field_0xd4c; // 0x00000D4C length: 4
        int field_0xd50; // 0x00000D50 length: 4
        int field_0xd54; // 0x00000D54 length: 4
        int field_0xd58; // 0x00000D58 length: 4
        int field_0xd5c; // 0x00000D5C length: 4
        int field_0xd60; // 0x00000D60 length: 4
        int field_0xd64; // 0x00000D64 length: 4
        int field_0xd68; // 0x00000D68 length: 4
        int field_0xd6c; // 0x00000D6C length: 4
        int field_0xd70; // 0x00000D70 length: 4
        int field_0xd74; // 0x00000D74 length: 4
        int field_0xd78; // 0x00000D78 length: 4
        int field_0xd7c; // 0x00000D7C length: 4
        int field_0xd80; // 0x00000D80 length: 4
        int field_0xd84; // 0x00000D84 length: 4
        int field_0xd88; // 0x00000D88 length: 4
        int field_0xd8c; // 0x00000D8C length: 4
        int ScribeAnimationFrames1[24]; // 0x00000D90 length: 96
        int ScribeAnimationFrames2[24]; // 0x00000DF0 length: 96
        int ScribeAnimationFrames3[24]; // 0x00000E50 length: 96
        UnitTypeInt SelectionSlotUnitTypes[28]; // 0x00000EB0 length: 112
        char* ChimpTgxArray[70]; // 0x00000F20 length: 280
        char* ChimpTgxSketchArray[80]; // 0x00001038 length: 320
        char* ChimpHelpArray[70]; // 0x00001178 length: 280
        char* ChimpBikArray[70]; // 0x00001290 length: 280
        char* BuildingHelpArray[108]; // 0x000013A8 length: 432
        char* BuildingBikArray[108]; // 0x00001558 length: 432
        char* BuildingTgxSketchArray[108]; // 0x00001708 length: 432

    } RenderingDefinedData2;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(RenderingDefinedData2) == 6328, RenderingDefinedData2);
} // namespace Game
} // namespace OpenSHC
