#include "OpenSHC/Globals/DAT_AIVDefinedData.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany) __declspec(align(4)) OpenSHC::AI::AIV::AIVDefinedData DAT_AIVDefinedData = {
    { 0 }, // padding_0x0
    { { &OpenSHC::DAT_AIVState, 1, 4, 0, 2001 }, { &OpenSHC::DAT_AIVState, 1, 4, 0, 2002 },
        { &OpenSHC::DAT_AIVState, 1, 40016, 0, 2003 }, { &OpenSHC::DAT_AIVState.typeInfo, 1, 10000, 1, 2004 },
        { &OpenSHC::DAT_AIVState.defensesHeightAndEdgeInformation, 1, 10000, 1, 2005 },
        { &OpenSHC::DAT_AIVState.unusedUnk, 1, 10000, 1, 2013 }, { &OpenSHC::DAT_AIVState.noise, 1, 10000, 0, 2006 },
        { &OpenSHC::DAT_AIVState.constructions, 0, 20000, 1, 2007 },
        { &OpenSHC::DAT_AIVState.steps, 0, 40000, 1, 2008 }, { &OpenSHC::DAT_AIVState, 1, 4, 0, 2009 },
        { &OpenSHC::DAT_AIVState, 1, 4, 0, 2010 }, { &OpenSHC::DAT_AIVState.pauses, 0, 200, 0, 2011 },
        { &OpenSHC::DAT_AIVState.unitLocations, 0, 960, 0, 2012 },
        { &OpenSHC::DAT_AIVState.pauseDelay, 0, 4, 0, 2014 } }, // AIVSectionAddressArray
    { 0 }, // padding_0xe4
    { (OpenSHC::Map::MappersEnum)110, (OpenSHC::Map::MappersEnum)111, (OpenSHC::Map::MappersEnum)112,
        (OpenSHC::Map::MappersEnum)113, (OpenSHC::Map::MappersEnum)114, (OpenSHC::Map::MappersEnum)180,
        (OpenSHC::Map::MappersEnum)312, (OpenSHC::Map::MappersEnum)98, (OpenSHC::Map::MappersEnum)61,
        (OpenSHC::Map::MappersEnum)86, (OpenSHC::Map::MappersEnum)144, (OpenSHC::Map::MappersEnum)145,
        (OpenSHC::Map::MappersEnum)146, (OpenSHC::Map::MappersEnum)147, (OpenSHC::Map::MappersEnum)105,
        (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0,
        (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)82,
        (OpenSHC::Map::MappersEnum)50, (OpenSHC::Map::MappersEnum)83, (OpenSHC::Map::MappersEnum)85,
        (OpenSHC::Map::MappersEnum)84, (OpenSHC::Map::MappersEnum)87, (OpenSHC::Map::MappersEnum)81,
        (OpenSHC::Map::MappersEnum)88, (OpenSHC::Map::MappersEnum)89, (OpenSHC::Map::MappersEnum)65,
        (OpenSHC::Map::MappersEnum)52, (OpenSHC::Map::MappersEnum)51, (OpenSHC::Map::MappersEnum)56,
        (OpenSHC::Map::MappersEnum)55, (OpenSHC::Map::MappersEnum)90, (OpenSHC::Map::MappersEnum)91,
        (OpenSHC::Map::MappersEnum)77, (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0,
        (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)80, (OpenSHC::Map::MappersEnum)72,
        (OpenSHC::Map::MappersEnum)73, (OpenSHC::Map::MappersEnum)70, (OpenSHC::Map::MappersEnum)78,
        (OpenSHC::Map::MappersEnum)71, (OpenSHC::Map::MappersEnum)74, (OpenSHC::Map::MappersEnum)75,
        (OpenSHC::Map::MappersEnum)76, (OpenSHC::Map::MappersEnum)92, (OpenSHC::Map::MappersEnum)54,
        (OpenSHC::Map::MappersEnum)95, (OpenSHC::Map::MappersEnum)96, (OpenSHC::Map::MappersEnum)97,
        (OpenSHC::Map::MappersEnum)93, (OpenSHC::Map::MappersEnum)330, (OpenSHC::Map::MappersEnum)342,
        (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)0,
        (OpenSHC::Map::MappersEnum)175, (OpenSHC::Map::MappersEnum)324, (OpenSHC::Map::MappersEnum)313,
        (OpenSHC::Map::MappersEnum)318, (OpenSHC::Map::MappersEnum)169, (OpenSHC::Map::MappersEnum)166,
        (OpenSHC::Map::MappersEnum)325, (OpenSHC::Map::MappersEnum)327, (OpenSHC::Map::MappersEnum)0,
        (OpenSHC::Map::MappersEnum)0, (OpenSHC::Map::MappersEnum)176, (OpenSHC::Map::MappersEnum)301,
        (OpenSHC::Map::MappersEnum)177, (OpenSHC::Map::MappersEnum)305, (OpenSHC::Map::MappersEnum)307,
        (OpenSHC::Map::MappersEnum)308, (OpenSHC::Map::MappersEnum)306, (OpenSHC::Map::MappersEnum)310,
        (OpenSHC::Map::MappersEnum)311 }, // field_0xf4
    { 0 }, // padding_0x230
    { { "aiv\\rat1.aiv", "aiv\\rat2.aiv", "aiv\\rat3.aiv", "aiv\\rat4.aiv", "aiv\\rat5.aiv", "aiv\\rat6.aiv",
          "aiv\\rat7.aiv", "aiv\\rat8.aiv" },
        { "aiv\\snake1.aiv", "aiv\\snake2.aiv", "aiv\\snake3.aiv", "aiv\\snake4.aiv", "aiv\\snake5.aiv",
            "aiv\\snake6.aiv", "aiv\\snake7.aiv", "aiv\\snake8.aiv" },
        { "aiv\\pig1.aiv", "aiv\\pig2.aiv", "aiv\\pig3.aiv", "aiv\\pig4.aiv", "aiv\\pig5.aiv", "aiv\\pig6.aiv",
            "aiv\\pig7.aiv", "aiv\\pig8.aiv" },
        { "aiv\\wolf1.aiv", "aiv\\wolf2.aiv", "aiv\\wolf3.aiv", "aiv\\wolf4.aiv", "aiv\\wolf5.aiv", "aiv\\wolf6.aiv",
            "aiv\\wolf7.aiv", "aiv\\wolf8.aiv" },
        { "aiv\\saladin1.aiv", "aiv\\saladin2.aiv", "aiv\\saladin3.aiv", "aiv\\saladin4.aiv", "aiv\\saladin5.aiv",
            "aiv\\saladin6.aiv", "aiv\\saladin7.aiv", "aiv\\saladin8.aiv" },
        { "aiv\\caliph1.aiv", "aiv\\caliph2.aiv", "aiv\\caliph3.aiv", "aiv\\caliph4.aiv", "aiv\\caliph5.aiv",
            "aiv\\caliph6.aiv", "aiv\\caliph7.aiv", "aiv\\caliph8.aiv" },
        { "aiv\\sultan1.aiv", "aiv\\sultan2.aiv", "aiv\\sultan3.aiv", "aiv\\sultan4.aiv", "aiv\\sultan5.aiv",
            "aiv\\sultan6.aiv", "aiv\\sultan7.aiv", "aiv\\sultan8.aiv" },
        { "aiv\\richard1.aiv", "aiv\\richard2.aiv", "aiv\\richard3.aiv", "aiv\\richard4.aiv", "aiv\\richard5.aiv",
            "aiv\\richard6.aiv", "aiv\\richard7.aiv", "aiv\\richard8.aiv" },
        { "aiv\\frederick1.aiv", "aiv\\frederick2.aiv", "aiv\\frederick3.aiv", "aiv\\frederick4.aiv",
            "aiv\\frederick5.aiv", "aiv\\frederick6.aiv", "aiv\\frederick7.aiv", "aiv\\frederick8.aiv" },
        { "aiv\\phillip1.aiv", "aiv\\phillip2.aiv", "aiv\\phillip3.aiv", "aiv\\phillip4.aiv", "aiv\\phillip5.aiv",
            "aiv\\phillip6.aiv", "aiv\\phillip7.aiv", "aiv\\phillip8.aiv" },
        { "aiv\\wazir1.aiv", "aiv\\wazir2.aiv", "aiv\\wazir3.aiv", "aiv\\wazir4.aiv", "aiv\\wazir5.aiv",
            "aiv\\wazir6.aiv", "aiv\\wazir7.aiv", "aiv\\wazir8.aiv" },
        { "aiv\\emir1.aiv", "aiv\\emir2.aiv", "aiv\\emir3.aiv", "aiv\\emir4.aiv", "aiv\\emir5.aiv", "aiv\\emir6.aiv",
            "aiv\\emir7.aiv", "aiv\\emir8.aiv" },
        { "aiv\\nizar1.aiv", "aiv\\nizar2.aiv", "aiv\\nizar3.aiv", "aiv\\nizar4.aiv", "aiv\\nizar5.aiv",
            "aiv\\nizar6.aiv", "aiv\\nizar7.aiv", "aiv\\nizar8.aiv" },
        { "aiv\\sheriff1.aiv", "aiv\\sheriff2.aiv", "aiv\\sheriff3.aiv", "aiv\\sheriff4.aiv", "aiv\\sheriff5.aiv",
            "aiv\\sheriff6.aiv", "aiv\\sheriff7.aiv", "aiv\\sheriff8.aiv" },
        { "aiv\\marshal1.aiv", "aiv\\marshal2.aiv", "aiv\\marshal3.aiv", "aiv\\marshal4.aiv", "aiv\\marshal5.aiv",
            "aiv\\marshal6.aiv", "aiv\\marshal7.aiv", "aiv\\marshal8.aiv" },
        { "aiv\\abbot1.aiv", "aiv\\abbot2.aiv", "aiv\\abbot3.aiv", "aiv\\abbot4.aiv", "aiv\\abbot5.aiv",
            "aiv\\abbot6.aiv", "aiv\\abbot7.aiv", "aiv\\abbot8.aiv" } }, // AIVFileNames
    { { 0 }, { 0, -2 }, { 2, -2 }, { 2 }, { 2, 2 }, { 0, 2 }, { -2, 2 }, { -2 },
        { -2, -2 } }, // OffsetsForFiveByFiveAreaSpotCheck
    { { 0 }, { 0, -1 }, { 1, -1 }, { 1 }, { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1 },
        { -1, -1 } }, // OffsetsForClockwiseThreeByThreeAreaCheck
    { { 1, 1 }, { 3, 1 }, { 1, 3 }, { 3, 3 } }, // OffsetsForSpotCheckThreeByThreeAreaOnTheSide
    { { 0 }, { 0, -1 }, { 1, -1 }, { 1 } }, // TilesSelfAndRightThree
    { 1, 1, 0, 1, -1, 1, -1, 0, -1, -1, 0, -2, 2, -2, 2, 0, 2, 2, 0, 2, -2, 2, -2, 0, -2, -2, 0, -3, 3, -3, 3, 0, 3, 3,
        0, 3, -3, 3, -3, 0, -3, -3, 0, -4, 4, -4, 4, 0, 4, 4, 0, 4, -4, 4, -4, 0, -4, -4 }, // field_0x1c04
};

} // namespace OpenSHC
