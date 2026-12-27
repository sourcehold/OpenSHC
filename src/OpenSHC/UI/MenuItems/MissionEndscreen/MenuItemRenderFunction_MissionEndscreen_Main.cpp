#include "../MissionEndscreen.func.hpp"

#include "OpenSHC/UI/Drawing/ButtonGmData.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"

#include "OpenSHC/Globals/CHAR_00eb0e44.hpp"
#include "OpenSHC/Globals/DAT_00eb9af8.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_FinalResultsOrderByColumn.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UIButtonDefinedData.hpp"
#include "OpenSHC/Globals/INT_00ec082c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D70B0
        // FUNCTION: STRONGHOLDCRUSADER 0x004D6D20
        void MissionEndscreen::MenuItemRenderFunction_MissionEndscreen_Main(int buttonID)
        {
            DAT_ButtonUnknownZero = TRUE;
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                return;
            }
            DAT_ButtonUnknownZero = FALSE;
            if (CHAR_00eb0e44 != 0 && (buttonID == -100 || buttonID == -101)) {
                return;
            }
            if (buttonID == -2) {
                return;
            }
            // tabs -100 and -101: the selected one (0 or 2 for -100, 1 or 3 for -101) is drawn pressed
            if ((buttonID == -100 && (INT_00ec082c == 0 || INT_00ec082c == 2))
                || (buttonID == -101 && (INT_00ec082c == 1 || INT_00ec082c == 3))) {
                DAT_ButtonUnknownZero = TRUE;
                DAT_ButtonCurrentlyInteracting = FALSE;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGM(
                    (OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                        .gmId_0x0,
                    DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].getPictureNumberInGm(FALSE)
                        + 2,
                    DAT_ButtonX, DAT_ButtonY);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                return;
            }
            if (buttonID >= 0 && buttonID <= 15) {
                // the results table's column headers: the one the table is sorted by is drawn pressed
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_00eb9af8 = buttonID;
                }
                if (buttonID == DAT_FinalResultsOrderByColumn) {
                    DAT_ButtonCurrentlyInteracting = TRUE;
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    if (DAT_FinalResultsOrderByColumn < 13) {
                        DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData
                                                                 .ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                                                                 .gmId_0x0,
                            DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                                    .getPictureNumberInGm(TRUE)
                                + 14,
                            DAT_ButtonX, DAT_ButtonY);
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                        return;
                    }
                    DAT_TextureRenderCoreObject.renderGM(
                        (OpenSHC::DE::SHCDE::eGM)DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex]
                            .gmId_0x0,
                        DAT_UIButtonDefinedData.ButtonGmDataArray[DAT_CurrentButtonGmDataIndex].getPictureNumberInGm(
                            TRUE)
                            + 1,
                        DAT_ButtonX, DAT_ButtonY);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    return;
                }
            }
            if (DAT_ButtonCurrentlyInteracting) {
                switch (buttonID) {
                case -10:
                    DAT_00eb9af8 = 17;
                    break;
                case -1:
                    DAT_00eb9af8 = 16;
                    break;
                }
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
        }

    }
}
}
