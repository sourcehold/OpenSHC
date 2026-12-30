#include "../EditorMapTypeQuickChange.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace EditorMapTypeQuickChange {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC1B0
            // FUNCTION: STRONGHOLDCRUSADER 0x004AC040
            void MenuItemRenderFunction_EditorMapTypeQuickChange_Main(int button)
            {
                // The button of the map's current setting is drawn pressed; hovering only changes the text colour.
                BOOLEnum const hovered = DAT_ButtonCurrentlyInteracting;
                DAT_ButtonCurrentlyInteracting = FALSE;
                if (button < 3) {
                    // 0 to 2: editable, playable, mission
                    if (button == DAT_GameCore.U3_mapLockedState) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                    }
                } else if (button < 7) {
                    // 3 to 6: siege, invasion, economic, just build
                    if (button == DAT_MapPropertiesState.SEC_U3_MapType2_1 + 3) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                    }
                } else if (button >= 20) {
                    // 20 to 23: the map's size
                    switch (button) {
                    case 20:
                        if (DAT_TileMapState.mapSize == OpenSHC::Map::MC_MAP_SIZE_160) {
                            DAT_ButtonCurrentlyInteracting = TRUE;
                        }
                        break;
                    case 21:
                        if (DAT_TileMapState.mapSize == OpenSHC::Map::MC_MAP_SIZE_200) {
                            DAT_ButtonCurrentlyInteracting = TRUE;
                        }
                        break;
                    case 22:
                        if (DAT_TileMapState.mapSize == OpenSHC::Map::MC_MAP_SIZE_300) {
                            DAT_ButtonCurrentlyInteracting = TRUE;
                        }
                        break;
                    case 23:
                        if (DAT_TileMapState.mapSize == OpenSHC::Map::MC_MAP_SIZE_400) {
                            DAT_ButtonCurrentlyInteracting = TRUE;
                        }
                        break;
                    }
                } else if (button == 12) {
                    // King of the Hill: only on a multiplayer map, where it is drawn at all
                    if (DAT_GameCore.U2_mapType_singleOrMulti == 0) {
                        return;
                    }
                    if (DAT_GameCore.mapU4Int0) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                    }
                } else if (button == 10) {
                    if (DAT_GameCore.U2_mapType_singleOrMulti == 0) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                    }
                } else if (button == 11) {
                    if (DAT_GameCore.U2_mapType_singleOrMulti >= 1) {
                        DAT_ButtonCurrentlyInteracting = TRUE;
                    }
                }
                AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
                // ""
                char const* text = S__005A5339;
                switch (button) {
                case 0:
                    // "Editable"
                    text = S_EDITABLE_005A7660;
                    break;
                case 1:
                    // "Playable"
                    text = S_PLAYABLE_005A7654;
                    break;
                case 2:
                    // "Mission"
                    text = S_MISSION_005A764C;
                    break;
                case 3:
                    // "Siege"
                    text = S_SIEGE_005A7644;
                    break;
                case 4:
                    // "Invasion"
                    text = S_INVASION_005A7638;
                    break;
                case 5:
                    // "Economic"
                    text = S_ECONOMIC_005A762C;
                    break;
                case 6:
                    // "Just Build"
                    text = S_JUST_BUILD_005A7620;
                    break;
                case 10:
                    // "Single"
                    text = S_SINGLE_005A7618;
                    break;
                case 11:
                    // "Multi"
                    text = S_MULTI_005A7610;
                    break;
                case 12:
                    // "King of the Hill"
                    text = S_KING_OF_THE_HILL_005A75FC;
                    break;
                case 20:
                    // "160x160"
                    text = S_160X160_005A75F4;
                    break;
                case 21:
                    // "200x200"
                    text = S_200X200_005A75EC;
                    break;
                case 22:
                    // "300x300"
                    text = S_300X300_005A75E4;
                    break;
                case 23:
                    // "400x400"
                    text = S_400X400_005A75DC;
                    break;
                }
                // two calls, one per colour (one call with a colour local: 100.0% -> 88.0%)
                if (hovered) {
                    DAT_TextManagerObject.renderTextToScreen(text, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 4,
                        OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                    return;
                }
                DAT_TextManagerObject.renderTextToScreen(text, DAT_ButtonW / 2 + DAT_ButtonX, DAT_ButtonY + 4,
                    OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 17, FALSE, 0);
            }

        }
    }
}
}
