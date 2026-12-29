#include "../Global.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-literals.hpp"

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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046D5B0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046D390
    TCHAR* __cdecl GetStringBasedOnHardcodedMaps(TCHAR* mapName, int* hardcodedMapDescriptionGroupNum)
    {
        *hardcodedMapDescriptionGroupNum = 0;
        switch (OS::__toupper(mapName[0])) {
        case 'A':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_A_RESOURCEFUL_DIVIDE_005A61AC, s_A_resourceful_divide_005a61ac)) {
                    *hardcodedMapDescriptionGroupNum = 2;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 1);
                }
            } else if (OS::__toupper(mapName[4]) == 'W') {
                if (MAP_NAME_IS(S_A_NEW_LAND_005A61A0, s_A_New_Land_005a61a0)) {
                    *hardcodedMapDescriptionGroupNum = 112;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 111);
                }
            } else if (OS::__toupper(mapName[2]) == 'F') {
                if (MAP_NAME_IS(S_A_FRIEND_INDEED_005A6190, s_A_Friend_Indeed_005a6190)) {
                    *hardcodedMapDescriptionGroupNum = 62;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 61);
                }
            } else if (OS::__toupper(mapName[2]) == 'T') {
                if (MAP_NAME_IS(S_ANTIOCH_005A6188, s_Antioch_005a6188)) {
                    *hardcodedMapDescriptionGroupNum = 88;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 87);
                }
            } else if (OS::__toupper(mapName[3]) == 'I') {
                if (MAP_NAME_IS(S_A_MIGHTY_OASIS_005A6178, s_A_Mighty_Oasis_005a6178)) {
                    *hardcodedMapDescriptionGroupNum = 94;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 93);
                }
            } else if (OS::__toupper(mapName[3]) == 'E') {
                if (MAP_NAME_IS(S_ARMENIA_005A6170, s_Armenia_005a6170)) {
                    *hardcodedMapDescriptionGroupNum = 84;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 83);
                }
            } else if (OS::__toupper(mapName[4]) == 'N') {
                if (MAP_NAME_IS(S_ARNON_RIVER_005A6164, s_Arnon_River_005a6164)) {
                    *hardcodedMapDescriptionGroupNum = 124;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 123);
                }
            }
            break;
        case 'B':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_BORDER_PATROL_005A6154, s_Border_Patrol_005a6154)) {
                    *hardcodedMapDescriptionGroupNum = 80;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 79);
                }
            } else if (OS::__toupper(mapName[2]) == 'W') {
                if (MAP_NAME_IS(S_BOW_RIDGE_005A6148, s_Bow_Ridge_005a6148)) {
                    *hardcodedMapDescriptionGroupNum = 12;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 11);
                }
            } else if (OS::__toupper(mapName[2]) == 'O') {
                if (MAP_NAME_IS(S_BROKEN_DUNE_005A613C, s_Broken_Dune_005a613c)) {
                    *hardcodedMapDescriptionGroupNum = 126;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 125);
                }
            }
            break;
        case 'C':
            if (OS::__toupper(mapName[5]) == 'E') {
                if (MAP_NAME_IS(S_CENTRE_OF_THE_OASIS_005A6128, s_Centre_of_the_Oasis_005a6128)) {
                    *hardcodedMapDescriptionGroupNum = 14;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 13);
                }
            } else if (OS::__toupper(mapName[5]) == 32) {
                if (OS::__toupper(mapName[6]) == 'E') {
                    if (MAP_NAME_IS(S_CLOSE_ENCOUNTERS_005A6114, s_Close_Encounters_005a6114)) {
                        *hardcodedMapDescriptionGroupNum = 32;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 31);
                    }
                } else if (OS::__toupper(mapName[6]) == 'P') {
                    if (MAP_NAME_IS(S_CRETE_PENINSULA_005A6104, s_Crete_Peninsula_005a6104)) {
                        *hardcodedMapDescriptionGroupNum = 134;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 133);
                    }
                }
            } else if (OS::__toupper(mapName[5]) == 'S') {
                if (MAP_NAME_IS(S_CACTUS_VALLEY_005A60F4, s_Cactus_Valley_005a60f4)) {
                    *hardcodedMapDescriptionGroupNum = 96;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 95);
                }
            } else if (OS::__toupper(mapName[5]) == 'N') {
                if (MAP_NAME_IS(S_CANYONS_005A60EC, s_Canyons_005a60ec)) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 97);
                }
            } else if (OS::__toupper(mapName[5]) == 'D') {
                if (OS::__toupper(mapName[7]) == 'R') {
                    if (MAP_NAME_IS(S_CRUSADER_DEMO_005A60DC, s_Crusader_Demo_005a60dc)) {
                        *hardcodedMapDescriptionGroupNum = 110;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 109);
                    }
                } else if (OS::__toupper(mapName[7]) == 'S') {
                    if (MAP_NAME_IS(S_CYCLADES_005A60D0, s_Cyclades_005a60d0)) {
                        *hardcodedMapDescriptionGroupNum = 136;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 135);
                    }
                }
            } else if (OS::__toupper(mapName[5]) == 'R') {
                if (MAP_NAME_IS(S_CAESAREA_SWAMPLAND_005A60BC, s_Caesarea_Swampland_005a60bc)) {
                    *hardcodedMapDescriptionGroupNum = 128;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 127);
                }
            } else if (OS::__toupper(mapName[5]) == 'U') {
                if (MAP_NAME_IS(S_COCONUT_TWIST_005A60AC, s_Coconut_Twist_005a60ac)) {
                    *hardcodedMapDescriptionGroupNum = 130;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 129);
                }
            } else if (OS::__toupper(mapName[5]) == 'Y') {
                if (MAP_NAME_IS(S_CRAGGY_CLIFFS_005A609C, s_Craggy_Cliffs_005a609c)) {
                    *hardcodedMapDescriptionGroupNum = 132;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 131);
                }
            }
            break;
        case 'D':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (MAP_NAME_IS(S_DESERT_ISLAND_BLUES_005A6088, s_Desert_Island_Blues_005a6088)) {
                    *hardcodedMapDescriptionGroupNum = 18;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 17);
                }
            } else if (OS::__toupper(mapName[1]) == 'R') {
                if (MAP_NAME_IS(S_DRAWN_AND_QUARTERED_005A6074, s_Drawn_and_Quartered_005a6074)) {
                    *hardcodedMapDescriptionGroupNum = 138;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 137);
                }
            } else if (OS::__toupper(mapName[1]) == 'U') {
                if (MAP_NAME_IS(S_DUNES_OF_NICAEA_005A6064, s_Dunes_of_Nicaea_005a6064)) {
                    *hardcodedMapDescriptionGroupNum = 140;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 139);
                }
            }
            break;
        case 'E':
            if (OS::__toupper(mapName[1]) == 'M') {
                if (MAP_NAME_IS(S_EMPTY_HANDED_005A6054, s_Empty_Handed_005a6054)) {
                    *hardcodedMapDescriptionGroupNum = 64;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 63);
                }
            } else if (OS::__toupper(mapName[1]) == 'D') {
                if (MAP_NAME_IS(S_EDESSA_005A604C, s_Edessa_005a604c)) {
                    *hardcodedMapDescriptionGroupNum = 86;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 85);
                }
            }
            break;
        case 'F':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (MAP_NAME_IS(S_FLOOD_PLAINS_OF_JORDAN_005A6034, s_Flood_Plains_of_Jordan_005a6034)) {
                    *hardcodedMapDescriptionGroupNum = 142;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 141);
                }
            }
            break;
        case 'G':
            if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_GREEN_BELT_005A6028, s_Green_Belt_005a6028)) {
                    *hardcodedMapDescriptionGroupNum = 28;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 27);
                }
            } else if (OS::__toupper(mapName[6]) == 'H') {
                if (MAP_NAME_IS(S_GREEN_HAVEN_005A601C, s_Green_Haven_005a601c)) {
                    *hardcodedMapDescriptionGroupNum = 40;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 39);
                }
            } else if (OS::__toupper(mapName[6]) == 'E') {
                if (MAP_NAME_IS(S_GREAT_EUPHRATES_005A600C, s_Great_Euphrates_005a600c)) {
                    *hardcodedMapDescriptionGroupNum = 144;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 143);
                }
            }
            break;
        case 'H':
            if (OS::__toupper(mapName[4]) == 'Y') {
                if (MAP_NAME_IS(S_HAPPY_LAND_005A6000, s_Happy_Land_005a6000)) {
                    *hardcodedMapDescriptionGroupNum = 30;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 29);
                }
            } else if (OS::__toupper(mapName[4]) == 'H') {
                if (MAP_NAME_IS(S_HEIGHT_ADVANTAGE_005A5FEC, s_Height_Advantage_005a5fec)) {
                    *hardcodedMapDescriptionGroupNum = 10;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 9);
                }
            } else if (OS::__toupper(mapName[4]) == 32) {
                if (MAP_NAME_IS(S_HELL_ON_THE_HILL_005A5FD8, s_Hell_On_The_Hill_005a5fd8)) {
                    *hardcodedMapDescriptionGroupNum = 74;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 73);
                }
            } else if (OS::__toupper(mapName[4]) == 'T') {
                if (MAP_NAME_IS(S_HILLTOP_HIDEOUT_005A5FC8, s_Hilltop_Hideout_005a5fc8)) {
                    *hardcodedMapDescriptionGroupNum = 72;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 71);
                }
            } else if (OS::__toupper(mapName[4]) == 'S') {
                if (OS::__toupper(mapName[6]) == 'R') {
                    if (MAP_NAME_IS(S_HALYS_RIVER_005A5FBC, s_Halys_River_005a5fbc)) {
                        *hardcodedMapDescriptionGroupNum = 146;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 145);
                    }
                } else if (OS::__toupper(mapName[6]) == 'O') {
                    if (MAP_NAME_IS(S_HILLS_OF_ANTIOCH_005A5FA8, s_Hills_of_Antioch_005a5fa8)) {
                        *hardcodedMapDescriptionGroupNum = 150;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 149);
                    }
                }
            } else if (OS::__toupper(mapName[4]) == 'E') {
                if (MAP_NAME_IS(S_HIDDEN_CRATER_005A5F98, s_Hidden_Crater_005a5f98)) {
                    *hardcodedMapDescriptionGroupNum = 148;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 147);
                }
            }
            break;
        case 'I':
            if (OS::__toupper(mapName[3]) == 'H') {
                if (MAP_NAME_IS(S_INCHES_APART_005A5F88, s_Inches_Apart_005a5f88)) {
                    *hardcodedMapDescriptionGroupNum = 54;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 53);
                }
            } else if (OS::__toupper(mapName[3]) == 'A') {
                if (MAP_NAME_IS(S_ISLAND_HOPPIN_005A5F78, s_Island_Hoppin_005a5f78)) {
                    *hardcodedMapDescriptionGroupNum = 38;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 37);
                }
            } else if (OS::__toupper(mapName[4]) == 'A') {
                if (MAP_NAME_IS(S_ITS_A_JUNGLE_OUT_THERE_005A5F60, s_Its_a_jungle_out_there_005a5f60)) {
                    *hardcodedMapDescriptionGroupNum = 70;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 69);
                }
            } else if (OS::__toupper(mapName[7]) == 'C') {
                if (MAP_NAME_IS(S_IN_THE_CANYONS_005A5F50, s_In_The_canyons_005a5f50)) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 97);
                }
            } else if (OS::__toupper(mapName[3]) == 'T') {
                if (MAP_NAME_IS(S_IN_THE_SHADOW_005A5F40, s_In_The_Shadow_005a5f40)) {
                    *hardcodedMapDescriptionGroupNum = 114;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 113);
                }
            } else if (OS::__toupper(mapName[4]) == 'J') {
                if (MAP_NAME_IS(S_ITS_JUST_NOT_FAIR_005A5F2C, s_Its_just_not_fair_005a5f2c)) {
                    *hardcodedMapDescriptionGroupNum = 122;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 121);
                }
            }
            break;
        case 'L':
            if (OS::__toupper(mapName[6]) == 'H') {
                if (MAP_NAME_IS(S_LOVE_THY_NEIGHBOUR_005A5F18, s_Love_Thy_Neighbour_005a5f18)) {
                    *hardcodedMapDescriptionGroupNum = 58;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 57);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_LARGE_BARREN_DESERT_005A5F04, s_Large_Barren_Desert_005a5f04)) {
                    *hardcodedMapDescriptionGroupNum = 100;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 99);
                }
            } else if (OS::__toupper(mapName[6]) == 'I') {
                if (MAP_NAME_IS(S_LARGE_ISLAND_005A5EF4, s_Large_Island_005a5ef4)) {
                    *hardcodedMapDescriptionGroupNum = 102;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 101);
                }
            } else if (OS::__toupper(mapName[6]) == 'F') {
                if (MAP_NAME_IS(S_LAND_OF_THE_CACTUS_005A5EE0, s_Land_of_the_Cactus_005a5ee0)) {
                    *hardcodedMapDescriptionGroupNum = 120;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 119);
                }
            } else if (OS::__toupper(mapName[6]) == 'M') {
                if (MAP_NAME_IS(S_LACUS_MAGNUS_005A5ED0, s_Lacus_Magnus_005a5ed0)) {
                    *hardcodedMapDescriptionGroupNum = 152;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 151);
                }
            } else if (OS::__toupper(mapName[6]) == 'O') {
                if (MAP_NAME_IS(S_LAKES_OF_KONYA_005A5EC0, s_Lakes_of_Konya_005a5ec0)) {
                    *hardcodedMapDescriptionGroupNum = 154;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 153);
                }
            } else if (OS::__toupper(mapName[6]) == 'A') {
                if (MAP_NAME_IS(S_LAKE_QADDAS_005A5EB4, s_Lake_Qaddas_005a5eb4)) {
                    *hardcodedMapDescriptionGroupNum = 156;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 155);
                }
            } else if (OS::__toupper(mapName[6]) == 32) {
                if (MAP_NAME_IS(S_LITANI_AND_JORDAN_005A5EA0, s_Litani_and_Jordan_005a5ea0)) {
                    *hardcodedMapDescriptionGroupNum = 158;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 157);
                }
            }
            break;
        case 'N':
            if (OS::__toupper(mapName[2]) == 32) {
                if (MAP_NAME_IS(S_NO_ESCAPE_005A5E94, s_No_Escape_005a5e94)) {
                    *hardcodedMapDescriptionGroupNum = 34;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 33);
                }
            } else if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_NORTH_VS_SOUTH_005A5E84, s_North_vs_South_005a5e84)) {
                    *hardcodedMapDescriptionGroupNum = 42;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 41);
                }
            }
            break;
        case 'M':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (MAP_NAME_IS(S_MARSHY_MAYHEM_005A5E74, s_Marshy_Mayhem_005a5e74)) {
                    *hardcodedMapDescriptionGroupNum = 66;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 65);
                }
            } else if (OS::__toupper(mapName[2]) == 'L') {
                if (MAP_NAME_IS(S_MELOS_005A5E6C, s_Melos_005a5e6c)) {
                    *hardcodedMapDescriptionGroupNum = 160;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 159);
                }
            }
            break;
        case 'O':
            if (OS::__toupper(mapName[6]) == 'S') {
                if (MAP_NAME_IS(S_OASIS_STRUGGLE_005A5E5C, s_Oasis_Struggle_005a5e5c)) {
                    *hardcodedMapDescriptionGroupNum = 4;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 3);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_OASIS_BY_THE_SEA_005A5E48, s_Oasis_by_the_Sea_005a5e48)) {
                    *hardcodedMapDescriptionGroupNum = 108;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 107);
                }
            }
            break;
        case 'P':
            if (OS::__toupper(mapName[3]) == 'G') {
                if (MAP_NAME_IS(S_PIGGY_IN_THE_MIDDLE_005A5E34, s_Piggy_in_the_middle_005a5e34)) {
                    *hardcodedMapDescriptionGroupNum = 24;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 23);
                }
            } else if (OS::__toupper(mapName[3]) == 32) {
                if (MAP_NAME_IS(S_PIG_IN_A_POKE_005A5E24, s_Pig_in_a_Poke_005a5e24)) {
                    *hardcodedMapDescriptionGroupNum = 162;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 161);
                }
            } else if (OS::__toupper(mapName[3]) == 'V') {
                if (MAP_NAME_IS(S_PROVINCE_OF_BODRUM_005A5E10, s_Province_of_Bodrum_005a5e10)) {
                    *hardcodedMapDescriptionGroupNum = 164;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 163);
                }
            }
            break;
        case 'R':
            if (OS::__toupper(mapName[6]) == 'I') {
                if (MAP_NAME_IS(S_RIVERSIDE_RAMPAGE_005A5DFC, s_Riverside_Rampage_005a5dfc)) {
                    *hardcodedMapDescriptionGroupNum = 68;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 67);
                }
            } else if (OS::__toupper(mapName[6]) == 'O') {
                if (MAP_NAME_IS(S_ROCKY_OASIS_005A5DF0, s_Rocky_Oasis_005a5df0)) {
                    *hardcodedMapDescriptionGroupNum = 104;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 103);
                }
            } else if (OS::__toupper(mapName[6]) == 'E') {
                if (MAP_NAME_IS(S_REED_SEA_005A5DE4, s_Reed_Sea_005a5de4)) {
                    *hardcodedMapDescriptionGroupNum = 166;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 165);
                }
            } else if (OS::__toupper(mapName[6]) == 32) {
                if (MAP_NAME_IS(S_REGION_OF_CORINTH_005A5DD0, s_Region_of_Corinth_005a5dd0)) {
                    *hardcodedMapDescriptionGroupNum = 168;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 167);
                }
            } else if (OS::__toupper(mapName[6]) == 'A') {
                if (MAP_NAME_IS(S_ROCK_FACE_005A5DC4, s_Rock_Face_005a5dc4)) {
                    *hardcodedMapDescriptionGroupNum = 170;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 169);
                }
            }
            break;
        case 'S':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (MAP_NAME_IS(S_SLEEPING_WITH_THE_ENEMY_005A5DAC, s_Sleeping_With_The_Enemy_005a5dac)) {
                    *hardcodedMapDescriptionGroupNum = 56;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 55);
                }
            } else if (OS::__toupper(mapName[1]) == 'T') {
                if (MAP_NAME_IS(S_STRATI_005A5DA4, s_Strati_005a5da4)) {
                    *hardcodedMapDescriptionGroupNum = 172;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 171);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (MAP_NAME_IS(S_SMALL_BARREN_DESERT_005A5D90, s_Small_Barren_Desert_005a5d90)) {
                    *hardcodedMapDescriptionGroupNum = 82;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 81);
                }
            } else if (OS::__toupper(mapName[6]) == 'I') {
                if (MAP_NAME_IS(S_SMALL_ISLAND_005A5D80, s_Small_Island_005a5d80)) {
                    *hardcodedMapDescriptionGroupNum = 106;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 105);
                }
            }
            break;
        case 'T':
            if (OS::__toupper(mapName[1]) == 'Y') {
                if (MAP_NAME_IS(S_TYRE_005A5D78, s_Tyre_005a5d78)) {
                    *hardcodedMapDescriptionGroupNum = 92;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 91);
                }
            } else {
                switch (OS::__toupper(mapName[4])) {
                case 'O':
                    if (OS::__toupper(mapName[5]) == 'L') {
                        if (MAP_NAME_IS(S_TRIPOLI_005A5D70, s_Tripoli_005a5d70)) {
                            *hardcodedMapDescriptionGroupNum = 90;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 89);
                        }
                    } else if (OS::__toupper(mapName[5]) == 'S') {
                        if (MAP_NAME_IS(S_THASOS_005A5D68, s_Thasos_005a5d68)) {
                            *hardcodedMapDescriptionGroupNum = 174;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 173);
                        }
                    }
                    break;
                case 'V':
                    if (OS::__toupper(mapName[5]) == 'A') {
                        if (MAP_NAME_IS(S_THE_VALLEY_005A5D5C, s_The_Valley_005a5d5c)) {
                            *hardcodedMapDescriptionGroupNum = 78;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 77);
                        }
                    }
                    break;
                case 'B':
                    if (OS::__toupper(mapName[5]) == 'U') {
                        if (MAP_NAME_IS(S_THE_BULLS_EYE_005A5D4C, s_The_Bulls_Eye_005a5d4c)) {
                            *hardcodedMapDescriptionGroupNum = 22;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 21);
                        }
                    }
                    break;
                case 'C':
                    if (OS::__toupper(mapName[1]) == 'O') {
                        if (MAP_NAME_IS(S_TOO_CLOSE_FOR_COMFORT_005A5D34, s_Too_Close_For_Comfort_005a5d34)) {
                            *hardcodedMapDescriptionGroupNum = 6;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 5);
                        }
                    }
                    break;
                case 'E':
                    if (OS::__toupper(mapName[1]) == 'A') {
                        if (MAP_NAME_IS(S_TARGET_ZONE_005A5D28, s_Target_Zone_005a5d28)) {
                            *hardcodedMapDescriptionGroupNum = 16;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 15);
                        }
                    } else if (OS::__toupper(mapName[1]) == 'R') {
                        if (MAP_NAME_IS(S_TRAPESAC_ISLAND_005A5D18, s_Trapesac_Island_005a5d18)) {
                            *hardcodedMapDescriptionGroupNum = 178;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 177);
                        }
                    }
                    break;
                case 'F':
                    if (OS::__toupper(mapName[7]) == 'D') {
                        if (MAP_NAME_IS(S_THE_FORD_ACROSS_THE_RIVER_005A5CFC, s_The_ford_across_the_river_005a5cfc)) {
                            *hardcodedMapDescriptionGroupNum = 8;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 7);
                        }
                    } else if (OS::__toupper(mapName[7]) == 'E') {
                        if (MAP_NAME_IS(S_THE_FOREST_OASIS_005A5CE8, s_The_Forest_Oasis_005a5ce8)) {
                            *hardcodedMapDescriptionGroupNum = 52;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 51);
                        }
                    }
                    break;
                case 'G':
                    if (OS::__toupper(mapName[5]) == 'R') {
                        if (MAP_NAME_IS(S_THE_GREAT_LAKE_005A5CD8, s_The_Great_lake_005a5cd8)) {
                            *hardcodedMapDescriptionGroupNum = 26;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 25);
                        }
                    } else if (OS::__toupper(mapName[5]) == 'U') {
                        if (MAP_NAME_IS(S_THE_GUARDIANS_005A5CC8, s_The_Guardians_005a5cc8)) {
                            *hardcodedMapDescriptionGroupNum = 48;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 47);
                        }
                    }
                    break;
                case 'K':
                    if (OS::__toupper(mapName[5]) == 'I') {
                        if (MAP_NAME_IS(S_THE_KILLING_PLAINS_005A5CB4, s_The_Killing_Plains_005a5cb4)) {
                            *hardcodedMapDescriptionGroupNum = 36;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 35);
                        }
                    }
                    break;
                case 'L':
                    if (OS::__toupper(mapName[5]) == 'A') {
                        if (MAP_NAME_IS(S_THE_LAST_STAND_005A5CA4, s_The_Last_Stand_005a5ca4)) {
                            *hardcodedMapDescriptionGroupNum = 50;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 49);
                        }
                    }
                    break;
                case 'R':
                    if (OS::__toupper(mapName[5]) == 'I') {
                        if (MAP_NAME_IS(S_THE_RIVER_005A5C98, s_The_River_005a5c98)) {
                            *hardcodedMapDescriptionGroupNum = 20;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 19);
                        }
                    }
                    break;
                case 'T':
                    if (OS::__toupper(mapName[5]) == 'R') {
                        if (MAP_NAME_IS(S_THE_TRENCH_005A5C8C, s_The_Trench_005a5c8c)) {
                            *hardcodedMapDescriptionGroupNum = 60;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 59);
                        }
                    }
                    break;
                case 'W':
                    if (OS::__toupper(mapName[5]) == 'E') {
                        if (MAP_NAME_IS(S_THE_WET_LANDS_005A5C7C, s_The_Wet_Lands_005a5c7c)) {
                            *hardcodedMapDescriptionGroupNum = 76;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 75);
                        }
                    }
                    break;
                case 'D':
                    if (OS::__toupper(mapName[5]) == 'U') {
                        if (MAP_NAME_IS(S_THE_DUNES_005A5C70, s_The_Dunes_005a5c70)) {
                            *hardcodedMapDescriptionGroupNum = 118;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 117);
                        }
                    }
                    break;
                case 'S':
                    if (OS::__toupper(mapName[3]) == 'O') {
                        if (MAP_NAME_IS(S_TILOS_005A5C68, s_Tilos_005a5c68)) {
                            *hardcodedMapDescriptionGroupNum = 176;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 175);
                        }
                    }
                    break;
                case 'I':
                    if (OS::__toupper(mapName[5]) == 'N') {
                        if (MAP_NAME_IS(S_TWO_IN_A_BED_005A5C58, s_Two_in_a_bed_005a5c58)) {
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
                if (MAP_NAME_IS(S_UPWARDS_ALLIANCE_005A5C44, s_Upwards_Alliance_005a5c44)) {
                    *hardcodedMapDescriptionGroupNum = 44;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 43);
                }
            }
            break;
        case 'W':
            if (OS::__toupper(mapName[2]) == 'S') {
                if (MAP_NAME_IS(S_WEST_COAST_005A5C38, s_West_Coast_005a5c38)) {
                    *hardcodedMapDescriptionGroupNum = 46;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 45);
                }
            } else if (OS::__toupper(mapName[2]) == 'T') {
                if (MAP_NAME_IS(S_WATERING_HOLES_005A5C28, s_Watering_Holes_005a5c28)) {
                    *hardcodedMapDescriptionGroupNum = 116;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 115);
                }
            } else if (OS::__toupper(mapName[2]) == 'L') {
                if (MAP_NAME_IS(S_WALL_OF_IRON_005A5C18, s_Wall_of_Iron_005a5c18)) {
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
                if (MAP_NAME_IS(S_BEST_FRIENDS_005A5C08, s_Best_Friends_005a5c08)) {
                    *hardcodedMapDescriptionGroupNum = 94;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 93);
                }
            } else if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_BIRD_IN_FLIGHT_005A5BF8, s_Bird_In_Flight_005a5bf8)) {
                    *hardcodedMapDescriptionGroupNum = 83;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 82);
                }
            }
            break;
        case 'C':
            if (OS::__toupper(mapName[1]) == 'O') {
                if (MAP_NAME_IS(S_COASTAL_TRAP_005A5BE8, s_Coastal_Trap_005a5be8)) {
                    *hardcodedMapDescriptionGroupNum = 88;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 87);
                }
            } else if (OS::__toupper(mapName[1]) == 'R') {
                if (MAP_NAME_IS(S_CROSSROADS_005A5BDC, s_Crossroads_005a5bdc)) {
                    *hardcodedMapDescriptionGroupNum = 100;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 99);
                }
            }
            break;
        case 'D':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_DIVIDED_005A5BD4, s_Divided_005a5bd4)) {
                    *hardcodedMapDescriptionGroupNum = 96;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 95);
                }
            }
            break;
        case 'E':
            if (OS::__toupper(mapName[1]) == 'N') {
                if (MAP_NAME_IS(S_ENCLOSURE_005A5BC8, s_Enclosure_005a5bc8)) {
                    *hardcodedMapDescriptionGroupNum = 91;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 90);
                }
            }
            break;
        case 'F':
            if (OS::__toupper(mapName[1]) == 'U') {
                if (MAP_NAME_IS(S_FURY_BAY_005A5BBC, s_Fury_Bay_005a5bbc)) {
                    *hardcodedMapDescriptionGroupNum = 84;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 83);
                }
            }
            break;
        case 'J':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (MAP_NAME_IS(S_JEALOUS_NEIGHBOURS_005A5BA8, s_Jealous_Neighbours_005a5ba8)) {
                    *hardcodedMapDescriptionGroupNum = 97;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 96);
                }
            }
            break;
        case 'L':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_LIONHEART_005A5B9C, s_Lionheart_005a5b9c)) {
                    *hardcodedMapDescriptionGroupNum = 99;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 98);
                }
            } else if (OS::__toupper(mapName[1]) == 'O') {
                if (MAP_NAME_IS(S_LOOK_OUT_005A5B90, s_Look_Out_005a5b90)) {
                    *hardcodedMapDescriptionGroupNum = 82;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 81);
                }
            }
            break;
        case 'M':
            switch (OS::__toupper(mapName[3])) {
            case 'D':
                if (OS::__toupper(mapName[4]) == 'I') {
                    if (MAP_NAME_IS(S_MP_DIVIDED_005A5B84, s_MP_Divided_005a5b84)) {
                        *hardcodedMapDescriptionGroupNum = 102;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 101);
                    }
                } else if (OS::__toupper(mapName[4]) == 'O') {
                    if (MAP_NAME_IS(S_MP_DOWNHILL_SCRUM_005A5B70, s_MP_Downhill_Scrum_005a5b70)) {
                        *hardcodedMapDescriptionGroupNum = 103;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 102);
                    }
                }
                break;
            case 'N':
                if (OS::__toupper(mapName[6]) == 'M') {
                    if (MAP_NAME_IS(S_MP_NO_MANS_LAND_005A5B60, s_MP_No_Mans_Land_005a5b60)) {
                        *hardcodedMapDescriptionGroupNum = 104;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 103);
                    }
                } else if (OS::__toupper(mapName[6]) == 'W') {
                    if (MAP_NAME_IS(S_MP_NO_WHERE_TO_HIDE_005A5B4C, s_MP_No_Where_to_Hide_005a5b4c)) {
                        *hardcodedMapDescriptionGroupNum = 105;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 104);
                    }
                }
                break;
            case 'S':
                if (OS::__toupper(mapName[4]) == 'L') {
                    if (MAP_NAME_IS(S_MP_SLOPES_OF_DOOM_005A5B38, s_MP_Slopes_of_Doom_005a5b38)) {
                        *hardcodedMapDescriptionGroupNum = 106;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 105);
                    }
                } else if (OS::__toupper(mapName[4]) == 'N') {
                    if (MAP_NAME_IS(S_MP_SNAKE_RIVER_005A5B28, s_MP_Snake_River_005a5b28)) {
                        *hardcodedMapDescriptionGroupNum = 107;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 106);
                    }
                } else if (OS::__toupper(mapName[4]) == 'U') {
                    if (MAP_NAME_IS(S_MP_SURROUNDED_005A5B18, s_MP_Surrounded_005a5b18)) {
                        *hardcodedMapDescriptionGroupNum = 108;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 107);
                    }
                }
                break;
            case 'T':
                if (OS::__toupper(mapName[4]) == 'H') {
                    if (MAP_NAME_IS(S_MP_THE_ROCKY_DIVIDE_005A5B04, s_MP_The_Rocky_Divide_005a5b04)) {
                        *hardcodedMapDescriptionGroupNum = 109;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 108);
                    }
                } else if (OS::__toupper(mapName[4]) == 'W') {
                    if (MAP_NAME_IS(S_MP_TWO_FALLS_005A5AF4, s_MP_Two_Falls_005a5af4)) {
                        *hardcodedMapDescriptionGroupNum = 110;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 109);
                    }
                }
                break;
            case 'V':
                if (OS::__toupper(mapName[4]) == 'A') {
                    if (MAP_NAME_IS(S_MP_VALLEY_OF_THE_LORDS_005A5ADC, s_MP_Valley_of_the_Lords_005a5adc)) {
                        *hardcodedMapDescriptionGroupNum = 111;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 110);
                    }
                }
                break;
            }
            break;
        case 'P':
            if (OS::__toupper(mapName[1]) == 'H') {
                if (MAP_NAME_IS(S_PHOENIX_005A5AD4, s_Phoenix_005a5ad4)) {
                    *hardcodedMapDescriptionGroupNum = 87;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 86);
                }
            }
            break;
        case 'R':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_RIVERS_FORK_005A5AC8, s_Rivers_Fork_005a5ac8)) {
                    *hardcodedMapDescriptionGroupNum = 90;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 89);
                }
            }
            break;
        case 'S':
            if (OS::__toupper(mapName[1]) == 'N') {
                if (MAP_NAME_IS(S_SNAKE_RIVER_005A5ABC, s_Snake_River_005a5abc)) {
                    *hardcodedMapDescriptionGroupNum = 85;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 84);
                }
            } else if (OS::__toupper(mapName[1]) == 'P') {
                if (MAP_NAME_IS(S_SPIDER_ISLAND_005A5AAC, s_Spider_Island_005a5aac)) {
                    *hardcodedMapDescriptionGroupNum = 95;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 94);
                }
            } else if (OS::__toupper(mapName[1]) == 'W') {
                if (MAP_NAME_IS(S_SWAMPY_ISLAND_005A5A9C, s_Swampy_Island_005a5a9c)) {
                    *hardcodedMapDescriptionGroupNum = 86;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 85);
                }
            }
            break;
        case 'T':
            if (OS::__toupper(mapName[4]) == 'H') {
                if (MAP_NAME_IS(S_THE_HOST_005A5A90, s_The_Host_005a5a90)) {
                    *hardcodedMapDescriptionGroupNum = 93;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 92);
                }
            } else if (OS::__toupper(mapName[4]) == 'E') {
                if (MAP_NAME_IS(S_THREE_LITTLE_PIGS_005A5A7C, s_Three_Little_Pigs_005a5a7c)) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 97);
                }
            }
            break;
        case 'U':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (MAP_NAME_IS(S_ULTIMATE_VICTORY_005A5A68, s_Ultimate_Victory_005a5a68)) {
                    *hardcodedMapDescriptionGroupNum = 101;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 100);
                }
            }
            break;
        case 'W':
            if (OS::__toupper(mapName[1]) == 'A') {
                if (MAP_NAME_IS(S_WAZIRS_FORTRESS_005A5A58, s_Wazirs_Fortress_005a5a58)) {
                    *hardcodedMapDescriptionGroupNum = 89;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 88);
                }
            } else if (OS::__toupper(mapName[1]) == 'I') {
                if (MAP_NAME_IS(S_WIDE_OPEN_PLAIN_005A5A48, s_Wide_Open_Plain_005a5a48)) {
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
