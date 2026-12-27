#include "../NewMapMaptype.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F310
        // FUNCTION: STRONGHOLDCRUSADER 0x0042F2B0
        void NewMapMaptype::MenuItemActionHandler_NewMapMaptype_Buttons(int button)
        {
            if (DAT_MenuTextInputState.currentModalDialog == UI::Enums::MMT_NO_MENU
                && DAT_MenuModalComposition1.activeModalDialogID == UI::Enums::MMT_NONE) {
                switch (button) {
                case 1:
                    DAT_MapPropertiesState.SEC_U3_MapType2_1 = Map::MT_JUST_BUILD;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPSIZE, 0);
                    return;
                case 2:
                    DAT_MapPropertiesState.SEC_U3_MapType2_1 = Map::MT_INVASION;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPSIZE, 0);
                    return;
                case 3:
                    OpenSHC::UI::MenuItems::NewMapMaptype::InitializeBasicMap();
                    DAT_GameCore.U2_mapType_singleOrMulti = 1;
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPSIZE, 0);
                    for (int playerSlot = 0; playerSlot < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor);
                        ++playerSlot) {
                        DAT_BlendingDefinedData.PlayerSlotUnitColor[playerSlot]
                            = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[playerSlot];
                    }
                    return;
                case 7:
                    DAT_GameCore.switchToMenuView(UI::Enums::MVT_CUSTOM_SCENARIOS, 0);
                }
            }
        }

    }
}
}
