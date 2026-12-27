#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B1EA0
        // FUNCTION: STRONGHOLDCRUSADER 0x004B1D30
        void RenderPlayerPingDisplayElement(int posX, int posY, DWORD elementState)
        {
            if ((DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY)
                || (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER)) {
                OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                    OpenSHC::UI::Enums::DEID_PLAYER_PING, 0);
                return;
            }
            // the original calls timeGetTime here and drops the result
            timeGetTime();
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(posX, posY, 120, 192);
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            int playerID = 1;
            // an int* over the lag entries, set before yPosition and compared as int (jl), as the original does
            int* average = &DAT_GameSynchronyState.connectionLagInfoArray[1].average2;
            int yPosition = posY + 18;
            for (; (int)average < (int)&DAT_GameSynchronyState.connectionLagInfoArray[9].average2; average += 9) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                    DAT_TextManagerObject.renderNumberWithShadow(playerID, posX + 24, yPosition,
                        OpenSHC::Text::TTA_LEFT,
                        DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]], 0,
                        18, FALSE, 0);
                    if (playerID != DAT_GameSynchronyState.currentPlayerSlotID) {
                        DAT_TextManagerObject.renderNumberWithShadow(*average * 2, posX + 76, yPosition,
                            OpenSHC::Text::TTA_RIGHT,
                            DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]],
                            0, 18, FALSE, 0);
                        // "ms"
                        DAT_TextManagerObject.renderInGameTextWithShadow(s_ms_005a77d4, posX + 76, yPosition,
                            OpenSHC::Text::TTA_LEFT,
                            DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]],
                            0, 18, FALSE, 0);
                    }
                }
                ++playerID;
                yPosition += 20;
            }
        }

    }
}
}
