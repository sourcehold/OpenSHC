#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00429740
        // FUNCTION: STRONGHOLDCRUSADER 0x00429710
        void LobbyMenu::SetupSkirmishBalanceAndOrIntensity()
        {
            switch (DAT_GameSynchronyState.skirmishTechLevel) {
            case 0:
                DAT_GameSynchronyState.skirmishGameIntensityType = 1;
                DAT_GameSynchronyState.skirmishGameIntensityType2 = 0;
                DAT_GameSynchronyState.skirmishDefaultPopularity = 80;
                DAT_GameSynchronyState.skirmishUnknownSetting1[0] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[1] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[3] = 1;
                break;
            case 1:
                DAT_GameSynchronyState.skirmishGameIntensityType = 1;
                DAT_GameSynchronyState.skirmishGameIntensityType2 = 1;
                DAT_GameSynchronyState.skirmishDefaultPopularity = 80;
                DAT_GameSynchronyState.skirmishUnknownSetting1[0] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[1] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[3] = 1;
                break;
            case 2:
                DAT_GameSynchronyState.skirmishGameIntensityType = 2;
                DAT_GameSynchronyState.skirmishGameIntensityType2 = 1;
                DAT_GameSynchronyState.skirmishDefaultPopularity = 80;
                DAT_GameSynchronyState.skirmishUnknownSetting1[0] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[1] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[3] = 1;
                break;
            case 3:
                DAT_GameSynchronyState.skirmishGameIntensityType = 2;
                DAT_GameSynchronyState.skirmishGameIntensityType2 = 2;
                DAT_GameSynchronyState.skirmishDefaultPopularity = 80;
                DAT_GameSynchronyState.skirmishUnknownSetting1[0] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[1] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[3] = 1;
                break;
            case 4:
                DAT_GameSynchronyState.skirmishGameIntensityType = 3;
                DAT_GameSynchronyState.skirmishGameIntensityType2 = 3;
                DAT_GameSynchronyState.skirmishDefaultPopularity = 80;
                DAT_GameSynchronyState.skirmishUnknownSetting1[0] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[1] = 1;
                DAT_GameSynchronyState.skirmishUnknownSetting1[3] = 1;
                break;
            }

            switch (DAT_GameSynchronyState.skirmishGameIntensityType) {
            case 1:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishIntensityRelatedArray); ++i) {
                    DAT_GameSynchronyState.skirmishIntensityRelatedArray[i]
                        = DAT_RenderingDefinedData2
                              .SkirmishIntensityRelatedArray[0][DAT_GameSynchronyState.skirmishTechLevel][i];
                }
                break;
            case 2:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishIntensityRelatedArray); ++i) {
                    DAT_GameSynchronyState.skirmishIntensityRelatedArray[i]
                        = DAT_RenderingDefinedData2
                              .SkirmishIntensityRelatedArray[1][DAT_GameSynchronyState.skirmishTechLevel][i];
                }
                break;
            case 3:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishIntensityRelatedArray); ++i) {
                    DAT_GameSynchronyState.skirmishIntensityRelatedArray[i]
                        = DAT_RenderingDefinedData2
                              .SkirmishIntensityRelatedArray[2][DAT_GameSynchronyState.skirmishTechLevel][i];
                }
                break;
            }

            switch (DAT_GameSynchronyState.skirmishGameIntensityType2) {
            case 0:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1); ++i) {
                    DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1[i] = 0;
                }
                break;
            case 1:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1); ++i) {
                    DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1[i]
                        = DAT_RenderingDefinedData2
                              .SkirmishIntensityRelatedArray2[DAT_GameSynchronyState.skirmishTechLevel][i];
                }
                break;
            case 2:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1); ++i) {
                    DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1[i]
                        = DAT_RenderingDefinedData2
                              .SkirmishIntensityRelatedArray2[5 + DAT_GameSynchronyState.skirmishTechLevel][i];
                }
                break;
            case 3:
                for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1); ++i) {
                    DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1[i]
                        = DAT_RenderingDefinedData2
                              .SkirmishIntensityRelatedArray2[10 + DAT_GameSynchronyState.skirmishTechLevel][i];
                }
                break;
            }

            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
            DAT_GameSynchronyState.field_0x1072e8 = -1;
            DAT_GameSynchronyState.field_0x1072ec = -1;
        }

    }
}
}
