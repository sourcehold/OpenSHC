#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042B4F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042B4C0
        void LobbyMenu::MenuItemRenderFunction_LobbyMenu_MapSelectTable(int row)
        {
            if (OpenSHC::UI::MenuItems::LobbyMenu::AModalDialogIsActiveButIsNotQuitting()) {
                return;
            }
            // TRUE for the host while an AI setup dialog is open (no flag: quick_diff 0.9781 -> 0.9607)
            BOOLEnum const aiSetupOpen
                = DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE
                || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT
                || DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT;
            if (aiSetupOpen) {
                DAT_ButtonUnknownZero = TRUE;
            }
            if (!aiSetupOpen || !DAT_GameSynchronyState.isHost) {
                DAT_ButtonUnknownZero = FALSE;
            }
            // for a guest, -1 marks another map than the host's and 1 the host's map
            int hostMap = 0;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            if (!DAT_GameSynchronyState.isHost) {
                hostMap = -1;
                DAT_ButtonCurrentlyInteracting = FALSE;
                if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row
                        < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber
                    && OpenSHC::OS::__stricmp(
                           DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_MenuTextInputState
                                   .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]),
                           DAT_GameSynchronyState.mapName)
                        == 0) {
                    hostMap = 1;
                    DAT_PencilRenderCore.drawTableCellBackground(TRUE, row, DAT_ButtonBackgroundBlendStrength);
                } else {
                    DAT_PencilRenderCore.drawTableCellBackground(FALSE, row, DAT_ButtonBackgroundBlendStrength);
                }
            } else {
                DAT_PencilRenderCore.drawTableCellBackground(
                    row == DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected, row,
                    DAT_ButtonBackgroundBlendStrength);
            }
            if (DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row
                >= DAT_GameSynchronyState.DAT_MapSelectionTotalNumber) {
                return;
            }
            int iconsWidth = 0;
            uint color;
            if (DAT_GameSynchronyState.mapAvailabilityArray[DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]]
                <= 0) {
                color = OpenSHC::Rendering::Colors::COL_7F7F7F;
            } else if ((row == DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected || DAT_ButtonCurrentlyInteracting
                           || hostMap == 1)
                && hostMap >= 0) {
                color = OpenSHC::Rendering::Colors::COL_CCFAFF;
            } else {
                color = OpenSHC::Rendering::Colors::COL_C2F0EB;
            }
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_GameSynchronyState.mapPlayerCountArray[DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]],
                DAT_ButtonX + 8, DAT_ButtonY + 3, OpenSHC::Text::TTA_LEFT, color, 18, FALSE,
                (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            if (DAT_GameSynchronyState.mapBalanceArray[DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]]
                != 0) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 210,
                    DAT_ButtonX + 24, DAT_ButtonY + 5, DAT_ButtonBackgroundBlendStrength);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                iconsWidth = 20;
            }
            // declared once for both calls (at each call: quick_diff 0.9781 -> 0.9649)
            int descriptionGroup;
            if (DAT_GameSynchronyState.mapU4Int0_2Array[DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]]
                != 0) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 394,
                    DAT_ButtonX + 24 + iconsWidth, DAT_ButtonY + 5, DAT_ButtonBackgroundBlendStrength);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // The file name in a local (as an argument: quick_diff 0.9781 -> 0.9518)
                char* const loadedName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_MenuTextInputState
                        .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]);
                char* const mapName = OpenSHC::Global::GetStringBasedOnHardcodedMaps(loadedName, &descriptionGroup);
                DAT_TextManagerObject.isSingleLineMode = 1;
                DAT_TextManagerObject.renderMultilineText(mapName, DAT_ButtonX + 44 + iconsWidth, DAT_ButtonY + 3,
                    150 - iconsWidth, color, 18, (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
                return;
            }
            char* const loadedName = DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(DAT_MenuTextInputState
                    .DAT_ArrayOfMapIndices[DAT_GameSynchronyState.DAT_MapSelectionScrollOffset + row]);
            char* const mapName = OpenSHC::Global::GetStringBasedOnHardcodedMaps(loadedName, &descriptionGroup);
            DAT_TextManagerObject.isSingleLineMode = 1;
            DAT_TextManagerObject.renderMultilineText(mapName, DAT_ButtonX + 24 + iconsWidth, DAT_ButtonY + 3,
                170 - iconsWidth, color, 18, (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
        }

    }
}
}
