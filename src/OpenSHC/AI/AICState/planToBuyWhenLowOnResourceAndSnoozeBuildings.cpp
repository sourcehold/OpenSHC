#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    using namespace OpenSHC::Game::Resources;
    using namespace OpenSHC::Map::Buildings;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CBCA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CBA50
    void AICState::planToBuyWhenLowOnResourceAndSnoozeBuildings(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }

        BOOLEnum allowFletchers = TRUE;
        BOOLEnum allowFarms = TRUE;
        BOOLEnum allowIronMines = TRUE;
        BOOLEnum allowQuarries = TRUE;
        BOOLEnum allowPitchRigs = TRUE;
        BOOLEnum allowWoodcutters = TRUE;
        BOOLEnum allowPoleturners = TRUE;
        BOOLEnum allowBlacksmiths = TRUE;
        BOOLEnum allowArmourers = TRUE;
        BOOLEnum allowTanners = TRUE;
        BOOLEnum allowBakeries = TRUE;
        BOOLEnum allowBreweries = TRUE;
        BOOLEnum allowInns = TRUE;
        BOOLEnum allowWells = TRUE;

        int buildingBurning = DAT_BuildingsState.playerHasBurningBuilding(playerID);
        int wood = DAT_GameState.playerDataArray[playerID].currentResources[RT_WOOD];

        if (wood <= 0) {
            DAT_GameState.playerDataArray[playerID].noWoodTracker++;
        } else {
            DAT_GameState.playerDataArray[playerID].noWoodTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].currentResources[RT_IRON] <= 0) {
            DAT_GameState.playerDataArray[playerID].noIronTracker++;
        } else {
            DAT_GameState.playerDataArray[playerID].noIronTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].currentResources[RT_FLOUR] <= 0) {
            DAT_GameState.playerDataArray[playerID].noFlourTracker++;
        } else {
            DAT_GameState.playerDataArray[playerID].noFlourTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].currentResources[RT_HOPS] <= 0) {
            DAT_GameState.playerDataArray[playerID].noHopsTracker++;
        } else {
            DAT_GameState.playerDataArray[playerID].noHopsTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].currentResources[RT_ALE] <= 0) {
            DAT_GameState.playerDataArray[playerID].noAleTracker++;
        } else {
            DAT_GameState.playerDataArray[playerID].noAleTracker = 0;
        }
        DAT_GameState.playerDataArray[playerID].noCowsTracker++;

        if (DAT_GameState.playerDataArray[playerID].countFletchersPoleturners <= 0) {
            DAT_GameState.playerDataArray[playerID].noWoodTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].countArmorersAndBlacksmiths <= 0) {
            DAT_GameState.playerDataArray[playerID].noIronTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].countBakers <= 0) {
            DAT_GameState.playerDataArray[playerID].noFlourTracker = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].countBrewers <= 0) {
            DAT_GameState.playerDataArray[playerID].noHopsTracker = 0;
        }

        int population = DAT_GameState.playerDataArray[playerID].currentPopulation;
        if (population < ARSH_FEW_PEOPLE) {
            if (DAT_GameState.playerDataArray[playerID].farmsWithoutWorkers != 0) {
                allowQuarries = FALSE;
            } else if (DAT_GameState.playerDataArray[playerID].countWoodcutters > ARSH_MANY_WOODCUTTERS) {
                allowQuarries = FALSE;
            }
        }

        if (wood >= ARSH_ENOUGH_WOOD && population < ARSH_FEW_PEOPLE
            && DAT_GameState.playerDataArray[playerID].farmsWithoutWorkers != 0
            && DAT_GameState.playerDataArray[playerID].totalFood < ARSH_LITTLE_FOOD) {
            allowWoodcutters = FALSE;
        }

        if (buildingBurning == 0
            && DAT_GameState.playerDataArray[playerID].farmsWithoutWorkers
                >= DAT_GameState.playerDataArray[playerID].countFarms
            && DAT_GameState.playerDataArray[playerID].currentResources[RT_GOLD] < ARSH_LOW_GOLD) {
            allowWells = FALSE;
        }

        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY].id
            == 0) {
            allowFletchers = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noWoodTracker > ARSH_NO_WOOD_TURNS) {
            allowFletchers = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY].id
            == 0) {
            allowPoleturners = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noWoodTracker > ARSH_NO_WOOD_TURNS) {
            allowPoleturners = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY].id
            == 0) {
            allowBlacksmiths = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noIronTracker > ARSH_NO_IRON_TURNS) {
            allowBlacksmiths = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY].id
            == 0) {
            allowArmourers = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noIronTracker > ARSH_NO_IRON_TURNS) {
            allowArmourers = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY].id
            == 0) {
            allowTanners = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noCowsTracker > ARSH_NO_COWS_TURNS) {
            allowTanners = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noFlourTracker > ARSH_NO_FLOUR_TURNS) {
            allowBakeries = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noHopsTracker > ARSH_NO_HOPS_TURNS) {
            allowBreweries = FALSE;
        }
        if (DAT_GameState.playerDataArray[playerID].noAleTracker > ARSH_NO_ALE_TURNS) {
            allowInns = FALSE;
        }

        if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0) {
            allowFletchers = TRUE;
            allowFarms = FALSE;
            allowQuarries = FALSE;
            allowIronMines = FALSE;
            allowPitchRigs = FALSE;
            allowWoodcutters = FALSE;
            allowPoleturners = TRUE;
            allowBlacksmiths = TRUE;
            allowArmourers = TRUE;
            allowTanners = TRUE;
            allowBakeries = FALSE;
            allowBreweries = FALSE;
            allowInns = FALSE;
        }

        if (allowWells) {
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WELL] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WATERPOT] = false;
        } else {
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WELL] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WATERPOT] = true;
        }

        if (allowQuarries) {
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_QUARRY] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_OXTETHER] = false;
        } else {
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_QUARRY] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_OXTETHER] = true;
        }

        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WOODCUTTERSHUT] = !allowWoodcutters;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_IRONMINE] = !allowIronMines;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_PITCHRIG] = !allowPitchRigs;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_FLETCHER] = !allowFletchers;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_POLETURNER] = !allowPoleturners;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_BLACKSMITH] = !allowBlacksmiths;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_ARMOURER] = !allowArmourers;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_TANNER] = !allowTanners;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_BAKERY] = !allowBakeries;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_BREWERY] = !allowBreweries;
        DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_INN] = !allowInns;

        if (allowFarms) {
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WHEATFARM] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_HOPFARM] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_APPLEFARM] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_DAIRYFARM] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_HUNTERSHUT] = false;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_MILL] = false;
        } else {
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_WHEATFARM] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_HOPFARM] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_APPLEFARM] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_DAIRYFARM] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_HUNTERSHUT] = true;
            DAT_GameState.playerDataArray[playerID].snoozedBuildings[BT_MILL] = true;
        }

        if (!DAT_GameState.playerDataArray[playerID].canStartSpending) {
            return;
        }

        if (DAT_GameState.playerDataArray[playerID].noWoodTracker > ARSH_NO_WOOD_TURNS
            && DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_WOOD] == 0) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_WOOD] = ARSH_WOOD_TO_BUY;
        }
        if (DAT_GameState.playerDataArray[playerID].noIronTracker > ARSH_NO_IRON_TURNS
            && DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_IRON] == 0) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_IRON] = ARSH_IRON_TO_BUY;
        }
        if (DAT_GameState.playerDataArray[playerID].noFlourTracker > ARSH_NO_FLOUR_TURNS
            && DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_FLOUR] == 0) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_FLOUR] = ARSH_FLOUR_TO_BUY;
        }
        if (DAT_GameState.playerDataArray[playerID].noHopsTracker > ARSH_NO_HOPS_TURNS
            && DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_HOPS] == 0) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[RT_HOPS] = ARSH_HOPS_TO_BUY;
        }
    }

}
}
