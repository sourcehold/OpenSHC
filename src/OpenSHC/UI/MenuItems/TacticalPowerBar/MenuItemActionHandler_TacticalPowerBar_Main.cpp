#include "../TacticalPowerBar.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TacticalPowersHelpTextDisplayBool.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA3E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA050
        void TacticalPowerBar::MenuItemActionHandler_TacticalPowerBar_Main(int tacticalPower)
        {
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                && DAT_GameState.mapAndTime.skirmishNoRushTicks != 0) {
                return;
            }
            int const barLevel
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].tacticalPowersBarLevel;
            DAT_MouseState.resetMouseButtonStates();
            if (barLevel < (tacticalPower + 1) * 636
                || DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID
                    != 0) {
                return;
            }
            if (DAT_TacticalPowersHelpTextDisplayBool) {
                DAT_MissionDefinedData.tacticalPowersHelpTextCountdown = 0;
                DAT_TacticalPowersHelpTextDisplayBool = false;
            }
            if (tacticalPower == 5) {
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_GameSynchronyState.currentPlayerSlotID;
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 5;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = 0;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ACTIVATE_TACTICAL_POWERS);
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_GOLD_PLUS_8K);
                return;
            }
            DAT_TileMapState.activeTacticalPower = tacticalPower;
            DAT_TileMapState.unitSelectionMode = 5;
            switch (tacticalPower) {
            case 2:
            case 3:
            case 4:
            case 6:
            case 13:
            case 16:
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_ARMY_CHARGE);
                return;
            case 1:
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_CHAPEL_BELL);
                return;
            case 7:
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_TOWER_SMASH);
            }
        }

    }
}
}
