// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048ADC0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048ACB0
    void Commands::CommandSwitchTeams()
    {
        // a player's slot (two bytes) and what is asked for it (one byte)
        DAT_GameSynchronyState.DAT_CommandSize = 3;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        // FALSE before the plan is tested, as in the original: the flag shares its register with the constant 0
        // (declared above its test, or as one const expression, it loses the match under /GL too)
        BOOLEnum canSwitch = FALSE;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        // both parameters are received into the same four bytes, as in the original
        int received;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&received, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = (short)received;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&received, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = (char)received;
        // one entry per team number, 1 to 8 (entry 0 is not used)
        int teamCounts[9];
        // 0: the sender asks the player in parameter 0 for an alliance; only that player's machine shows it
        if (DAT_GameSynchronyState.DAT_GameCommandParam1 == 0) {
            if (DAT_GameSynchronyState.DAT_GameCommandParam0 != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            // zeroed before the clears, here and in request 1, as in the original (declared above its counting
            // loop, either one loses the match)
            int teamCount = 0;
            for (int team = 1; team < countof(teamCounts); ++team) {
                teamCounts[team] = 0;
            }
            for (int slot = 1; slot < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++slot) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[slot] != -1) {
                    teamCounts[DAT_GameState.mapAndTime.playerTeams[slot]]++;
                }
            }
            for (int team = 1; team < countof(teamCounts); ++team) {
                if (teamCounts[team] != 0) {
                    teamCount++;
                }
            }
            // shown with more than two teams in the game, or when the team numbered like the sender's slot doesn't
            // hold exactly one player
            if (teamCount > 2 || teamCounts[DAT_GameSynchronyState.protocolInvokerPlayerID] != 1) {
                DAT_GameSynchronyState.allianceRequestTime[DAT_GameSynchronyState.protocolInvokerPlayerID]
                    = timeGetTime();
                // "wishes to become an ally."
                _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 37));
                DAT_GameSynchronyState.addChatMessageToDisplayList(DAT_GameSynchronyState.protocolInvokerPlayerID, 0);
            }
            return;
        }
        // 2: the sender leaves its team and takes the first team that no player is in
        if (DAT_GameSynchronyState.DAT_GameCommandParam1 == 2) {
            for (int team = 1; team < countof(teamCounts); ++team) {
                teamCounts[team] = 0;
            }
            // here an entry only marks that its team has a player
            for (int slot = 1; slot < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++slot) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[slot] != -1) {
                    teamCounts[DAT_GameState.mapAndTime.playerTeams[slot]] = 1;
                }
            }
            for (int team = 1; team < countof(teamCounts); ++team) {
                if (teamCounts[team] == 0) {
                    DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.protocolInvokerPlayerID] = team;
                    break;
                }
            }
            // "has cancelled the alliance"
            _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 39));
            DAT_GameSynchronyState.addChatMessageToDisplayList(DAT_GameSynchronyState.protocolInvokerPlayerID, 0);
            return;
        }
        if (DAT_GameSynchronyState.DAT_GameCommandParam1 != 1) {
            return;
        }
        // 1: the player in parameter 0 joins the sender's team, if each of the two is alone in its team and the
        // same count test as for request 0 holds, here for parameter 0's slot
        int teamCount = 0;
        for (int team = 1; team < countof(teamCounts); ++team) {
            teamCounts[team] = 0;
        }
        for (int slot = 1; slot < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++slot) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[slot] != -1) {
                teamCounts[DAT_GameState.mapAndTime.playerTeams[slot]]++;
            }
        }
        for (int team = 1; team < countof(teamCounts); ++team) {
            if (teamCounts[team] != 0) {
                teamCount++;
            }
        }
        if (teamCount > 2 || teamCounts[DAT_GameSynchronyState.DAT_GameCommandParam0] != 1) {
            canSwitch = TRUE;
        }
        if (DAT_GameSynchronyState.countPlayersInSameTeam(DAT_GameSynchronyState.DAT_GameCommandParam0) > 1) {
            return;
        }
        if (DAT_GameSynchronyState.countPlayersInSameTeam(DAT_GameSynchronyState.protocolInvokerPlayerID) > 1) {
            return;
        }
        if (!canSwitch) {
            return;
        }
        DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.DAT_GameCommandParam0]
            = DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.protocolInvokerPlayerID];
        // "has joined with"
        _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 38));
        DAT_GameSynchronyState.addChatMessageToDisplayList(
            DAT_GameSynchronyState.DAT_GameCommandParam0, DAT_GameSynchronyState.protocolInvokerPlayerID);
    }

}
}
