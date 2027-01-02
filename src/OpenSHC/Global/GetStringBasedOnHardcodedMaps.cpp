#include "../Global.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Global {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046D390
    TCHAR* __cdecl GetStringBasedOnHardcodedMaps(TCHAR* mapName, int* hardcodedMapDescriptionGroupNum)
    {
        *hardcodedMapDescriptionGroupNum = 0;
        switch (OS::__toupper(mapName[0])) {
        case 'A':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_A_RESOURCEFUL_DIVIDE_005A61AC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 2;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 1);
                }
            } else if (OS::__toupper(mapName[4]) == 'W') {
                if (_tcsicmp(mapName, TEXT(S_A_NEW_LAND_005A61A0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 112;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 111);
                }
            } else if (OS::__toupper(mapName[2]) == 'F') {
                if (_tcsicmp(mapName, TEXT(S_A_FRIEND_INDEED_005A6190)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 62;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 61);
                }
            } else if (OS::__toupper(mapName[2]) == 'T') {
                if (_tcsicmp(mapName, TEXT(S_ANTIOCH_005A6188)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 88;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 87);
                }
            } else if (OS::__toupper(mapName[3]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_A_MIGHTY_OASIS_005A6178)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 94;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 93);
                }
            } else if (OS::__toupper(mapName[3]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_ARMENIA_005A6170)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 84;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 83);
                }
            } else if (OS::__toupper(mapName[4]) == 'N') {
                if (_tcsicmp(mapName, TEXT(S_ARNON_RIVER_005A6164)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 124;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 123);
                }
            }
            break;
        case 'B':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_BORDER_PATROL_005A6154)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 80;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 79);
                }
            } else if (OS::__toupper(mapName[2]) == 'W') {
                if (_tcsicmp(mapName, TEXT(S_BOW_RIDGE_005A6148)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 12;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 11);
                }
            } else if (OS::__toupper(mapName[2]) == 'O') {
                if (_tcsicmp(mapName, TEXT(S_BROKEN_DUNE_005A613C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 126;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 125);
                }
            }
            break;
        case 'C':
            if (OS::__toupper(mapName[5]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_CENTRE_OF_THE_OASIS_005A6128)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 14;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 13);
                }
            } else if (OS::__toupper(mapName[5]) == 32) {
                if (OS::__toupper(mapName[6]) == 'E') {
                    if (_tcsicmp(mapName, TEXT(S_CLOSE_ENCOUNTERS_005A6114)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 32;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 31);
                    }
                } else if (OS::__toupper(mapName[6]) == 'P') {
                    if (_tcsicmp(mapName, TEXT(S_CRETE_PENINSULA_005A6104)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 134;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 133);
                    }
                }
            } else if (OS::__toupper(mapName[5]) == 'S') {
                if (_tcsicmp(mapName, TEXT(S_CACTUS_VALLEY_005A60F4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 96;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 95);
                }
            } else if (OS::__toupper(mapName[5]) == 'N') {
                if (_tcsicmp(mapName, TEXT(S_CANYONS_005A60EC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 97);
                }
            } else if (OS::__toupper(mapName[5]) == 'D') {
                if (OS::__toupper(mapName[7]) == 'R') {
                    if (_tcsicmp(mapName, TEXT(S_CRUSADER_DEMO_005A60DC)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 110;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 109);
                    }
                } else if (OS::__toupper(mapName[7]) == 'S') {
                    if (_tcsicmp(mapName, TEXT(S_CYCLADES_005A60D0)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 136;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 135);
                    }
                }
            } else if (OS::__toupper(mapName[5]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_CAESAREA_SWAMPLAND_005A60BC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 128;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 127);
                }
            } else if (OS::__toupper(mapName[5]) == 'U') {
                if (_tcsicmp(mapName, TEXT(S_COCONUT_TWIST_005A60AC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 130;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 129);
                }
            } else if (OS::__toupper(mapName[5]) == 'Y') {
                if (_tcsicmp(mapName, TEXT(S_CRAGGY_CLIFFS_005A609C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 132;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 131);
                }
            }
            break;
        case 'D':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_DESERT_ISLAND_BLUES_005A6088)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 18;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 17);
                }
            } else if (OS::__toupper(mapName[1]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_DRAWN_AND_QUARTERED_005A6074)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 138;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 137);
                }
            } else if (OS::__toupper(mapName[1]) == 'U') {
                if (_tcsicmp(mapName, TEXT(S_DUNES_OF_NICAEA_005A6064)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 140;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 139);
                }
            }
            break;
        case 'E':
            if (OS::__toupper(mapName[1]) == 'M') {
                if (_tcsicmp(mapName, TEXT(S_EMPTY_HANDED_005A6054)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 64;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 63);
                }
            } else if (OS::__toupper(mapName[1]) == 'D') {
                if (_tcsicmp(mapName, TEXT(S_EDESSA_005A604C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 86;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 85);
                }
            }
            break;
        case 'F':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (_tcsicmp(mapName, TEXT(S_FLOOD_PLAINS_OF_JORDAN_005A6034)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 142;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 141);
                }
            }
            break;
        case 'G':
            if (OS::__toupper(mapName[6]) == 'B') {
                if (_tcsicmp(mapName, TEXT(S_GREEN_BELT_005A6028)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 28;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 27);
                }
            } else if (OS::__toupper(mapName[6]) == 'H') {
                if (_tcsicmp(mapName, TEXT(S_GREEN_HAVEN_005A601C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 40;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 39);
                }
            } else if (OS::__toupper(mapName[6]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_GREAT_EUPHRATES_005A600C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 144;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 143);
                }
            }
            break;
        case 'H':
            if (OS::__toupper(mapName[4]) == 'Y') {
                if (_tcsicmp(mapName, TEXT(S_HAPPY_LAND_005A6000)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 30;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 29);
                }
            } else if (OS::__toupper(mapName[4]) == 'H') {
                if (_tcsicmp(mapName, TEXT(S_HEIGHT_ADVANTAGE_005A5FEC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 10;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 9);
                }
            } else if (OS::__toupper(mapName[4]) == 32) {
                if (_tcsicmp(mapName, TEXT(S_HELL_ON_THE_HILL_005A5FD8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 74;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 73);
                }
            } else if (OS::__toupper(mapName[4]) == 'T') {
                if (_tcsicmp(mapName, TEXT(S_HILLTOP_HIDEOUT_005A5FC8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 72;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 71);
                }
            } else if (OS::__toupper(mapName[4]) == 'S') {
                if (OS::__toupper(mapName[6]) == 'R') {
                    if (_tcsicmp(mapName, TEXT(S_HALYS_RIVER_005A5FBC)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 146;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 145);
                    }
                } else if (OS::__toupper(mapName[6]) == 'O') {
                    if (_tcsicmp(mapName, TEXT(S_HILLS_OF_ANTIOCH_005A5FA8)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 150;
                        DAT_GameCore.mapDescUseStringTable = 1;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 149);
                    }
                }
            } else if (OS::__toupper(mapName[4]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_HIDDEN_CRATER_005A5F98)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 148;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 147);
                }
            }
            break;
        case 'I':
            if (OS::__toupper(mapName[3]) == 'H') {
                if (_tcsicmp(mapName, TEXT(S_INCHES_APART_005A5F88)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 54;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 53);
                }
            } else if (OS::__toupper(mapName[3]) == 'A') {
                if (_tcsicmp(mapName, TEXT(S_ISLAND_HOPPIN_005A5F78)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 38;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 37);
                }
            } else if (OS::__toupper(mapName[4]) == 'A') {
                if (_tcsicmp(mapName, TEXT(S_ITS_A_JUNGLE_OUT_THERE_005A5F60)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 70;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 69);
                }
            } else if (OS::__toupper(mapName[7]) == 'C') {
                if (_tcsicmp(mapName, TEXT(S_IN_THE_CANYONS_005A5F50)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 97);
                }
            } else if (OS::__toupper(mapName[3]) == 'T') {
                if (_tcsicmp(mapName, TEXT(S_IN_THE_SHADOW_005A5F40)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 114;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 113);
                }
            } else if (OS::__toupper(mapName[4]) == 'J') {
                if (_tcsicmp(mapName, TEXT(S_ITS_JUST_NOT_FAIR_005A5F2C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 122;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 121);
                }
            }
            break;
        case 'L':
            if (OS::__toupper(mapName[6]) == 'H') {
                if (_tcsicmp(mapName, TEXT(S_LOVE_THY_NEIGHBOUR_005A5F18)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 58;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 57);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (_tcsicmp(mapName, TEXT(S_LARGE_BARREN_DESERT_005A5F04)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 100;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 99);
                }
            } else if (OS::__toupper(mapName[6]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_LARGE_ISLAND_005A5EF4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 102;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 101);
                }
            } else if (OS::__toupper(mapName[6]) == 'F') {
                if (_tcsicmp(mapName, TEXT(S_LAND_OF_THE_CACTUS_005A5EE0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 120;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 119);
                }
            } else if (OS::__toupper(mapName[6]) == 'M') {
                if (_tcsicmp(mapName, TEXT(S_LACUS_MAGNUS_005A5ED0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 152;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 151);
                }
            } else if (OS::__toupper(mapName[6]) == 'O') {
                if (_tcsicmp(mapName, TEXT(S_LAKES_OF_KONYA_005A5EC0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 154;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 153);
                }
            } else if (OS::__toupper(mapName[6]) == 'A') {
                if (_tcsicmp(mapName, TEXT(S_LAKE_QADDAS_005A5EB4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 156;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 155);
                }
            } else if (OS::__toupper(mapName[6]) == 32) {
                if (_tcsicmp(mapName, TEXT(S_LITANI_AND_JORDAN_005A5EA0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 158;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 157);
                }
            }
            break;
        case 'N':
            if (OS::__toupper(mapName[2]) == 32) {
                if (_tcsicmp(mapName, TEXT(S_NO_ESCAPE_005A5E94)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 34;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 33);
                }
            } else if (OS::__toupper(mapName[2]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_NORTH_VS_SOUTH_005A5E84)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 42;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 41);
                }
            }
            break;
        case 'M':
            if (OS::__toupper(mapName[2]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_MARSHY_MAYHEM_005A5E74)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 66;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 65);
                }
            } else if (OS::__toupper(mapName[2]) == 'L') {
                if (_tcsicmp(mapName, TEXT(S_MELOS_005A5E6C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 160;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 159);
                }
            }
            break;
        case 'O':
            if (OS::__toupper(mapName[6]) == 'S') {
                if (_tcsicmp(mapName, TEXT(S_OASIS_STRUGGLE_005A5E5C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 4;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 3);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (_tcsicmp(mapName, TEXT(S_OASIS_BY_THE_SEA_005A5E48)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 108;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 107);
                }
            }
            break;
        case 'P':
            if (OS::__toupper(mapName[3]) == 'G') {
                if (_tcsicmp(mapName, TEXT(S_PIGGY_IN_THE_MIDDLE_005A5E34)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 24;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 23);
                }
            } else if (OS::__toupper(mapName[3]) == 32) {
                if (_tcsicmp(mapName, TEXT(S_PIG_IN_A_POKE_005A5E24)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 162;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 161);
                }
            } else if (OS::__toupper(mapName[3]) == 'V') {
                if (_tcsicmp(mapName, TEXT(S_PROVINCE_OF_BODRUM_005A5E10)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 164;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 163);
                }
            }
            break;
        case 'R':
            if (OS::__toupper(mapName[6]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_RIVERSIDE_RAMPAGE_005A5DFC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 68;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 67);
                }
            } else if (OS::__toupper(mapName[6]) == 'O') {
                if (_tcsicmp(mapName, TEXT(S_ROCKY_OASIS_005A5DF0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 104;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 103);
                }
            } else if (OS::__toupper(mapName[6]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_REED_SEA_005A5DE4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 166;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 165);
                }
            } else if (OS::__toupper(mapName[6]) == 32) {
                if (_tcsicmp(mapName, TEXT(S_REGION_OF_CORINTH_005A5DD0)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 168;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 167);
                }
            } else if (OS::__toupper(mapName[6]) == 'A') {
                if (_tcsicmp(mapName, TEXT(S_ROCK_FACE_005A5DC4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 170;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 169);
                }
            }
            break;
        case 'S':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (_tcsicmp(mapName, TEXT(S_SLEEPING_WITH_THE_ENEMY_005A5DAC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 56;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 55);
                }
            } else if (OS::__toupper(mapName[1]) == 'T') {
                if (_tcsicmp(mapName, TEXT(S_STRATI_005A5DA4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 172;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 171);
                }
            } else if (OS::__toupper(mapName[6]) == 'B') {
                if (_tcsicmp(mapName, TEXT(S_SMALL_BARREN_DESERT_005A5D90)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 82;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 81);
                }
            } else if (OS::__toupper(mapName[6]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_SMALL_ISLAND_005A5D80)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 106;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 105);
                }
            }
            break;
        case 'T':
            if (OS::__toupper(mapName[1]) == 'Y') {
                if (_tcsicmp(mapName, TEXT(S_TYRE_005A5D78)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 92;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 91);
                }
            } else {
                switch (OS::__toupper(mapName[4])) {
                case 'O':
                    if (OS::__toupper(mapName[5]) == 'L') {
                        if (_tcsicmp(mapName, TEXT(S_TRIPOLI_005A5D70)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 90;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 89);
                        }
                    } else if (OS::__toupper(mapName[5]) == 'S') {
                        if (_tcsicmp(mapName, TEXT(S_THASOS_005A5D68)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 174;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 173);
                        }
                    }
                    break;
                case 'V':
                    if (OS::__toupper(mapName[5]) == 'A') {
                        if (_tcsicmp(mapName, TEXT(S_THE_VALLEY_005A5D5C)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 78;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 77);
                        }
                    }
                    break;
                case 'B':
                    if (OS::__toupper(mapName[5]) == 'U') {
                        if (_tcsicmp(mapName, TEXT(S_THE_BULLS_EYE_005A5D4C)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 22;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 21);
                        }
                    }
                    break;
                case 'C':
                    if (OS::__toupper(mapName[1]) == 'O') {
                        if (_tcsicmp(mapName, TEXT(S_TOO_CLOSE_FOR_COMFORT_005A5D34)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 6;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 5);
                        }
                    }
                    break;
                case 'E':
                    if (OS::__toupper(mapName[1]) == 'A') {
                        if (_tcsicmp(mapName, TEXT(S_TARGET_ZONE_005A5D28)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 16;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 15);
                        }
                    } else if (OS::__toupper(mapName[1]) == 'R') {
                        if (_tcsicmp(mapName, TEXT(S_TRAPESAC_ISLAND_005A5D18)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 178;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 177);
                        }
                    }
                    break;
                case 'F':
                    if (OS::__toupper(mapName[7]) == 'D') {
                        if (_tcsicmp(mapName, TEXT(S_THE_FORD_ACROSS_THE_RIVER_005A5CFC)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 8;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 7);
                        }
                    } else if (OS::__toupper(mapName[7]) == 'E') {
                        if (_tcsicmp(mapName, TEXT(S_THE_FOREST_OASIS_005A5CE8)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 52;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 51);
                        }
                    }
                    break;
                case 'G':
                    if (OS::__toupper(mapName[5]) == 'R') {
                        if (_tcsicmp(mapName, TEXT(S_THE_GREAT_LAKE_005A5CD8)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 26;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 25);
                        }
                    } else if (OS::__toupper(mapName[5]) == 'U') {
                        if (_tcsicmp(mapName, TEXT(S_THE_GUARDIANS_005A5CC8)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 48;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 47);
                        }
                    }
                    break;
                case 'K':
                    if (OS::__toupper(mapName[5]) == 'I') {
                        if (_tcsicmp(mapName, TEXT(S_THE_KILLING_PLAINS_005A5CB4)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 36;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 35);
                        }
                    }
                    break;
                case 'L':
                    if (OS::__toupper(mapName[5]) == 'A') {
                        if (_tcsicmp(mapName, TEXT(S_THE_LAST_STAND_005A5CA4)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 50;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 49);
                        }
                    }
                    break;
                case 'R':
                    if (OS::__toupper(mapName[5]) == 'I') {
                        if (_tcsicmp(mapName, TEXT(S_THE_RIVER_005A5C98)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 20;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 19);
                        }
                    }
                    break;
                case 'T':
                    if (OS::__toupper(mapName[5]) == 'R') {
                        if (_tcsicmp(mapName, TEXT(S_THE_TRENCH_005A5C8C)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 60;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 59);
                        }
                    }
                    break;
                case 'W':
                    if (OS::__toupper(mapName[5]) == 'E') {
                        if (_tcsicmp(mapName, TEXT(S_THE_WET_LANDS_005A5C7C)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 76;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 75);
                        }
                    }
                    break;
                case 'D':
                    if (OS::__toupper(mapName[5]) == 'U') {
                        if (_tcsicmp(mapName, TEXT(S_THE_DUNES_005A5C70)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 118;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 117);
                        }
                    }
                    break;
                case 'S':
                    if (OS::__toupper(mapName[3]) == 'O') {
                        if (_tcsicmp(mapName, TEXT(S_TILOS_005A5C68)) == 0) {
                            *hardcodedMapDescriptionGroupNum = 176;
                            DAT_GameCore.mapDescUseStringTable = 1;
                            return DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                (DE::SHCDE::eTextSections)219, 175);
                        }
                    }
                    break;
                case 'I':
                    if (OS::__toupper(mapName[5]) == 'N') {
                        if (_tcsicmp(mapName, TEXT(S_TWO_IN_A_BED_005A5C58)) == 0) {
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
                if (_tcsicmp(mapName, TEXT(S_UPWARDS_ALLIANCE_005A5C44)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 44;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 43);
                }
            }
            break;
        case 'W':
            if (OS::__toupper(mapName[2]) == 'S') {
                if (_tcsicmp(mapName, TEXT(S_WEST_COAST_005A5C38)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 46;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 45);
                }
            } else if (OS::__toupper(mapName[2]) == 'T') {
                if (_tcsicmp(mapName, TEXT(S_WATERING_HOLES_005A5C28)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 116;
                    DAT_GameCore.mapDescUseStringTable = 1;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)219, 115);
                }
            } else if (OS::__toupper(mapName[2]) == 'L') {
                if (_tcsicmp(mapName, TEXT(S_WALL_OF_IRON_005A5C18)) == 0) {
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
                if (_tcsicmp(mapName, TEXT(S_BEST_FRIENDS_005A5C08)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 94;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 93);
                }
            } else if (OS::__toupper(mapName[1]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_BIRD_IN_FLIGHT_005A5BF8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 83;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 82);
                }
            }
            break;
        case 'C':
            if (OS::__toupper(mapName[1]) == 'O') {
                if (_tcsicmp(mapName, TEXT(S_COASTAL_TRAP_005A5BE8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 88;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 87);
                }
            } else if (OS::__toupper(mapName[1]) == 'R') {
                if (_tcsicmp(mapName, TEXT(S_CROSSROADS_005A5BDC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 100;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 99);
                }
            }
            break;
        case 'D':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_DIVIDED_005A5BD4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 96;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 95);
                }
            }
            break;
        case 'E':
            if (OS::__toupper(mapName[1]) == 'N') {
                if (_tcsicmp(mapName, TEXT(S_ENCLOSURE_005A5BC8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 91;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 90);
                }
            }
            break;
        case 'F':
            if (OS::__toupper(mapName[1]) == 'U') {
                if (_tcsicmp(mapName, TEXT(S_FURY_BAY_005A5BBC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 84;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 83);
                }
            }
            break;
        case 'J':
            if (OS::__toupper(mapName[1]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_JEALOUS_NEIGHBOURS_005A5BA8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 97;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 96);
                }
            }
            break;
        case 'L':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_LIONHEART_005A5B9C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 99;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 98);
                }
            } else if (OS::__toupper(mapName[1]) == 'O') {
                if (_tcsicmp(mapName, TEXT(S_LOOK_OUT_005A5B90)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 82;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 81);
                }
            }
            break;
        case 'M':
            switch (OS::__toupper(mapName[3])) {
            case 'D':
                if (OS::__toupper(mapName[4]) == 'I') {
                    if (_tcsicmp(mapName, TEXT(S_MP_DIVIDED_005A5B84)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 102;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 101);
                    }
                } else if (OS::__toupper(mapName[4]) == 'O') {
                    if (_tcsicmp(mapName, TEXT(S_MP_DOWNHILL_SCRUM_005A5B70)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 103;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 102);
                    }
                }
                break;
            case 'N':
                if (OS::__toupper(mapName[6]) == 'M') {
                    if (_tcsicmp(mapName, TEXT(S_MP_NO_MANS_LAND_005A5B60)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 104;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 103);
                    }
                } else if (OS::__toupper(mapName[6]) == 'W') {
                    if (_tcsicmp(mapName, TEXT(S_MP_NO_WHERE_TO_HIDE_005A5B4C)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 105;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 104);
                    }
                }
                break;
            case 'S':
                if (OS::__toupper(mapName[4]) == 'L') {
                    if (_tcsicmp(mapName, TEXT(S_MP_SLOPES_OF_DOOM_005A5B38)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 106;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 105);
                    }
                } else if (OS::__toupper(mapName[4]) == 'N') {
                    if (_tcsicmp(mapName, TEXT(S_MP_SNAKE_RIVER_005A5B28)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 107;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 106);
                    }
                } else if (OS::__toupper(mapName[4]) == 'U') {
                    if (_tcsicmp(mapName, TEXT(S_MP_SURROUNDED_005A5B18)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 108;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 107);
                    }
                }
                break;
            case 'T':
                if (OS::__toupper(mapName[4]) == 'H') {
                    if (_tcsicmp(mapName, TEXT(S_MP_THE_ROCKY_DIVIDE_005A5B04)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 109;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 108);
                    }
                } else if (OS::__toupper(mapName[4]) == 'W') {
                    if (_tcsicmp(mapName, TEXT(S_MP_TWO_FALLS_005A5AF4)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 110;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 109);
                    }
                }
                break;
            case 'V':
                if (OS::__toupper(mapName[4]) == 'A') {
                    if (_tcsicmp(mapName, TEXT(S_MP_VALLEY_OF_THE_LORDS_005A5ADC)) == 0) {
                        *hardcodedMapDescriptionGroupNum = 111;
                        return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 110);
                    }
                }
                break;
            }
            break;
        case 'P':
            if (OS::__toupper(mapName[1]) == 'H') {
                if (_tcsicmp(mapName, TEXT(S_PHOENIX_005A5AD4)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 87;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 86);
                }
            }
            break;
        case 'R':
            if (OS::__toupper(mapName[1]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_RIVERS_FORK_005A5AC8)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 90;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 89);
                }
            }
            break;
        case 'S':
            if (OS::__toupper(mapName[1]) == 'N') {
                if (_tcsicmp(mapName, TEXT(S_SNAKE_RIVER_005A5ABC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 85;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 84);
                }
            } else if (OS::__toupper(mapName[1]) == 'P') {
                if (_tcsicmp(mapName, TEXT(S_SPIDER_ISLAND_005A5AAC)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 95;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 94);
                }
            } else if (OS::__toupper(mapName[1]) == 'W') {
                if (_tcsicmp(mapName, TEXT(S_SWAMPY_ISLAND_005A5A9C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 86;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 85);
                }
            }
            break;
        case 'T':
            if (OS::__toupper(mapName[4]) == 'H') {
                if (_tcsicmp(mapName, TEXT(S_THE_HOST_005A5A90)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 93;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 92);
                }
            } else if (OS::__toupper(mapName[4]) == 'E') {
                if (_tcsicmp(mapName, TEXT(S_THREE_LITTLE_PIGS_005A5A7C)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 98;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 97);
                }
            }
            break;
        case 'U':
            if (OS::__toupper(mapName[1]) == 'L') {
                if (_tcsicmp(mapName, TEXT(S_ULTIMATE_VICTORY_005A5A68)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 101;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 100);
                }
            }
            break;
        case 'W':
            if (OS::__toupper(mapName[1]) == 'A') {
                if (_tcsicmp(mapName, TEXT(S_WAZIRS_FORTRESS_005A5A58)) == 0) {
                    *hardcodedMapDescriptionGroupNum = 89;
                    return DAT_TextManagerObject.getTextStringInGroupAtOffset((DE::SHCDE::eTextSections)245, 88);
                }
            } else if (OS::__toupper(mapName[1]) == 'I') {
                if (_tcsicmp(mapName, TEXT(S_WIDE_OPEN_PLAIN_005A5A48)) == 0) {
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
