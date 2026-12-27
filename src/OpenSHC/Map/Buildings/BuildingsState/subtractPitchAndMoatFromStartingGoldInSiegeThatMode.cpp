#include "../BuildingsState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Game::GameMode2;
        using OpenSHC::Map::MappersEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040CA00
        // FUNCTION: STRONGHOLDCRUSADER 0x0040C9F0
        void BuildingsState::subtractPitchAndMoatFromStartingGoldInSiegeThatMode()
        {
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                return;
            }

            int pitchDitchCount = 0;
            for (int i = 1; i < 4000; ++i) {
                if (DAT_TileMapState.pitchDitches[i].owner != 0) {
                    ++pitchDitchCount;
                }
            }

            // Only the tiles placed since the last call are paid
            int stone;
            int gold;
            this->getBuildingCost(OpenSHC::Map::M_MAPPER_MOAT, &stone, &gold);
            int moatTileCount = DAT_TileMapState.moatTileCount;
            int playerID = DAT_GameSynchronyState.currentPlayerSlotID;
            DAT_GameState.playerDataArray[playerID].startResources[OpenSHC::Game::Resources::RT_GOLD]
                -= (moatTileCount - DAT_GameState.playerDataArray[playerID].moatTileCount) * gold;
            this->getBuildingCost(OpenSHC::Map::M_MAPPER_PITCH_DITCH, &stone, &gold);
            DAT_GameState.playerDataArray[playerID].startResources[OpenSHC::Game::Resources::RT_GOLD]
                -= (pitchDitchCount - DAT_GameState.playerDataArray[playerID].pitchDitchTileCount) * gold;
            DAT_GameState.playerDataArray[playerID].pitchDitchTileCount = pitchDitchCount;
            DAT_GameState.playerDataArray[playerID].moatTileCount = moatTileCount;
        }

    }
}
}
