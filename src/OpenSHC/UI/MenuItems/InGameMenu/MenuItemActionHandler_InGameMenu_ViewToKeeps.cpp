#include "../InGameMenu.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DWORD_00b98410.hpp"
#include "OpenSHC/Globals/INT_00b9840c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004337E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004335A0
        void InGameMenu::MenuItemActionHandler_InGameMenu_ViewToKeeps(int unused)
        {
            if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            // two wheel steps within a second count as one move: down views the next keep, up the own keep
            DWORD const now = timeGetTime();
            if (now - DWORD_00b98410 > 1000) {
                DWORD_00b98410 = now;
                INT_00b9840c = 0;
            }
            if (DAT_MouseState.scrollEventData == 7) {
                if (INT_00b9840c < 0) {
                    INT_00b9840c = 0;
                }
                ++INT_00b9840c;
                if (INT_00b9840c == 2) {
                    DWORD_00b98410 = now;
                    INT_00b9840c = 0;
                    // the keep after the one viewed last, counting the map's keeps from 1
                    int keepNumber = 1;
                    int tileIndex = -1;
                    for (int i = 0; i < countof(DAT_GameState.mapAndTime.playerKeepTile); ++i) {
                        if (DAT_GameState.mapAndTime.playerKeepTile[i] > -1) {
                            if (keepNumber == DAT_GameCore.viewedKeepIndex) {
                                tileIndex = i;
                            }
                            ++keepNumber;
                        }
                    }
                    if (tileIndex == -1) {
                        int const keep = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                             .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                             .id;
                        if (keep != 0) {
                            DAT_ViewportRenderState.focusOnCoordinate(
                                DAT_BuildingsState.buildings[keep].x + 2, DAT_BuildingsState.buildings[keep].y + 2);
                        }
                    } else {
                        DAT_ViewportRenderState.focusOnTile(DAT_GameState.mapAndTime.playerKeepTile[tileIndex]);
                    }
                    ++DAT_GameCore.viewedKeepIndex;
                    if (DAT_GameCore.viewedKeepIndex >= keepNumber) {
                        DAT_GameCore.viewedKeepIndex = 0;
                    }
                }
            }
            if (DAT_MouseState.scrollEventData != 8) {
                return;
            }
            if (INT_00b9840c > 0) {
                INT_00b9840c = 0;
            }
            --INT_00b9840c;
            if (INT_00b9840c != -2) {
                return;
            }
            DWORD_00b98410 = now;
            int const keep = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                 .id;
            INT_00b9840c = 0;
            if (keep != 0) {
                DAT_ViewportRenderState.focusOnCoordinate(
                    DAT_BuildingsState.buildings[keep].x + 2, DAT_BuildingsState.buildings[keep].y + 2);
            }
        }

    }
}
}
