#include "../SFX.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        using namespace OpenSHC::Game::Resources;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044AA60
        // FUNCTION: STRONGHOLDCRUSADER 0x0044A830
        int ComputePlayerRankingPoints(int playerID)
        {
            int const goldPoints = DAT_GameState.playerDataArray[playerID].currentResources[RT_GOLD] / 10;
            int const troopPoints = DAT_GameState.playerDataArray[playerID].totalTroopValue;
            int const foodPoints = (DAT_GameState.getSalePriceOfGood(RT_BREAD)
                                           * DAT_GameState.playerDataArray[playerID].currentResources[RT_BREAD]
                                       + DAT_GameState.getSalePriceOfGood(RT_CHEESE)
                                           * DAT_GameState.playerDataArray[playerID].currentResources[RT_CHEESE]
                                       + DAT_GameState.getSalePriceOfGood(RT_MEAT)
                                           * DAT_GameState.playerDataArray[playerID].currentResources[RT_MEAT]
                                       + DAT_GameState.getSalePriceOfGood(RT_APPLE)
                                           * DAT_GameState.playerDataArray[playerID].currentResources[RT_APPLE])
                / 10;
            int const weaponPoints = (DAT_GameState.getSalePriceOfGood(RT_BOW)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_BOW]
                                         + DAT_GameState.getSalePriceOfGood(RT_CROSSBOW)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_CROSSBOW]
                                         + DAT_GameState.getSalePriceOfGood(RT_SPEAR)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_SPEAR]
                                         + DAT_GameState.getSalePriceOfGood(RT_PIKE)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_PIKE]
                                         + DAT_GameState.getSalePriceOfGood(RT_MACE)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_MACE]
                                         + DAT_GameState.getSalePriceOfGood(RT_SWORD)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_SWORD]
                                         + DAT_GameState.getSalePriceOfGood(RT_LEATHERARMOR)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_LEATHERARMOR]
                                         + DAT_GameState.getSalePriceOfGood(RT_IRONARMOR)
                                             * DAT_GameState.playerDataArray[playerID].currentResources[RT_IRONARMOR])
                / 10;
            int const materialPoints
                = (DAT_GameState.getSalePriceOfGood(RT_WOOD)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_WOOD]
                      + DAT_GameState.getSalePriceOfGood(RT_HOPS)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_HOPS]
                      + DAT_GameState.getSalePriceOfGood(RT_STONE)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_STONE]
                      + DAT_GameState.getSalePriceOfGood(RT_IRON)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_IRON]
                      + DAT_GameState.getSalePriceOfGood(RT_PARTIALPITCH)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_PARTIALPITCH]
                      + DAT_GameState.getSalePriceOfGood(RT_ALE)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_ALE]
                      + DAT_GameState.getSalePriceOfGood(RT_FLOUR)
                          * DAT_GameState.playerDataArray[playerID].currentResources[RT_FLOUR])
                / 10;
            return DAT_GameState.playerDataArray[playerID].currentPopulation * 10 + materialPoints + weaponPoints
                + foodPoints + troopPoints + goldPoints;
        }

    }
}
}
