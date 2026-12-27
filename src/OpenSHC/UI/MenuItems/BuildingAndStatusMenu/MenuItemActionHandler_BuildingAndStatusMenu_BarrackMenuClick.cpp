#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/MissingResourceState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/ResourceLackSFX.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/EuroRecruitableState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00df3374.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MissingResourceState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TroopDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WavEuropeanUnitRecruitment.hpp"
#include "OpenSHC/Globals/DWORD_00df3370.hpp"
#include "OpenSHC/Globals/DWORD_00df3378.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Map::Units::EuroRecruitableState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467500
        // FUNCTION: STRONGHOLDCRUSADER 0x004672F0
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_BarrackMenuClick(int unitType)
        {
            EuroRecruitableState const permission
                = OpenSHC::UI::MenuItems::BuildingAndStatusMenu::GetEuroUnitRecruitState(unitType);
            if (permission == OpenSHC::Map::Units::ERS_CAN_RECRUIT) {
                if (DAT_UnitsState.euroRecruit(unitType,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                            .id,
                        DAT_GameSynchronyState.currentPlayerSlotID, 1)
                    != 0) {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = unitType;
                    DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_RECRUIT_UNIT);
                    OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetEnoughGoldForRequestedUnitToTrue();
                    DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_BUTTON_CLICK_01);
                    DWORD const now = timeGetTime();
                    // the unit's own voice line, unless the same unit was clicked less than 8 seconds ago; near the
                    // army limit the genie speaks instead, at most every 30 seconds
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].armySize
                                + DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .pendingRecruitCount
                            >= DAT_GameState.mapAndTime.armySizeLimit * 9 / 10
                        && now - DWORD_00df3378 > 30000) {
                        if (DAT_GameCore.genieVoiceActive) {
                            // "Genie_27.wav": "Your army is approaching its maximum size"
                            DAT_SFXState.playWAVSFX(s_Genie_27_wav_005a599c);
                        }
                        unitType = DAT_00df3374;
                        DWORD_00df3370 = now;
                        DWORD_00df3378 = now;
                    }
                    if (unitType == DAT_00df3374 && now - DWORD_00df3370 <= 8000) {
                        return;
                    }
                    DAT_SFXState.playWAVSFX(
                        DAT_WavEuropeanUnitRecruitment[unitType - OpenSHC::Map::Units::UT_E_ARCHER]);
                    DAT_00df3374 = unitType;
                    DWORD_00df3370 = now;
                    return;
                }
            } else {
                int cost = DAT_TroopDefinedData.BarracksUnitCost[unitType - OpenSHC::Map::Units::UT_E_ARCHER];
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                    && DAT_GameSynchronyState.skirmishTroopsCostGold == 0) {
                    cost = 0;
                }
                if (permission == OpenSHC::Map::Units::ERS_UNABLE_BECAUSE_MAX_ARMY) {
                    if (DAT_GameCore.genieVoiceActive) {
                        // "Genie_26.wav": "Your army is at its maximum size"
                        DAT_SFXState.playSpeechSFXFile((char*)s_Genie_26_wav_005a598c);
                    }
                    return;
                }
                if (permission == OpenSHC::Map::Units::ERS_UNABLE_MISSING_PEASANTS) {
                    // "other_warning5.wav": "Recruits needed sire"
                    DAT_SFXState.playWAVSFX(s_other_warning5_wav_005a58c4);
                    return;
                }
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    < cost) {
                    DAT_MissingResourceState.playResourceLackSFX(1, OpenSHC::Audio::SFX::RLSFX_GOLD);
                    return;
                }
                if (permission == OpenSHC::Map::Units::ERS_CAN_NOT_RECRUIT) {
                    // "other_warning6.wav": "Weapons needed sire"
                    DAT_SFXState.playWAVSFX(s_other_warning6_wav_005a5978);
                }
                return;
            }
            // the recruit failed: 1 for the gold, 2 for the weapons, 3 for the peasants
            if (DAT_UnitsState.euroUnitAcquisitionFailReason == 1) {
                DAT_MissingResourceState.playResourceLackSFX(1, OpenSHC::Audio::SFX::RLSFX_GOLD);
                return;
            }
            if (DAT_UnitsState.euroUnitAcquisitionFailReason == 2) {
                // "other_warning6.wav": "Weapons needed sire"
                DAT_SFXState.playWAVSFX(s_other_warning6_wav_005a5978);
                return;
            }
            if (DAT_UnitsState.euroUnitAcquisitionFailReason == 3) {
                // "other_warning5.wav": "Recruits needed sire"
                DAT_SFXState.playWAVSFX(s_other_warning5_wav_005a58c4);
            }
        }

    }
}
}
