#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DWORD_00df3364.hpp"
#include "OpenSHC/Globals/INT_00df3368.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467030
            // FUNCTION: STRONGHOLDCRUSADER 0x00466E20
            void MenuItemActionHandler_BuildingAndStatusMenu_EngineerAndMonkPortraits(int unitType)
            {
                if (!DAT_EnoughGoldForRequestedUnit) {
                    return;
                }
                // armySize first: the other order swaps the two loads.
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].armySize
                        + DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].pendingRecruitCount
                    >= DAT_GameState.mapAndTime.armySizeLimit) {
                    return;
                }
                // The last argument (TRUE) only checks that a recruit is free; it converts nobody.
                if (DAT_UnitsState.nonEuroRecruit((Map::Units::UnitType)unitType,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_ENGINEERSGUILD]
                            .id,
                        DAT_GameSynchronyState.currentPlayerSlotID, TRUE)) {
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_BuildingsState.menuSelectedBuildingID;
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = unitType;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_RECRUIT_UNIT);
                    OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForLadderman();
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_BUTTON_CLICK_01);
                    // The unit answers when it differs from the last one clicked, or 8 seconds after that.
                    if (unitType != INT_00df3368 || timeGetTime() - DWORD_00df3364 > 8000) {
                        // One call per voice: choosing the file first loads it into a register instead.
                        if (unitType == Map::Units::UT_E_LADDER) {
                            // "ladder_s1.wav": "Okay, sir"
                            DAT_SFXState.playWAVSFX(s_ladder_s1_wav_005a4bb4);
                        } else {
                            // "engineer_s2.wav": "Your grace"
                            DAT_SFXState.playWAVSFX(s_engineer_s2_wav_005a4a94);
                        }
                        INT_00df3368 = unitType;
                        DWORD_00df3364 = timeGetTime();
                    }
                    return;
                }
                // Laddermen cost 4 gold, engineers 30, monks 10.
                // One arm per unit: a single condition would go on to test the other units.
                if (unitType == Map::Units::UT_E_LADDER) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[Game::Resources::RT_GOLD]
                        < 4) {
                        // "units_warning3.wav": "You do not have enough gold to train this unit"
                        DAT_SFXState.playWAVSFX(s_units_warning3_wav_005a58d8);
                        return;
                    }
                } else if (unitType == Map::Units::UT_E_ENGINEER) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[Game::Resources::RT_GOLD]
                        < 30) {
                        // "units_warning3.wav": "You do not have enough gold to train this unit"
                        DAT_SFXState.playWAVSFX(s_units_warning3_wav_005a58d8);
                        return;
                    }
                } else if (unitType == Map::Units::UT_E_MONK) {
                    if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[Game::Resources::RT_GOLD]
                        < 10) {
                        // "units_warning3.wav": "You do not have enough gold to train this unit"
                        DAT_SFXState.playWAVSFX(s_units_warning3_wav_005a58d8);
                        return;
                    }
                }
                // "other_warning5.wav": "Recruits needed sire"
                DAT_SFXState.playWAVSFX(s_other_warning5_wav_005a58c4);
            }

        }
    }
}
}
