#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00409940
        // FUNCTION: STRONGHOLDCRUSADER 0x00409930
        MappersEnum BuildingsState::convertBuildingTypeToCommandBuildingType(BuildingType buildingType)
        {
            switch (buildingType) {
            case BT_FLETCHER:
                return Map::M_MAPPER_FLETCHER;
            case BT_POLETURNER:
                return Map::M_MAPPER_POLETURNER;
            case BT_BLACKSMITH:
                return Map::M_MAPPER_BLACKSMITH;
            case BT_ARMOURER:
                return Map::M_MAPPER_ARMOURER;
            case BT_TANNER:
                return Map::M_MAPPER_TANNER;
            case BT_WOODCUTTERSHUT:
                return Map::M_MAPPER_WOODSMAN;
            case BT_OXTETHER:
                return Map::M_MAPPER_OXENBASE;
            case BT_QUARRY:
                return Map::M_MAPPER_QUARRY;
            case BT_STOCKPILE:
                return Map::M_MAPPER_STORES;
            case BT_GRANARY:
                return Map::M_MAPPER_GRANARY;
            case BT_ARMORY:
                return Map::M_MAPPER_ARMOURY;
            case BT_STABLES:
                return Map::M_MAPPER_STABLES;
            case BT_OILSMELTER:
                return Map::M_MAPPER_OIL_SMELTER;
            case BT_MERCENARYPOST:
                return Map::M_MAPPER_BARRACKS_EURO;
            case BT_BARRACKS:
                return Map::M_MAPPER_BARRACKS_ARAB;
            case BT_OUTPOST_EUROPEAN:
                return Map::M_MAPPER_OUTPOST_EURO;
            case BT_OUTPOST_ARABIAN:
                return Map::M_MAPPER_OUTPOST_ARAB;
            case BT_HOUSE:
                return Map::M_MAPPER_OUTPOST_BEDOUIN;
            case BT_HOVEL:
                return Map::M_MAPPER_HOVEL;
            case BT_WHEATFARM:
                return Map::M_MAPPER_WHEATFARM;
            case BT_HOPFARM:
                return Map::M_MAPPER_HOPSFARM;
            case BT_APPLEFARM:
                return Map::M_MAPPER_APPLEFARM;
            case BT_DAIRYFARM:
                return Map::M_MAPPER_CATTLEFARM;
            case BT_MILL:
                return Map::M_MAPPER_MILL;
            case BT_MARKETPLACE:
                return Map::M_MAPPER_TRADEPOST;
            case BT_HUNTERSHUT:
                return Map::M_MAPPER_HUNTER;
            case BT_BAKERY:
                return Map::M_MAPPER_BAKER;
            case BT_BREWERY:
                return Map::M_MAPPER_BREWER;
            case BT_INN:
                return Map::M_MAPPER_INN;
            case BT_APOTHECARY:
                return Map::M_MAPPER_HEALER;
            case BT_IRONMINE:
                return Map::M_MAPPER_IRON_MINE;
            case BT_PITCHRIG:
                return Map::M_MAPPER_PITCH_WORKINGS;
            case BT_TOWER:
                return Map::M_MAPPER_TOWER;
            case BT_GATEHOUSELARGE:
                return Map::M_MAPPER_GATE_MAIN;
            case BT_GATEHOUSESMALL:
                return Map::M_MAPPER_GATE_INNER;
            case BT_DRAWBRIDGE:
                return Map::M_MAPPER_DRAWBRIDGE;
            case BT_CHAPEL:
                return Map::M_MAPPER_CHURCH1;
            case BT_CHURCH:
                return Map::M_MAPPER_CHURCH2;
            case BT_CATHEDRAL:
                return Map::M_MAPPER_CHURCH3;
            case BT_ENGINEERSGUILD:
                return Map::M_MAPPER_ENGINEERS_GUILD;
            case BT_TUNNELERSGUILD:
                return Map::M_MAPPER_TUNNELERS_GUILD;
            case BT_TUNNEL_CONSTRUCTION:
                return Map::M_MAPPER_TUNNEL_CONSTRUCTION;
            case BT_TUNNEL:
                return Map::M_MAPPER_TUNNEL;
            case BT_SIGNPOST:
                return Map::M_MAPPER_SIGNPOST;
            case BT_MANORHOUSE:
                return Map::M_MAPPER_KEEP1;
            case BT_STONEKEEP:
                return Map::M_MAPPER_KEEP2;
            case BT_STRONGHOLD:
                return Map::M_MAPPER_KEEP3;
            case BT_TOWER1:
                return Map::M_MAPPER_TOWER1;
            case BT_TOWER2:
                return Map::M_MAPPER_TOWER2;
            case BT_TOWER3:
                return Map::M_MAPPER_TOWER3;
            case BT_TOWER4:
                return Map::M_MAPPER_TOWER4;
            case BT_TOWER5:
                return Map::M_MAPPER_TOWER5;
            case BT_TOWER1_DESTROYED:
                return Map::M_MAPPER_TOWER1_DESTROYED;
            case BT_TOWER2_DESTROYED:
                return Map::M_MAPPER_TOWER2_DESTROYED;
            case BT_TOWER3_DESTROYED:
                return Map::M_MAPPER_TOWER3_DESTROYED;
            case BT_TOWER4_DESTROYED:
                return Map::M_MAPPER_TOWER4_DESTROYED;
            case BT_TOWER5_DESTROYED:
                return Map::M_MAPPER_TOWER5_DESTROYED;
            case BT_GARDEN:
                return Map::M_MAPPER_GARDEN1;
            case BT_RUINS:
                return (MappersEnum)248; // no MappersEnum constant for 248
            case BT_MAYPOLE:
                return Map::M_MAPPER_MAYPOLE;
            case BT_GALLOWS:
                return Map::M_MAPPER_GALLOWS;
            case BT_STOCKS:
                return Map::M_MAPPER_STOCKS;
            case BT_CATAPULT:
                return Map::M_MAPPER_CATAPULT;
            case BT_FIREBALLISTA:
                return Map::M_MAPPER_ARAB_BALLISTA;
            case BT_TREBUCHET:
                return Map::M_MAPPER_TREBUCHET;
            case BT_SIEGE_TOWER:
                return Map::M_MAPPER_SIEGE_TOWER;
            case BT_BATTERING_RAM:
                return Map::M_MAPPER_BATTERING_RAM;
            case BT_SHIELD:
                return Map::M_MAPPER_PORTABLE_SHIELD;
            case BT_KILLINGPIT:
                return Map::M_MAPPER_KILLING_PIT;
            case BT_PITCHDITCH:
                return Map::M_MAPPER_PITCH_DITCH;
            case BT_SIEGETOWER_PLACED:
                return Map::M_MAPPER_SIEGE_TOWER_BASE;
            case BT_CESSPIT:
                return Map::M_MAPPER_CESS_PIT4;
            case BT_BURNINGSTAKE:
                return Map::M_MAPPER_BURNING_STAKE;
            case BT_GIBBET:
                return Map::M_MAPPER_GIBBET;
            case BT_DUNGEON:
                return Map::M_MAPPER_DUNGEON;
            case BT_STRETCHINGRACK:
                return Map::M_MAPPER_RACK_STRETCHING;
            case BT_RACKFLOGGING:
                return Map::M_MAPPER_RACK_FLOGGING;
            case BT_CHOPPINGBLOCK:
                return Map::M_MAPPER_CHOPPING_BLOCK;
            case BT_DUNKINGSTOOL:
                return Map::M_MAPPER_DUNKING_STOOL;
            case BT_DOGCAGE:
                return Map::M_MAPPER_DOG_CAGE;
            case BT_STATUE:
                return Map::M_MAPPER_STATUE5;
            case BT_SHRINE:
                return Map::M_MAPPER_SHRINE5;
            case BT_DANCINGBEAR:
                return Map::M_MAPPER_DANCING_BEAR;
            case BT_POND:
                return Map::M_MAPPER_POND4_LARGE2;
            case BT_BEARCAVE:
                return Map::M_MAPPER_BEAR_CAVE;
            case BT_WELL:
                return Map::M_MAPPER_WELL;
            case BT_WATERPOT:
                return Map::M_MAPPER_WATERPOT;
            default:
                return Map::M_MAPPER_NULL;
            }
        }

    }
}
}
