#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DWORD_00df336c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467170
            // FUNCTION: STRONGHOLDCRUSADER 0x00466F60
            void MenuItemActionHandler_BuildingAndStatusMenu_TunnelerPortrait(int unitType)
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
                // The last argument (1) only checks that a recruit is free; it converts nobody.
                if (DAT_UnitsState.nonEuroRecruit((Map::Units::UnitType)unitType,
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[Game::Player::Enums::BEIE_TUNNELERSGUILD]
                            .id,
                        DAT_GameSynchronyState.currentPlayerSlotID, 1)
                    != 0) {
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = unitType;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_RECRUIT_UNIT);
                    OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForTunneler();
                    DAT_SFXState.scheduleSFX(Audio::SFX::SEID_BUTTON_CLICK_01);
                    // The tunneler answers at most every eight seconds.
                    if (timeGetTime() - DWORD_00df336c > 8000) {
                        // "tunnel_s2.wav": "Yeeeess?"
                        DAT_SFXState.playWAVSFX(s_tunnel_s2_wav_005a4ab4);
                        DWORD_00df336c = timeGetTime();
                    }
                    return;
                }
                // A tunneler costs 30 gold (CheckIfEnoughGoldForTunneler uses the same number).
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                        .currentResources[Game::Resources::RT_GOLD]
                    < 30) {
                    // "units_warning3.wav": "You do not have enough gold to train this unit"
                    DAT_SFXState.playWAVSFX(s_units_warning3_wav_005a58d8);
                    return;
                }
                // "other_warning5.wav": "Recruits needed sire"
                DAT_SFXState.playWAVSFX(s_other_warning5_wav_005a58c4);
            }

        }
    }
}
}
