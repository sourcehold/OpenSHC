#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // builds a generic castle for AIs without an AIV, the number of each building depends on the AI character
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F03F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F0060
    BOOLEnum AIVState::executeDefaultCastleAIV(int playerID, int isPausing)
    {
        int const aivID = DAT_GameState.playerDataArray[playerID].aivID;
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType - 1;
        int stockpiles = 0;
        int hovels = 0;
        int granaries = 1;
        int marketplaces = 1;
        int armories = 0;
        int barracks = 0;
        int mercenaryPosts = 0;
        int cathedrals = 0;
        int chapels = 0;
        int inns = 0;
        int breweries = 0;
        int bakeries = 0;
        int mills = 0;
        int poleturners = 0;
        int fletchers = 0;
        int tanners = 0;
        int blacksmiths = 0;
        int armourers = 0;
        int engineersGuilds = 0;
        int tunnelersGuilds = 0;
        int stables = 0;
        if (aiType == AITA_RAT) {
            stockpiles = 0;
            hovels = 3;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 0;
            chapels = 0;
            inns = 0;
            breweries = 0;
            bakeries = 0;
            mills = 0;
            poleturners = 1;
            fletchers = 1;
            tanners = 0;
            blacksmiths = 0;
            engineersGuilds = 0;
            armourers = 0;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_SNAKE) {
            stockpiles = 2;
            hovels = 4;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 0;
            breweries = 0;
            bakeries = 0;
            mills = 0;
            poleturners = 2;
            fletchers = 2;
            tanners = 0;
            blacksmiths = 0;
            engineersGuilds = 1;
            armourers = 0;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_PIG) {
            stockpiles = 2;
            hovels = 4;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 0;
            chapels = 0;
            inns = 0;
            breweries = 0;
            bakeries = 0;
            mills = 0;
            poleturners = 0;
            fletchers = 2;
            tanners = 2;
            blacksmiths = 2;
            engineersGuilds = 1;
            armourers = 0;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_WOLF) {
            stockpiles = 3;
            hovels = 5;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 2;
            inns = 2;
            breweries = 3;
            bakeries = 0;
            mills = 0;
            poleturners = 2;
            fletchers = 2;
            tanners = 1;
            blacksmiths = 2;
            armourers = 1;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_SALADIN) {
            stockpiles = 3;
            hovels = 8;
            armories = 0;
            barracks = 0;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 0;
            breweries = 0;
            bakeries = 4;
            mills = 2;
            poleturners = 0;
            fletchers = 0;
            tanners = 0;
            blacksmiths = 0;
            engineersGuilds = 1;
            armourers = 0;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_CALIPH) {
            stockpiles = 2;
            hovels = 6;
            armories = 0;
            barracks = 0;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 2;
            breweries = 5;
            bakeries = 0;
            mills = 0;
            poleturners = 0;
            fletchers = 0;
            tanners = 0;
            blacksmiths = 0;
            engineersGuilds = 1;
            armourers = 0;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_SULTAN) {
            stockpiles = 0;
            hovels = 3;
            armories = 0;
            barracks = 0;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 0;
            breweries = 0;
            bakeries = 0;
            mills = 0;
            poleturners = 0;
            fletchers = 0;
            tanners = 0;
            blacksmiths = 0;
            armourers = 0;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_RICHARD) {
            stockpiles = 2;
            hovels = 6;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 0;
            chapels = 2;
            inns = 0;
            breweries = 0;
            bakeries = 0;
            mills = 0;
            poleturners = 2;
            fletchers = 2;
            tanners = 0;
            blacksmiths = 2;
            armourers = 2;
            engineersGuilds = 1;
            tunnelersGuilds = 1;
            stables = 0;
        } else if (aiType == AITA_FREDERICK) {
            stockpiles = 3;
            hovels = 7;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 1;
            chapels = 0;
            inns = 2;
            breweries = 2;
            bakeries = 0;
            mills = 0;
            poleturners = 0;
            fletchers = 2;
            tanners = 2;
            blacksmiths = 2;
            armourers = 2;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 2;
        } else if (aiType == AITA_PHILIPP) {
            stockpiles = 2;
            hovels = 5;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 0;
            chapels = 2;
            inns = 0;
            breweries = 0;
            bakeries = 0;
            mills = 0;
            poleturners = 3;
            fletchers = 2;
            tanners = 0;
            blacksmiths = 2;
            armourers = 2;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 5;
        } else if (aiType == AITA_WAZIR) {
            stockpiles = 2;
            hovels = 6;
            armories = 0;
            barracks = 0;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 0;
            breweries = 0;
            bakeries = 3;
            mills = 1;
            poleturners = 0;
            fletchers = 0;
            tanners = 0;
            blacksmiths = 0;
            armourers = 0;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_EMIR) {
            stockpiles = 3;
            hovels = 7;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 1;
            breweries = 2;
            bakeries = 2;
            mills = 1;
            poleturners = 0;
            fletchers = 1;
            tanners = 0;
            blacksmiths = 0;
            armourers = 0;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_NIZAR) {
            stockpiles = 2;
            hovels = 8;
            armories = 0;
            barracks = 0;
            mercenaryPosts = 1;
            cathedrals = 0;
            chapels = 0;
            inns = 1;
            breweries = 3;
            bakeries = 4;
            mills = 1;
            poleturners = 0;
            fletchers = 0;
            tanners = 0;
            blacksmiths = 0;
            armourers = 0;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_SHERIFF) {
            stockpiles = 3;
            hovels = 6;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 1;
            cathedrals = 1;
            chapels = 2;
            inns = 2;
            breweries = 2;
            bakeries = 0;
            mills = 0;
            poleturners = 0;
            fletchers = 2;
            tanners = 2;
            blacksmiths = 2;
            armourers = 0;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        } else if (aiType == AITA_MARSHAL) {
            stockpiles = 2;
            hovels = 5;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 0;
            chapels = 0;
            inns = 2;
            breweries = 3;
            bakeries = 0;
            mills = 0;
            poleturners = 0;
            fletchers = 2;
            tanners = 0;
            blacksmiths = 2;
            armourers = 2;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 4;
        } else if (aiType == AITA_ABBOT) {
            stockpiles = 2;
            hovels = 6;
            armories = 1;
            barracks = 1;
            mercenaryPosts = 0;
            cathedrals = 1;
            chapels = 5;
            inns = 3;
            breweries = 6;
            bakeries = 4;
            mills = 2;
            poleturners = 0;
            fletchers = 3;
            tanners = 0;
            blacksmiths = 0;
            armourers = 0;
            engineersGuilds = 1;
            tunnelersGuilds = 0;
            stables = 0;
        }

        for (int step = 0; step < 50; ++step) {
            // no reference to the step: the original reaches it after the goal test, each field from the same base
            if (step > this->aivs[aivID].currentStepGoal) {
                return FALSE;
            }
            if (this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_disabled) {
                // use the step for the next building that is still missing. The status is set in every arm
                // on purpose (MSVC merges the stores into one behind the last arm): the second reference per arm
                // lets the step address take ebp in the first colouring round, the stockpile count then lives
                // in ebx with a stack home as in the original
                if (stockpiles > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_STORES;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (hovels > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_HOVEL;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (granaries > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_GRANARY;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (marketplaces > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_TRADEPOST;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (barracks > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_BARRACKS_ARAB;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (mercenaryPosts > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_BARRACKS_EURO;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (armories > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_ARMOURY;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (breweries > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_BREWER;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (bakeries > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_BAKER;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (mills > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_MILL;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (poleturners > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_POLETURNER;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (fletchers > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_FLETCHER;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (tanners > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_TANNER;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (blacksmiths > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_BLACKSMITH;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (armourers > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_ARMOURER;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (chapels > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_CHURCH1;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (inns > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_INN;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (engineersGuilds > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_ENGINEERS_GUILD;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (tunnelersGuilds > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_TUNNELERS_GUILD;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (stables > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_STABLES;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else if (cathedrals > 0) {
                    this->aivs[aivID].aivBuildingSteps[step].buildingType = Map::M_MAPPER_CHURCH3;
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_unbuilt;
                } else {
                    continue;
                }
            }

            AIVBuildingStepStatusByte const buildStatus = this->aivs[aivID].aivBuildingSteps[step].buildStatus;
            if (buildStatus != AIVBSS_disabled) {
                if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_HOVEL) {
                    --hovels;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_STORES) {
                    --stockpiles;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_GRANARY) {
                    --granaries;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_TRADEPOST) {
                    --marketplaces;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_BARRACKS_ARAB) {
                    --barracks;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_BARRACKS_EURO) {
                    --mercenaryPosts;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_ARMOURY) {
                    --armories;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_BREWER) {
                    --breweries;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_BAKER) {
                    --bakeries;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_MILL) {
                    --mills;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_POLETURNER) {
                    --poleturners;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_FLETCHER) {
                    --fletchers;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_TANNER) {
                    --tanners;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_BLACKSMITH) {
                    --blacksmiths;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_ARMOURER) {
                    --armourers;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_CHURCH1) {
                    --chapels;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_INN) {
                    --inns;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_ENGINEERS_GUILD) {
                    --engineersGuilds;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_TUNNELERS_GUILD) {
                    --tunnelersGuilds;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_STABLES) {
                    --stables;
                } else if (this->aivs[aivID].aivBuildingSteps[step].buildingType == Map::M_MAPPER_CHURCH3) {
                    --cathedrals;
                }
            }

            MappersEnum const mapper = (MappersEnum)this->aivs[aivID].aivBuildingSteps[step].buildingType;
            if (isPausing && mapper != Map::M_MAPPER_HOVEL) {
                continue;
            }
            if (buildStatus == AIVBSS_built) {
                // only rebuild buildings that were destroyed
                int const buildingID
                    = (short)
                          DAT_TileMapState.BuildingLayer[this->aivs[aivID].aivBuildingSteps[step].location.tile.tile];
                if (buildingID != 0
                    && (short)DAT_BuildingsState.buildings[buildingID].buildingType
                        == DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(mapper)) {
                    continue;
                }
            }
            if (DAT_GameState.playerDataArray[playerID].closestEnemyDistanceToTheLord
                < AIVBC_ENEMY_TOO_CLOSE_DISTANCE) {
                continue;
            }
            if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(mapper, playerID, FALSE)
                || DAT_BuildingsState.freeBuildingSlots < AIVBC_MIN_FREE_BUILDING_SLOTS) {
                continue;
            }
            if (mapper == Map::M_MAPPER_WOODSMAN) {
                if (DAT_AIVState.mapExtraInfo.totalWoodAvailable > 0) {
                    // enough wood. Written as a positive test with an empty arm on purpose: the original
                    // branches on `> 0` and falls through into the continue; `<= 0` lays the blocks out the
                    // other way round
                } else {
                    continue;
                }
            } else if (mapper == Map::M_MAPPER_GRANARY
                && !DAT_GameState.playerDataArray[playerID].granaryIsAlmostFilledUp) {
                continue;
            }
            if (DAT_AICState.shouldNotBeBuildingArmoury(playerID, mapper)
                || DAT_AICState.shouldNotBeBuildingHovel(playerID, mapper)
                || DAT_AICState.shouldNotBuildMarketArmoryGranaryBarracksMercenarypost(playerID, mapper)) {
                continue;
            }

            int orientation = 15;
            if (mapper == Map::M_MAPPER_BARRACKS_ARAB || mapper == Map::M_MAPPER_BARRACKS_EURO
                || mapper == Map::M_MAPPER_ENGINEERS_GUILD || mapper == Map::M_MAPPER_TUNNELERS_GUILD
                || mapper == Map::M_MAPPER_OIL_SMELTER) {
                orientation = this->aivs[aivID].keepOrientation;
            } else if (mapper == Map::M_MAPPER_POLETURNER || mapper == Map::M_MAPPER_BLACKSMITH
                || mapper == Map::M_MAPPER_ARMOURER || mapper == Map::M_MAPPER_TANNER
                || mapper == Map::M_MAPPER_FLETCHER || mapper == Map::M_MAPPER_BAKER
                || mapper == Map::M_MAPPER_BREWER) {
                orientation = 8;
            }
            if (DAT_AICState.shouldWaitWithBuildingAPositiveFearFactor(playerID, mapper)
                || DAT_AICState.shouldWaitWithBuildingNegativeFearFactor(playerID, mapper)) {
                continue;
            }
            if (orientation == 15) {
                DAT_TileMapState.DAT_TempBuildingRotation = 0;
            } else {
                DAT_TileMapState.DAT_TempBuildingRotation = orientation / 2;
            }
            uint const buildingSize = DAT_TileMapState.getBuildingSizeForCommandBuildingType(mapper);

            uint x;
            uint y;
            if (mapper == Map::M_MAPPER_STORES) {
                // stockpiles are placed next to each other at the campground
                if (stockpiles == 0) {
                    y = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        - 11;
                    x = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        + 9;
                } else if (stockpiles == 1) {
                    y = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        - 11;
                    x = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        + 4;
                } else if (stockpiles == 2) {
                    y = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        - 6;
                    x = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        + 9;
                }
            } else {
                // read in both arms on purpose (merged into one load behind them): each arm then hands `this`
                // over in edx, as the original does
                int gridX;
                int gridY;
                if (mapper == Map::M_MAPPER_BARRACKS_ARAB || mapper == Map::M_MAPPER_BARRACKS_EURO
                    || mapper == Map::M_MAPPER_ENGINEERS_GUILD || mapper == Map::M_MAPPER_TUNNELERS_GUILD
                    || mapper == Map::M_MAPPER_CHURCH3) {
                    this->findAppropriateGridLocationForBuilding(
                        DAT_GameState.playerDataArray[playerID]
                                .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                .xEntry
                            / 5,
                        DAT_GameState.playerDataArray[playerID]
                                .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                .yEntry
                            / 5);
                    gridX = this->buildingApproriateGridXPosition;
                    if (gridX == -1) {
                        continue;
                    }
                    gridY = this->buildingAppropriateGridYPosition;
                } else {
                    this->findSuitableGridLocationFittingCriteria(
                        DAT_GameState.playerDataArray[playerID]
                                .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                .xEntry
                            / 5,
                        DAT_GameState.playerDataArray[playerID]
                                .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                .yEntry
                            / 5);
                    gridX = this->buildingApproriateGridXPosition;
                    if (gridX == -1) {
                        continue;
                    }
                    gridY = this->buildingAppropriateGridYPosition;
                }
                if (gridY == -1) {
                    continue;
                }
                x = gridX * 5;
                // x first, as in the original. The two tests on the grid X fall away (three identical arms); they keep
                // it alive past the product, so x is computed into a register of its own and its store is not
                // shared with the stockpile arms
                int const y5 = gridY * 5;
                if (gridX > 12345678) {
                    y = y5;
                } else if (gridX > 87654321) {
                    y = y5;
                } else {
                    y = y5;
                }
            }

            int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState.prepareAreaForBuildingPlacement(playerID, x, y, mapper, buildingSize);
            // keep orientation is 0, 2, 4 or 6, halving it gives the index of the part offsets
            if (mapper == Map::M_MAPPER_BARRACKS_EURO || mapper == Map::M_MAPPER_BARRACKS_ARAB) {
                // the three fields in front of the barracks
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][0].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][0].y + y, mapper,
                    buildingSize);
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].y + y, mapper,
                    buildingSize);
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][2].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][2].y + y, mapper,
                    buildingSize);
            } else if (mapper == Map::M_MAPPER_ENGINEERS_GUILD || mapper == Map::M_MAPPER_TUNNELERS_GUILD) {
                // the guild field
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].x + x,
                    DAT_TerrainDefinedData.BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2][1].y + y, mapper,
                    buildingSize);
            } else if (mapper == Map::M_MAPPER_OIL_SMELTER) {
                DAT_TileMapState.prepareAreaForBuildingPlacement(playerID,
                    DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2].x + x,
                    DAT_TerrainDefinedData.OilSmelter_BuildingPartsOffsets[this->aivs[aivID].keepOrientation / 2].y + y,
                    mapper, buildingSize);
            }

            DAT_TileMapState.placeBuilding(
                playerID, x, y, mapper, DAT_TileMapState.getBuildingSizeForCommandBuildingType(mapper), orientation);
            int const placedID = DAT_TileMapState.placedBuildingID;
            if (!DAT_TileMapState.buildingPlacementFail) {
                DAT_BuildingsState.buildings[placedID].isAIVPlaced = 1;
                DAT_AICState.setupWorkshopProductionType(playerID, placedID);
                this->aivs[aivID].aivBuildingSteps[step].location.tile.tile = tile;
                if (!DAT_TileMapState.buildingPlacementFail) {
                    this->aivs[aivID].aivBuildingSteps[step].buildStatus = AIVBSS_built;
                }
            }
            this->aivs[aivID].aivBuildingSteps[step].wait
                = this->aivs[aivID].aivBuildingSteps[step].buildStatus == AIVBSS_built ? AIVSW_BUILDING_BUILT
                                                                                       : AIVSW_BUILDING_FAILED;
            if (!DAT_TileMapState.buildingPlacementFail) {
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
