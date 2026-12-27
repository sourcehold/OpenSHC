#include "../BuildingsState.func.hpp"

#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/Map/Buildings.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        using OpenSHC::Game::GameMode;
        using OpenSHC::Map::Buildings::BuildingLogicalState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A8E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0041A8D0
        void BuildingsState::swapOwnersOfCastle(int param_1, int param_2)
        {
            // Swaps all buildings of the players param_1 and param_2
            BOOLEnum swapped = FALSE;
            for (int i = 1; i < 2000; ++i) {
                if (this->buildings[i].logicalState != BLS_NORMAL) {
                    continue;
                }
                if (this->buildings[i].owner == param_1) {
                    this->buildings[i].owner = param_2;
                    swapped = TRUE;
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                        this->buildings[i].renderColorPlayerID = param_2;
                    }
                } else if (this->buildings[i].owner == param_2) {
                    this->buildings[i].owner = param_1;
                    swapped = TRUE;
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                        this->buildings[i].renderColorPlayerID = param_1;
                    }
                }
            }
            // `<= FALSE` as the original tests it: `!swapped` compiles to je instead of jle
            if (swapped <= FALSE) {
                return;
            }

            // Swap the special buildings as well
            OpenSHC::Map::Buildings::SwapInts(
                &DAT_GameState.playerDataArray[param_2].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].id,
                &DAT_GameState.playerDataArray[param_1].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_UNKNOWN6]
                    .areaEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                                                  .id,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                    .id);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                                                  .xEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                    .xEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                                                  .yEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                    .yEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                                                  .tileEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                    .tileEntry);
            OpenSHC::Map::Buildings::SwapInts(&DAT_GameState.playerDataArray[param_2]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                                                  .areaEntry,
                &DAT_GameState.playerDataArray[param_1]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                    .areaEntry);
        }

    }
}
}
