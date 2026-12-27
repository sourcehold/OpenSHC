#include "../HistoricCampaignSelect.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004257D0
        // FUNCTION: STRONGHOLDCRUSADER 0x00425720
        void HistoricCampaignSelect::MenuItemActionHandler_HistoricCampaignSelect_Main(int button)
        {
            switch (button) {
            case 1:
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty;
                DAT_GameCore.gameSuspended = 0;
                DAT_GameCore.missionNumber1to20 = 1;
                DAT_GameCore.historicCampaignNumber = 1;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_SELECT, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 2:
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty;
                DAT_GameCore.gameSuspended = 0;
                DAT_GameCore.missionNumber1to20 = 6;
                DAT_GameCore.historicCampaignNumber = 2;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_SELECT, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 3:
                DAT_GameCore.gameSuspended = 0;
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty;
                DAT_GameCore.missionNumber1to20 = 11;
                DAT_GameCore.historicCampaignNumber = 3;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_SELECT, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 4:
                DAT_GameCore.gameSuspended = 0;
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty;
                DAT_GameCore.missionNumber1to20 = 16;
                DAT_GameCore.historicCampaignNumber = 4;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_SELECT, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 5:
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_MAIN_MENU, 0);
            }
        }

    }
}
}
