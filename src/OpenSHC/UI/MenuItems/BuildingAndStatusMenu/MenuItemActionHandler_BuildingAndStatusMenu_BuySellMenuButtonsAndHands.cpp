#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/BOOL_CurrentMenuClickState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            using Game::Resources::ResourceType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467250
            // FUNCTION: STRONGHOLDCRUSADER 0x00467040
            void MenuItemActionHandler_BuildingAndStatusMenu_BuySellMenuButtonsAndHands(int button)
            {
                // Buttons 2 and 3 step through the goods (partial pitch shows as pitch), 0 buys and 1 sells.
                if (button == 2) {
                    int resource = DAT_GameState.getPreviousGoodsFilteringUnallowed(
                        (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                    if (resource == Game::Resources::RT_PARTIALPITCH) {
                        resource = Game::Resources::RT_PITCH;
                    }
                    BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_SelectBuySellGoods(resource);
                    return;
                }
                if (button == 3) {
                    int resource = DAT_GameState.getNextGoodFilteringUnallowed(
                        (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                    if (resource == Game::Resources::RT_PARTIALPITCH) {
                        resource = Game::Resources::RT_PITCH;
                    }
                    BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_SelectBuySellGoods(resource);
                    return;
                }
                BOOL_CurrentMenuClickState = FALSE;
                if (button == 0) {
                    int const price = DAT_GameState.getBatchBuyPrice(DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[Game::Resources::RT_GOLD]
                        < price) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetStorageMarketFailState(
                            Game::Player::Enums::SMFS_NOT_ENOUGH_GOLD,
                            (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .marketSelectedResourceType);
                        // "space_warning8.wav": not enough gold
                        DAT_SFXState.playWAVSFX(s_space_warning8_wav_005a5964);
                        return;
                    }
                    int const space = DAT_BuildingsState.getResourceSpace(DAT_GameSynchronyState.currentPlayerSlotID,
                        (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .marketSelectedResourceType);
                    if (space == -1) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetStorageMarketFailState(
                            Game::Player::Enums::SMFS_NO_STORAGE_BUILDING,
                            (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .marketSelectedResourceType);
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .storageMarketFailState
                            == Game::Player::Enums::SMFS_NO_STOCKPILE) {
                            // "space_warning2.wav": no stockpile built
                            DAT_SFXState.playWAVSFX(s_space_warning2_wav_005a5950);
                        }
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .storageMarketFailState
                            == Game::Player::Enums::SMFS_NO_GRANARY) {
                            // "space_warning1.wav": no granary built
                            DAT_SFXState.playWAVSFX(s_space_warning1_wav_005a593c);
                        }
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .storageMarketFailState
                            == Game::Player::Enums::SMFS_NO_ARMORY) {
                            // "space_warning3.wav": no armory built
                            DAT_SFXState.playWAVSFX(s_space_warning3_wav_005a5928);
                        }
                        return;
                    }
                    if (space < 5) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetStorageMarketFailState(
                            Game::Player::Enums::SMFS_NO_STORAGE_SPACE,
                            (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .marketSelectedResourceType);
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .storageMarketFailState
                            == Game::Player::Enums::SMFS_NO_SPACE_IN_STOCKPILE) {
                            // "space_warning5.wav": no space in the stockpile
                            DAT_SFXState.playWAVSFX(s_space_warning5_wav_005a50b0);
                        }
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .storageMarketFailState
                            == Game::Player::Enums::SMFS_NO_SPACE_IN_GRANARY) {
                            // "space_warning4.wav": no space in the granary
                            DAT_SFXState.playWAVSFX(s_space_warning4_wav_005a5914);
                        }
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .storageMarketFailState
                            == Game::Player::Enums::SMFS_NO_SPACE_IN_ARMORY) {
                            // "space_warning6.wav": no space in the armory
                            DAT_SFXState.playWAVSFX(s_space_warning6_wav_005a5900);
                        }
                        return;
                    }
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_DRAWBRIDGE_CONTROL);
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].storageMarketFailState
                        = Game::Player::Enums::SMFS_NONE;
                } else if (button == 1) {
                    ResourceType const resource
                        = (ResourceType)DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                              .marketSelectedResourceType;
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[resource]
                        <= 0) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetStorageMarketFailState(
                            Game::Player::Enums::SMFS_NOT_ENOUGH_GOODS, resource);
                        // "space_warning7.wav": not enough goods
                        DAT_SFXState.playWAVSFX(s_space_warning7_wav_005a58ec);
                        return;
                    }
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_DRAWBRIDGE_CONTROL);
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].storageMarketFailState
                        = Game::Player::Enums::SMFS_NONE;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0 = button;
                DAT_GameSynchronyState.DAT_GameCommandParam1
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .marketSelectedResourceType;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_BUY_OR_SELL);
            }

        }
    }
}
}
