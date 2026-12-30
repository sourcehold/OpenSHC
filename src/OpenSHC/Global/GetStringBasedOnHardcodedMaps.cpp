#include "../Global.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

// the language versions compare the wide name with wide literals
#ifdef UNICODE
#define MAP_NAME_IS(literal, global) (_tcsicmp(mapName, TEXT(literal)) == 0)
#else
#define MAP_NAME_IS(literal, global) (OS::__stricmp(mapName, global) == 0)
#endif

namespace OpenSHC {
namespace Global {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046D390
    TCHAR* __cdecl GetStringBasedOnHardcodedMaps(TCHAR* mapName, int* hardcodedMapDescriptionGroupNum)
    {
        *hardcodedMapDescriptionGroupNum = 0;
        switch (OS::__toupper(mapName[0])) {
        case 'A':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_A_RESOURCEFUL_DIVIDE_005A61AC, S_A_RESOURCEFUL_DIVIDE_005A61AC)) {
                    *hardcodedMapDescriptionGroupNum = 2;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 1);
                }
            } else if (OS::__toupper(mapName[4]) == 'W') {
                if (MAP_NAME_IS(S_A_NEW_LAND_005A61A0, S_A_NEW_LAND_005A61A0)) {
                    *hardcodedMapDescriptionGroupNum = 112;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 111);
                }
            } else if (OS::__toupper(mapName[2]) == 'F') {
                if (MAP_NAME_IS(S_A_FRIEND_INDEED_005A6190, S_A_FRIEND_INDEED_005A6190)) {
                    *hardcodedMapDescriptionGroupNum = 62;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 61);
                }
            } else if (OS::__toupper(mapName[2]) == 'T') {
                if (MAP_NAME_IS(S_ANTIOCH_005A6188, S_ANTIOCH_005A6188)) {
                    *hardcodedMapDescriptionGroupNum = 88;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 87);
                }
            } else if (OS::__toupper(mapName[3]) == 'I') {
                if (MAP_NAME_IS(S_A_MIGHTY_OASIS_005A6178, S_A_MIGHTY_OASIS_005A6178)) {
                    *hardcodedMapDescriptionGroupNum = 94;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 93);
                }
            } else if (OS::__toupper(mapName[3]) == 'E') {
                if (MAP_NAME_IS(S_ARMENIA_005A6170, S_ARMENIA_005A6170)) {
                    *hardcodedMapDescriptionGroupNum = 84;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 83);
                }
            } else if (OS::__toupper(mapName[4]) == 'N') {
                if (MAP_NAME_IS(S_ARNON_RIVER_005A6164, S_ARNON_RIVER_005A6164)) {
                    *hardcodedMapDescriptionGroupNum = 124;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 123);
                }
            }
            break;
        case 'B':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_BORDER_PATROL_005A6154, S_BORDER_PATROL_005A6154)) {
                    *hardcodedMapDescriptionGroupNum = 80;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 79);
                }
            } else if (OS::__toupper(mapName[2]) == 'W') {
                if (MAP_NAME_IS(S_BOW_RIDGE_005A6148, S_BOW_RIDGE_005A6148)) {
                    *hardcodedMapDescriptionGroupNum = 12;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 11);
                }
            } else if (OS::__toupper(mapName[2]) == 'O') {
                if (MAP_NAME_IS(S_BROKEN_DUNE_005A613C, S_BROKEN_DUNE_005A613C)) {
                    *hardcodedMapDescriptionGroupNum = 126;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 125);
                }
            }
            break;
        case 'C':
            if (OS::__toupper(mapName[5]) == 'E') {
                if (MAP_NAME_IS(S_CENTRE_OF_THE_OASIS_005A6128, S_CENTRE_OF_THE_OASIS_005A6128)) {
                    *hardcodedMapDescriptionGroupNum = 14;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 13);
                }
            } else if (OS::__toupper(mapName[5]) == 32) {
                if (OS::__toupper(mapName[6]) == 'E') {
                    if (MAP_NAME_IS(S_CLOSE_ENCOUNTERS_005A6114, S_CLOSE_ENCOUNTERS_005A6114)) {
                        *hardcodedMapDescriptionGroupNum = 32;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 31);
                    }
                } else if (OS::__toupper(mapName[6]) == 'P') {
                    if (MAP_NAME_IS(S_CRETE_PENINSULA_005A6104, S_CRETE_PENINSULA_005A6104)) {
                        *hardcodedMapDescriptionGroupNum = 134;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 133);
                    }
                }
            } else if (OS::__toupper(mapName[5]) == 'S') {
                if (MAP_NAME_IS(S_CACTUS_VALLEY_005A60F4, S_CACTUS_VALLEY_005A60F4)) {
                    *hardcodedMapDescriptionGroupNum = 96;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 95);
                }
            } else if (OS::__toupper(mapName[5]) == 'N') {
                if (MAP_NAME_IS(S_CANYONS_005A60EC, S_CANYONS_005A60EC)) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 97);
                }
            } else if (OS::__toupper(mapName[5]) == 'D') {
                if (OS::__toupper(mapName[7]) == 'R') {
                    if (MAP_NAME_IS(S_CRUSADER_DEMO_005A60DC, S_CRUSADER_DEMO_005A60DC)) {
                        *hardcodedMapDescriptionGroupNum = 110;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 109);
                    }
                } else if (OS::__toupper(mapName[7]) == 'S') {
                    if (MAP_NAME_IS(S_CYCLADES_005A60D0, S_CYCLADES_005A60D0)) {
                        *hardcodedMapDescriptionGroupNum = 136;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 135);
                    }
                }
            } else if (OS::__toupper(mapName[5]) == 'R') {
                if (MAP_NAME_IS(S_CAESAREA_SWAMPLAND_005A60BC, S_CAESAREA_SWAMPLAND_005A60BC)) {
                    *hardcodedMapDescriptionGroupNum = 128;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 127);
                }
            } else if (OS::__toupper(mapName[5]) == 'U') {
                if (MAP_NAME_IS(S_COCONUT_TWIST_005A60AC, S_COCONUT_TWIST_005A60AC)) {
                    *hardcodedMapDescriptionGroupNum = 130;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 129);
                }
            } else if (OS::__toupper(mapName[5]) == 'Y') {
                if (MAP_NAME_IS(S_CRAGGY_CLIFFS_005A609C, S_CRAGGY_CLIFFS_005A609C)) {
                    *hardcodedMapDescriptionGroupNum = 132;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 131);
                }
            }
            break;
        case 'D':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (MAP_NAME_IS(S_DESERT_ISLAND_BLUES_005A6088, S_DESERT_ISLAND_BLUES_005A6088)) {
                    *hardcodedMapDescriptionGroupNum = 18;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 17);
                }
            } else if (OS::__toupper(mapName[1]) == 'R') {
                if (MAP_NAME_IS(S_DRAWN_AND_QUARTERED_005A6074, S_DRAWN_AND_QUARTERED_005A6074)) {
                    *hardcodedMapDescriptionGroupNum = 138;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 137);
                }
            } else if (OS::__toupper(mapName[1]) == 'U') {
                if (MAP_NAME_IS(S_DUNES_OF_NICAEA_005A6064, S_DUNES_OF_NICAEA_005A6064)) {
                    *hardcodedMapDescriptionGroupNum = 140;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 139);
                }
            }
            break;
        case 'E':
            if (OS::__toupper(mapName[1]) == 'M') {
                if (MAP_NAME_IS(S_EMPTY_HANDED_005A6054, S_EMPTY_HANDED_005A6054)) {
                    *hardcodedMapDescriptionGroupNum = 64;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 63);
                }
            } else if (OS::__toupper(mapName[1]) == 'D') {
                if (MAP_NAME_IS(S_EDESSA_005A604C, S_EDESSA_005A604C)) {
                    *hardcodedMapDescriptionGroupNum = 86;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 85);
                }
            }
            break;
        case 'F':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (MAP_NAME_IS(S_FLOOD_PLAINS_OF_JORDAN_005A6034, S_FLOOD_PLAINS_OF_JORDAN_005A6034)) {
                    *hardcodedMapDescriptionGroupNum = 142;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 141);
                }
            }
            break;
        case 'G':
            if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_GREEN_BELT_005A6028, S_GREEN_BELT_005A6028)) {
                    *hardcodedMapDescriptionGroupNum = 28;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 27);
                }
            } else if (OS::__toupper(mapName[6]) == 'H') {
                if (MAP_NAME_IS(S_GREEN_HAVEN_005A601C, S_GREEN_HAVEN_005A601C)) {
                    *hardcodedMapDescriptionGroupNum = 40;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 39);
                }
            } else if (OS::__toupper(mapName[6]) == 'E') {
                if (MAP_NAME_IS(S_GREAT_EUPHRATES_005A600C, S_GREAT_EUPHRATES_005A600C)) {
                    *hardcodedMapDescriptionGroupNum = 144;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 143);
                }
            }
            break;
        case 'H':
            if (OS::__toupper(mapName[4]) == 'Y') {
                if (MAP_NAME_IS(S_HAPPY_LAND_005A6000, S_HAPPY_LAND_005A6000)) {
                    *hardcodedMapDescriptionGroupNum = 30;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 29);
                }
            } else if (OS::__toupper(mapName[4]) == 'H') {
                if (MAP_NAME_IS(S_HEIGHT_ADVANTAGE_005A5FEC, S_HEIGHT_ADVANTAGE_005A5FEC)) {
                    *hardcodedMapDescriptionGroupNum = 10;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 9);
                }
            } else if (OS::__toupper(mapName[4]) == 32) {
                if (MAP_NAME_IS(S_HELL_ON_THE_HILL_005A5FD8, S_HELL_ON_THE_HILL_005A5FD8)) {
                    *hardcodedMapDescriptionGroupNum = 74;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 73);
                }
            } else if (OS::__toupper(mapName[4]) == 'T') {
                if (MAP_NAME_IS(S_HILLTOP_HIDEOUT_005A5FC8, S_HILLTOP_HIDEOUT_005A5FC8)) {
                    *hardcodedMapDescriptionGroupNum = 72;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 71);
                }
            } else if (OS::__toupper(mapName[4]) == 'S') {
                if (OS::__toupper(mapName[6]) == 'R') {
                    if (MAP_NAME_IS(S_HALYS_RIVER_005A5FBC, S_HALYS_RIVER_005A5FBC)) {
                        *hardcodedMapDescriptionGroupNum = 146;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 145);
                    }
                } else if (OS::__toupper(mapName[6]) == 'O') {
                    if (MAP_NAME_IS(S_HILLS_OF_ANTIOCH_005A5FA8, S_HILLS_OF_ANTIOCH_005A5FA8)) {
                        *hardcodedMapDescriptionGroupNum = 150;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 149);
                    }
                }
            } else if (OS::__toupper(mapName[4]) == 'E') {
                if (MAP_NAME_IS(S_HIDDEN_CRATER_005A5F98, S_HIDDEN_CRATER_005A5F98)) {
                    *hardcodedMapDescriptionGroupNum = 148;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 147);
                }
            }
            break;
        case 'I':
            if (OS::__toupper(mapName[3]) == 'H') {
                if (MAP_NAME_IS(S_INCHES_APART_005A5F88, S_INCHES_APART_005A5F88)) {
                    *hardcodedMapDescriptionGroupNum = 54;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 53);
                }
            } else if (OS::__toupper(mapName[3]) == 'A') {
                if (MAP_NAME_IS(S_ISLAND_HOPPIN_005A5F78, S_ISLAND_HOPPIN_005A5F78)) {
                    *hardcodedMapDescriptionGroupNum = 38;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 37);
                }
            } else if (OS::__toupper(mapName[4]) == 'A') {
                if (MAP_NAME_IS(S_ITS_A_JUNGLE_OUT_THERE_005A5F60, S_ITS_A_JUNGLE_OUT_THERE_005A5F60)) {
                    *hardcodedMapDescriptionGroupNum = 70;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 69);
                }
            } else if (OS::__toupper(mapName[7]) == 'C') {
                if (MAP_NAME_IS(S_IN_THE_CANYONS_005A5F50, S_IN_THE_CANYONS_005A5F50)) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 97);
                }
            } else if (OS::__toupper(mapName[3]) == 'T') {
                if (MAP_NAME_IS(S_IN_THE_SHADOW_005A5F40, S_IN_THE_SHADOW_005A5F40)) {
                    *hardcodedMapDescriptionGroupNum = 114;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 113);
                }
            } else if (OS::__toupper(mapName[4]) == 'J') {
                if (MAP_NAME_IS(S_ITS_JUST_NOT_FAIR_005A5F2C, S_ITS_JUST_NOT_FAIR_005A5F2C)) {
                    *hardcodedMapDescriptionGroupNum = 122;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 121);
                }
            }
            break;
        case 'L':
            if (OS::__toupper(mapName[6]) == 'H') {
                if (MAP_NAME_IS(S_LOVE_THY_NEIGHBOUR_005A5F18, S_LOVE_THY_NEIGHBOUR_005A5F18)) {
                    *hardcodedMapDescriptionGroupNum = 58;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 57);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_LARGE_BARREN_DESERT_005A5F04, S_LARGE_BARREN_DESERT_005A5F04)) {
                    *hardcodedMapDescriptionGroupNum = 100;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 99);
                }
            } else if (OS::__toupper(mapName[6]) == 'I') {
                if (MAP_NAME_IS(S_LARGE_ISLAND_005A5EF4, S_LARGE_ISLAND_005A5EF4)) {
                    *hardcodedMapDescriptionGroupNum = 102;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 101);
                }
            } else if (OS::__toupper(mapName[6]) == 'F') {
                if (MAP_NAME_IS(S_LAND_OF_THE_CACTUS_005A5EE0, S_LAND_OF_THE_CACTUS_005A5EE0)) {
                    *hardcodedMapDescriptionGroupNum = 120;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 119);
                }
            } else if (OS::__toupper(mapName[6]) == 'M') {
                if (MAP_NAME_IS(S_LACUS_MAGNUS_005A5ED0, S_LACUS_MAGNUS_005A5ED0)) {
                    *hardcodedMapDescriptionGroupNum = 152;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 151);
                }
            } else if (OS::__toupper(mapName[6]) == 'O') {
                if (MAP_NAME_IS(S_LAKES_OF_KONYA_005A5EC0, S_LAKES_OF_KONYA_005A5EC0)) {
                    *hardcodedMapDescriptionGroupNum = 154;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 153);
                }
            } else if (OS::__toupper(mapName[6]) == 'A') {
                if (MAP_NAME_IS(S_LAKE_QADDAS_005A5EB4, S_LAKE_QADDAS_005A5EB4)) {
                    *hardcodedMapDescriptionGroupNum = 156;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 155);
                }
            } else if (OS::__toupper(mapName[6]) == 32) {
                if (MAP_NAME_IS(S_LITANI_AND_JORDAN_005A5EA0, S_LITANI_AND_JORDAN_005A5EA0)) {
                    *hardcodedMapDescriptionGroupNum = 158;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 157);
                }
            }
            break;
        case 'N':
            if (OS::__toupper(mapName[2]) == 32) {
                if (MAP_NAME_IS(S_NO_ESCAPE_005A5E94, S_NO_ESCAPE_005A5E94)) {
                    *hardcodedMapDescriptionGroupNum = 34;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 33);
                }
            } else if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_NORTH_VS_SOUTH_005A5E84, S_NORTH_VS_SOUTH_005A5E84)) {
                    *hardcodedMapDescriptionGroupNum = 42;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 41);
                }
            }
            break;
        case 'M':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_MARSHY_MAYHEM_005A5E74, S_MARSHY_MAYHEM_005A5E74)) {
                    *hardcodedMapDescriptionGroupNum = 66;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 65);
                }
            } else if (OS::__toupper(mapName[2]) == 'L') {
                if (MAP_NAME_IS(S_MELOS_005A5E6C, S_MELOS_005A5E6C)) {
                    *hardcodedMapDescriptionGroupNum = 160;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 159);
                }
            }
            break;
        case 'O':
            if (OS::__toupper(mapName[6]) == 'S') {
                if (MAP_NAME_IS(S_OASIS_STRUGGLE_005A5E5C, S_OASIS_STRUGGLE_005A5E5C)) {
                    *hardcodedMapDescriptionGroupNum = 4;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 3);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_OASIS_BY_THE_SEA_005A5E48, S_OASIS_BY_THE_SEA_005A5E48)) {
                    *hardcodedMapDescriptionGroupNum = 108;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 107);
                }
            }
            break;
        case 'P':
            if (OS::__toupper(mapName[3]) == 'G') {
                if (MAP_NAME_IS(S_PIGGY_IN_THE_MIDDLE_005A5E34, S_PIGGY_IN_THE_MIDDLE_005A5E34)) {
                    *hardcodedMapDescriptionGroupNum = 24;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 23);
                }
            } else if (OS::__toupper(mapName[3]) == 32) {
                if (MAP_NAME_IS(S_PIG_IN_A_POKE_005A5E24, S_PIG_IN_A_POKE_005A5E24)) {
                    *hardcodedMapDescriptionGroupNum = 162;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 161);
                }
            } else if (OS::__toupper(mapName[3]) == 'V') {
                if (MAP_NAME_IS(S_PROVINCE_OF_BODRUM_005A5E10, S_PROVINCE_OF_BODRUM_005A5E10)) {
                    *hardcodedMapDescriptionGroupNum = 164;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 163);
                }
            }
            break;
        case 'R':
            if (OS::__toupper(mapName[6]) == 'I') {
                if (MAP_NAME_IS(S_RIVERSIDE_RAMPAGE_005A5DFC, S_RIVERSIDE_RAMPAGE_005A5DFC)) {
                    *hardcodedMapDescriptionGroupNum = 68;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 67);
                }
            } else if (OS::__toupper(mapName[6]) == 'O') {
                if (MAP_NAME_IS(S_ROCKY_OASIS_005A5DF0, S_ROCKY_OASIS_005A5DF0)) {
                    *hardcodedMapDescriptionGroupNum = 104;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 103);
                }
            } else if (OS::__toupper(mapName[6]) == 'E') {
                if (MAP_NAME_IS(S_REED_SEA_005A5DE4, S_REED_SEA_005A5DE4)) {
                    *hardcodedMapDescriptionGroupNum = 166;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 165);
                }
            } else if (OS::__toupper(mapName[6]) == 32) {
                if (MAP_NAME_IS(S_REGION_OF_CORINTH_005A5DD0, S_REGION_OF_CORINTH_005A5DD0)) {
                    *hardcodedMapDescriptionGroupNum = 168;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 167);
                }
            } else if (OS::__toupper(mapName[6]) == 'A') {
                if (MAP_NAME_IS(S_ROCK_FACE_005A5DC4, S_ROCK_FACE_005A5DC4)) {
                    *hardcodedMapDescriptionGroupNum = 170;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 169);
                }
            }
            break;
        case 'S':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (MAP_NAME_IS(S_SLEEPING_WITH_THE_ENEMY_005A5DAC, S_SLEEPING_WITH_THE_ENEMY_005A5DAC)) {
                    *hardcodedMapDescriptionGroupNum = 56;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 55);
                }
            } else if (OS::__toupper(mapName[1]) == 'T') {
                if (MAP_NAME_IS(S_STRATI_005A5DA4, S_STRATI_005A5DA4)) {
                    *hardcodedMapDescriptionGroupNum = 172;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 171);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_SMALL_BARREN_DESERT_005A5D90, S_SMALL_BARREN_DESERT_005A5D90)) {
                    *hardcodedMapDescriptionGroupNum = 82;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 81);
                }
            } else if (OS::__toupper(mapName[6]) == 'I') {
                if (MAP_NAME_IS(S_SMALL_ISLAND_005A5D80, S_SMALL_ISLAND_005A5D80)) {
                    *hardcodedMapDescriptionGroupNum = 106;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 105);
                }
            }
            break;
        case 'T':
            if (OS::__toupper(mapName[1]) == 'Y') {
                if (MAP_NAME_IS(S_TYRE_005A5D78, S_TYRE_005A5D78)) {
                    *hardcodedMapDescriptionGroupNum = 92;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 91);
                }
            } else {
                switch (OS::__toupper(mapName[4])) {
                case 'O':
                    if (OS::__toupper(mapName[5]) == 'L') {
                        if (MAP_NAME_IS(S_TRIPOLI_005A5D70, S_TRIPOLI_005A5D70)) {
                            *hardcodedMapDescriptionGroupNum = 90;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 89);
                        }
                    } else if (OS::__toupper(mapName[5]) == 'S') {
                        if (MAP_NAME_IS(S_THASOS_005A5D68, S_THASOS_005A5D68)) {
                            *hardcodedMapDescriptionGroupNum = 174;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 173);
                        }
                    }
                    break;
                case 'V':
                    if (OS::__toupper(mapName[5]) == 'A') {
                        if (MAP_NAME_IS(S_THE_VALLEY_005A5D5C, S_THE_VALLEY_005A5D5C)) {
                            *hardcodedMapDescriptionGroupNum = 78;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 77);
                        }
                    }
                    break;
                case 'B':
                    if (OS::__toupper(mapName[5]) == 'U') {
                        if (MAP_NAME_IS(S_THE_BULLS_EYE_005A5D4C, S_THE_BULLS_EYE_005A5D4C)) {
                            *hardcodedMapDescriptionGroupNum = 22;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 21);
                        }
                    }
                    break;
                case 'C':
                    if (OS::__toupper(mapName[1]) == 'O') {
                        if (MAP_NAME_IS(S_TOO_CLOSE_FOR_COMFORT_005A5D34, S_TOO_CLOSE_FOR_COMFORT_005A5D34)) {
                            *hardcodedMapDescriptionGroupNum = 6;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 5);
                        }
                    }
                    break;
                case 'E':
                    if (OS::__toupper(mapName[1]) == 'A') {
                        if (MAP_NAME_IS(S_TARGET_ZONE_005A5D28, S_TARGET_ZONE_005A5D28)) {
                            *hardcodedMapDescriptionGroupNum = 16;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 15);
                        }
                    } else if (OS::__toupper(mapName[1]) == 'R') {
                        if (MAP_NAME_IS(S_TRAPESAC_ISLAND_005A5D18, S_TRAPESAC_ISLAND_005A5D18)) {
                            *hardcodedMapDescriptionGroupNum = 178;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 177);
                        }
                    }
                    break;
                case 'F':
                    if (OS::__toupper(mapName[7]) == 'D') {
                        if (MAP_NAME_IS(S_THE_FORD_ACROSS_THE_RIVER_005A5CFC, S_THE_FORD_ACROSS_THE_RIVER_005A5CFC)) {
                            *hardcodedMapDescriptionGroupNum = 8;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 7);
                        }
                    } else if (OS::__toupper(mapName[7]) == 'E') {
                        if (MAP_NAME_IS(S_THE_FOREST_OASIS_005A5CE8, S_THE_FOREST_OASIS_005A5CE8)) {
                            *hardcodedMapDescriptionGroupNum = 52;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 51);
                        }
                    }
                    break;
                case 'G':
                    if (OS::__toupper(mapName[5]) == 'R') {
                        if (MAP_NAME_IS(S_THE_GREAT_LAKE_005A5CD8, S_THE_GREAT_LAKE_005A5CD8)) {
                            *hardcodedMapDescriptionGroupNum = 26;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 25);
                        }
                    } else if (OS::__toupper(mapName[5]) == 'U') {
                        if (MAP_NAME_IS(S_THE_GUARDIANS_005A5CC8, S_THE_GUARDIANS_005A5CC8)) {
                            *hardcodedMapDescriptionGroupNum = 48;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 47);
                        }
                    }
                    break;
                case 'K':
                    if (OS::__toupper(mapName[5]) == 'I') {
                        if (MAP_NAME_IS(S_THE_KILLING_PLAINS_005A5CB4, S_THE_KILLING_PLAINS_005A5CB4)) {
                            *hardcodedMapDescriptionGroupNum = 36;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 35);
                        }
                    }
                    break;
                case 'L':
                    if (OS::__toupper(mapName[5]) == 'A') {
                        if (MAP_NAME_IS(S_THE_LAST_STAND_005A5CA4, S_THE_LAST_STAND_005A5CA4)) {
                            *hardcodedMapDescriptionGroupNum = 50;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 49);
                        }
                    }
                    break;
                case 'R':
                    if (OS::__toupper(mapName[5]) == 'I') {
                        if (MAP_NAME_IS(S_THE_RIVER_005A5C98, S_THE_RIVER_005A5C98)) {
                            *hardcodedMapDescriptionGroupNum = 20;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 19);
                        }
                    }
                    break;
                case 'T':
                    if (OS::__toupper(mapName[5]) == 'R') {
                        if (MAP_NAME_IS(S_THE_TRENCH_005A5C8C, S_THE_TRENCH_005A5C8C)) {
                            *hardcodedMapDescriptionGroupNum = 60;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 59);
                        }
                    }
                    break;
                case 'W':
                    if (OS::__toupper(mapName[5]) == 'E') {
                        if (MAP_NAME_IS(S_THE_WET_LANDS_005A5C7C, S_THE_WET_LANDS_005A5C7C)) {
                            *hardcodedMapDescriptionGroupNum = 76;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 75);
                        }
                    }
                    break;
                case 'D':
                    if (OS::__toupper(mapName[5]) == 'U') {
                        if (MAP_NAME_IS(S_THE_DUNES_005A5C70, S_THE_DUNES_005A5C70)) {
                            *hardcodedMapDescriptionGroupNum = 118;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 117);
                        }
                    }
                    break;
                case 'S':
                    if (OS::__toupper(mapName[3]) == 'O') {
                        if (MAP_NAME_IS(S_TILOS_005A5C68, S_TILOS_005A5C68)) {
                            *hardcodedMapDescriptionGroupNum = 176;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 175);
                        }
                    }
                    break;
                case 'I':
                    if (OS::__toupper(mapName[5]) == 'N') {
                        if (MAP_NAME_IS(S_TWO_IN_A_BED_005A5C58, S_TWO_IN_A_BED_005A5C58)) {
                            *hardcodedMapDescriptionGroupNum = 180;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 179);
                        }
                    }
                    break;
                }
            }
            break;
        case 'U':
            if (OS::__toupper(mapName[1]) == 'P') {
                if (MAP_NAME_IS(S_UPWARDS_ALLIANCE_005A5C44, S_UPWARDS_ALLIANCE_005A5C44)) {
                    *hardcodedMapDescriptionGroupNum = 44;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 43);
                }
            }
            break;
        case 'W':
            if (OS::__toupper(mapName[2]) == 'S') {
                if (MAP_NAME_IS(S_WEST_COAST_005A5C38, S_WEST_COAST_005A5C38)) {
                    *hardcodedMapDescriptionGroupNum = 46;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 45);
                }
            } else if (OS::__toupper(mapName[2]) == 'T') {
                if (MAP_NAME_IS(S_WATERING_HOLES_005A5C28, S_WATERING_HOLES_005A5C28)) {
                    *hardcodedMapDescriptionGroupNum = 116;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 115);
                }
            } else if (OS::__toupper(mapName[2]) == 'L') {
                if (MAP_NAME_IS(S_WALL_OF_IRON_005A5C18, S_WALL_OF_IRON_005A5C18)) {
                    *hardcodedMapDescriptionGroupNum = 182;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 181);
                }
            }
            break;
        }
        switch (OS::__toupper(mapName[0])) {
        case 'B':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (MAP_NAME_IS(S_BEST_FRIENDS_005A5C08, S_BEST_FRIENDS_005A5C08)) {
                    *hardcodedMapDescriptionGroupNum = 94;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 93);
                }
            } else if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_BIRD_IN_FLIGHT_005A5BF8, S_BIRD_IN_FLIGHT_005A5BF8)) {
                    *hardcodedMapDescriptionGroupNum = 83;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 82);
                }
            }
            break;
        case 'C':
            if (OS::__toupper(mapName[1]) == 'O') {
                if (MAP_NAME_IS(S_COASTAL_TRAP_005A5BE8, S_COASTAL_TRAP_005A5BE8)) {
                    *hardcodedMapDescriptionGroupNum = 88;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 87);
                }
            } else if (OS::__toupper(mapName[1]) == 'R') {
                if (MAP_NAME_IS(S_CROSSROADS_005A5BDC, S_CROSSROADS_005A5BDC)) {
                    *hardcodedMapDescriptionGroupNum = 100;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 99);
                }
            }
            break;
        case 'D':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_DIVIDED_005A5BD4, S_DIVIDED_005A5BD4)) {
                    *hardcodedMapDescriptionGroupNum = 96;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 95);
                }
            }
            break;
        case 'E':
            if (OS::__toupper(mapName[1]) == 'N') {
                if (MAP_NAME_IS(S_ENCLOSURE_005A5BC8, S_ENCLOSURE_005A5BC8)) {
                    *hardcodedMapDescriptionGroupNum = 91;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 90);
                }
            }
            break;
        case 'F':
            if (OS::__toupper(mapName[1]) == 'U') {
                if (MAP_NAME_IS(S_FURY_BAY_005A5BBC, S_FURY_BAY_005A5BBC)) {
                    *hardcodedMapDescriptionGroupNum = 84;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 83);
                }
            }
            break;
        case 'J':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (MAP_NAME_IS(S_JEALOUS_NEIGHBOURS_005A5BA8, S_JEALOUS_NEIGHBOURS_005A5BA8)) {
                    *hardcodedMapDescriptionGroupNum = 97;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 96);
                }
            }
            break;
        case 'L':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_LIONHEART_005A5B9C, S_LIONHEART_005A5B9C)) {
                    *hardcodedMapDescriptionGroupNum = 99;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 98);
                }
            } else if (OS::__toupper(mapName[1]) == 'O') {
                if (MAP_NAME_IS(S_LOOK_OUT_005A5B90, S_LOOK_OUT_005A5B90)) {
                    *hardcodedMapDescriptionGroupNum = 82;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 81);
                }
            }
            break;
        case 'M':
            switch (OS::__toupper(mapName[3])) {
            case 'D':
                if (OS::__toupper(mapName[4]) == 'I') {
                    if (MAP_NAME_IS(S_MP_DIVIDED_005A5B84, S_MP_DIVIDED_005A5B84)) {
                        *hardcodedMapDescriptionGroupNum = 102;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 101);
                    }
                } else if (OS::__toupper(mapName[4]) == 'O') {
                    if (MAP_NAME_IS(S_MP_DOWNHILL_SCRUM_005A5B70, S_MP_DOWNHILL_SCRUM_005A5B70)) {
                        *hardcodedMapDescriptionGroupNum = 103;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 102);
                    }
                }
                break;
            case 'N':
                if (OS::__toupper(mapName[6]) == 'M') {
                    if (MAP_NAME_IS(S_MP_NO_MANS_LAND_005A5B60, S_MP_NO_MANS_LAND_005A5B60)) {
                        *hardcodedMapDescriptionGroupNum = 104;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 103);
                    }
                } else if (OS::__toupper(mapName[6]) == 'W') {
                    if (MAP_NAME_IS(S_MP_NO_WHERE_TO_HIDE_005A5B4C, S_MP_NO_WHERE_TO_HIDE_005A5B4C)) {
                        *hardcodedMapDescriptionGroupNum = 105;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 104);
                    }
                }
                break;
            case 'S':
                if (OS::__toupper(mapName[4]) == 'L') {
                    if (MAP_NAME_IS(S_MP_SLOPES_OF_DOOM_005A5B38, S_MP_SLOPES_OF_DOOM_005A5B38)) {
                        *hardcodedMapDescriptionGroupNum = 106;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 105);
                    }
                } else if (OS::__toupper(mapName[4]) == 'N') {
                    if (MAP_NAME_IS(S_MP_SNAKE_RIVER_005A5B28, S_MP_SNAKE_RIVER_005A5B28)) {
                        *hardcodedMapDescriptionGroupNum = 107;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 106);
                    }
                } else if (OS::__toupper(mapName[4]) == 'U') {
                    if (MAP_NAME_IS(S_MP_SURROUNDED_005A5B18, S_MP_SURROUNDED_005A5B18)) {
                        *hardcodedMapDescriptionGroupNum = 108;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 107);
                    }
                }
                break;
            case 'T':
                if (OS::__toupper(mapName[4]) == 'H') {
                    if (MAP_NAME_IS(S_MP_THE_ROCKY_DIVIDE_005A5B04, S_MP_THE_ROCKY_DIVIDE_005A5B04)) {
                        *hardcodedMapDescriptionGroupNum = 109;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 108);
                    }
                } else if (OS::__toupper(mapName[4]) == 'W') {
                    if (MAP_NAME_IS(S_MP_TWO_FALLS_005A5AF4, S_MP_TWO_FALLS_005A5AF4)) {
                        *hardcodedMapDescriptionGroupNum = 110;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 109);
                    }
                }
                break;
            case 'V':
                if (OS::__toupper(mapName[4]) == 'A') {
                    if (MAP_NAME_IS(S_MP_VALLEY_OF_THE_LORDS_005A5ADC, S_MP_VALLEY_OF_THE_LORDS_005A5ADC)) {
                        *hardcodedMapDescriptionGroupNum = 111;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 110);
                    }
                }
                break;
            }
            break;
        case 'P':
            if (OS::__toupper(mapName[1]) == 'H') {
                if (MAP_NAME_IS(S_PHOENIX_005A5AD4, S_PHOENIX_005A5AD4)) {
                    *hardcodedMapDescriptionGroupNum = 87;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 86);
                }
            }
            break;
        case 'R':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_RIVERS_FORK_005A5AC8, S_RIVERS_FORK_005A5AC8)) {
                    *hardcodedMapDescriptionGroupNum = 90;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 89);
                }
            }
            break;
        case 'S':
            if (OS::__toupper(mapName[1]) == 'N') {
                if (MAP_NAME_IS(S_SNAKE_RIVER_005A5ABC, S_SNAKE_RIVER_005A5ABC)) {
                    *hardcodedMapDescriptionGroupNum = 85;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 84);
                }
            } else if (OS::__toupper(mapName[1]) == 'P') {
                if (MAP_NAME_IS(S_SPIDER_ISLAND_005A5AAC, S_SPIDER_ISLAND_005A5AAC)) {
                    *hardcodedMapDescriptionGroupNum = 95;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 94);
                }
            } else if (OS::__toupper(mapName[1]) == 'W') {
                if (MAP_NAME_IS(S_SWAMPY_ISLAND_005A5A9C, S_SWAMPY_ISLAND_005A5A9C)) {
                    *hardcodedMapDescriptionGroupNum = 86;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 85);
                }
            }
            break;
        case 'T':
            if (OS::__toupper(mapName[4]) == 'H') {
                if (MAP_NAME_IS(S_THE_HOST_005A5A90, S_THE_HOST_005A5A90)) {
                    *hardcodedMapDescriptionGroupNum = 93;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 92);
                }
            } else if (OS::__toupper(mapName[4]) == 'E') {
                if (MAP_NAME_IS(S_THREE_LITTLE_PIGS_005A5A7C, S_THREE_LITTLE_PIGS_005A5A7C)) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 97);
                }
            }
            break;
        case 'U':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (MAP_NAME_IS(S_ULTIMATE_VICTORY_005A5A68, S_ULTIMATE_VICTORY_005A5A68)) {
                    *hardcodedMapDescriptionGroupNum = 101;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 100);
                }
            }
            break;
        case 'W':
            if (OS::__toupper(mapName[1]) == 'A') {
                if (MAP_NAME_IS(S_WAZIRS_FORTRESS_005A5A58, S_WAZIRS_FORTRESS_005A5A58)) {
                    *hardcodedMapDescriptionGroupNum = 89;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 88);
                }
            } else if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_WIDE_OPEN_PLAIN_005A5A48, S_WIDE_OPEN_PLAIN_005A5A48)) {
                    *hardcodedMapDescriptionGroupNum = 92;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 91);
                }
            }
            break;
        }
        return mapName;
    }

} // namespace Global
} // namespace OpenSHC
