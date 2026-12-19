/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Buildings/BuildingType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Buildings {
        typedef enum BuildingType {

            BT_NONE = 0, // 0x00000000
            BT_HOVEL = 1, // 0x00000001
            BT_HOUSE = 2, // 0x00000002
            BT_WOODCUTTERSHUT = 3, // 0x00000003
            BT_OXTETHER = 4, // 0x00000004
            BT_IRONMINE = 5, // 0x00000005
            BT_PITCHRIG = 6, // 0x00000006
            BT_HUNTERSHUT = 7, // 0x00000007
            BT_MERCENARYPOST = 8, // 0x00000008
            BT_BARRACKS = 9, // 0x00000009
            BT_STOCKPILE = 10, // 0x0000000A
            BT_ARMORY = 11, // 0x0000000B
            BT_FLETCHER = 12, // 0x0000000C
            BT_BLACKSMITH = 13, // 0x0000000D
            BT_POLETURNER = 14, // 0x0000000E
            BT_ARMOURER = 15, // 0x0000000F
            BT_TANNER = 16, // 0x00000010
            BT_BAKERY = 17, // 0x00000011
            BT_BREWERY = 18, // 0x00000012
            BT_GRANARY = 19, // 0x00000013
            BT_QUARRY = 20, // 0x00000014
            BT_QUARRYSTOCKPILE = 21, // 0x00000015
            BT_INN = 22, // 0x00000016
            BT_APOTHECARY = 23, // 0x00000017
            BT_ENGINEERSGUILD = 24, // 0x00000018
            BT_TUNNELERSGUILD = 25, // 0x00000019
            BT_MARKETPLACE = 26, // 0x0000001A
            BT_WELL = 27, // 0x0000001B
            BT_OILSMELTER = 28, // 0x0000001C
            BT_SIEGETENT = 29, // 0x0000001D
            BT_WHEATFARM = 30, // 0x0000001E
            BT_HOPFARM = 31, // 0x0000001F
            BT_APPLEFARM = 32, // 0x00000020
            BT_DAIRYFARM = 33, // 0x00000021
            BT_MILL = 34, // 0x00000022
            BT_STABLES = 35, // 0x00000023
            BT_CHAPEL = 36, // 0x00000024
            BT_CHURCH = 37, // 0x00000025
            BT_CATHEDRAL = 38, // 0x00000026
            BT_RUINS = 39, // 0x00000027
            BT_MANORHOUSE = 40, // 0x00000028
            BT_STONEKEEP = 41, // 0x00000029
            BT_STRONGHOLD = 42, // 0x0000002A
            BT_KEEPFOUR = 43, // 0x0000002B
            BT_KEEPFIVE = 44, // 0x0000002C
            BT_GATEHOUSELARGE = 45, // 0x0000002D
            BT_GATEHOUSESMALL = 46, // 0x0000002E
            BT_WOODGATE1 = 47, // 0x0000002F
            BT_WOODGATE2 = 48, // 0x00000030
            BT_DRAWBRIDGE = 49, // 0x00000031
            BT_TUNNEL = 50, // 0x00000032
            BT_CAMPFIRE = 51, // 0x00000033
            BT_SIGNPOST = 52, // 0x00000034
            BT_PARADEGROUND = 53, // 0x00000035
            BT_FIREBALLISTA = 54, // 0x00000036
            BT_CAMPGROUND = 55, // 0x00000037
            BT_PARADEGROUND2 = 56, // 0x00000038
            BT_PARADEGROUND3 = 57, // 0x00000039
            BT_PARADEGROUND4 = 58, // 0x0000003A
            BT_PARADEGROUND5 = 59, // 0x0000003B
            BT_GATEHOUSE = 60, // 0x0000003C
            BT_TOWER = 61, // 0x0000003D
            BT_GALLOWS = 62, // 0x0000003E
            BT_STOCKS = 63, // 0x0000003F
            BT_WITCHHOIST = 64, // 0x00000040
            BT_MAYPOLE = 65, // 0x00000041
            BT_GARDEN = 66, // 0x00000042
            BT_KILLINGPIT = 67, // 0x00000043
            BT_PITCHDITCH = 68, // 0x00000044
            BT_SIEGETOWER_PLACED = 69, // 0x00000045
            BT_WATERPOT = 70, // 0x00000046
            BT_KEEPDOOR_LEFT = 71, // 0x00000047
            BT_KEEPDOOR_RIGHT = 72, // 0x00000048
            BT_KEEPDOOR = 73, // 0x00000049
            BT_TOWER1 = 74, // 0x0000004A
            BT_TOWER2 = 75, // 0x0000004B
            BT_TOWER3 = 76, // 0x0000004C
            BT_TOWER4 = 77, // 0x0000004D
            BT_TOWER5 = 78, // 0x0000004E
            BT_TOWER5_DESTROYED = 79, // 0x0000004F
            BT_CATAPULT = 80, // 0x00000050
            BT_TREBUCHET = 81, // 0x00000051
            BT_SIEGE_TOWER = 82, // 0x00000052
            BT_BATTERING_RAM = 83, // 0x00000053
            BT_SHIELD = 84, // 0x00000054
            BT_TUNNEL_CONSTRUCTION = 85, // 0x00000055
            // fixme: the cost rows of the two ruins below also hold the price of the tower mangonel and the tower
            // fixme: ballista (50 gold). placeBuilding charges a building's cost row for every placement, also for the
            // fixme: ruin a collapsing tower leaves, so losing a lookout or perimeter tower costs its owner 50 gold.
            BT_TOWER1_DESTROYED = 86, // 0x00000056
            BT_TOWER2_DESTROYED = 87, // 0x00000057
            BT_TOWER3_DESTROYED = 88, // 0x00000058
            BT_TOWER4_DESTROYED = 89, // 0x00000059
            BT_WALL = 90, // 0x0000005A
            BT_CESSPIT = 91, // 0x0000005B
            BT_BURNINGSTAKE = 92, // 0x0000005C
            BT_GIBBET = 93, // 0x0000005D
            BT_DUNGEON = 94, // 0x0000005E
            BT_STRETCHINGRACK = 95, // 0x0000005F
            BT_RACKFLOGGING = 96, // 0x00000060
            BT_CHOPPINGBLOCK = 97, // 0x00000061
            BT_DUNKINGSTOOL = 98, // 0x00000062
            BT_DOGCAGE = 99, // 0x00000063
            BT_STATUE = 100, // 0x00000064
            BT_SHRINE = 101, // 0x00000065
            BT_BEEHIVE = 102, // 0x00000066
            BT_DANCINGBEAR = 103, // 0x00000067
            BT_POND = 104, // 0x00000068
            BT_BEARCAVE = 105, // 0x00000069
            BT_OUTPOST_EUROPEAN = 106, // 0x0000006A
            BT_OUTPOST_ARABIAN = 107 // 0x0000006B

        } BuildingType;

        static_assert_cpp98_obj(sizeof(BuildingType) == 4, BuildingType);
    } // namespace Buildings
} // namespace Map
} // namespace OpenSHC
