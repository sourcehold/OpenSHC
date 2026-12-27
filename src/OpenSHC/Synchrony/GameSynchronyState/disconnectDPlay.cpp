#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E410
    // FUNCTION: STRONGHOLDCRUSADER 0x0047E240
    void GameSynchronyState::disconnectDPlay()
    {
        DAT_MouseState.waitCursorToggle = 1;
        OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
        this->clearSessionsList();
        // The original reads the provider and modem lists through the global instance, not this.
        for (int provider = 0; provider < this->scrollBarItemCount; ++provider) {
            OS::_free_base((void*)DAT_GameSynchronyState.providerNames[provider]);
            GlobalUnlock(GlobalHandle(DAT_GameSynchronyState.guids[provider]));
            GlobalFree(GlobalHandle(DAT_GameSynchronyState.guids[provider]));
            DAT_GameSynchronyState.providerNames[provider] = NULL;
            DAT_GameSynchronyState.guids[provider] = NULL;
        }
        // Reset here and again at the end, as the original does.
        this->scrollBarItemCount = 0;
        for (int modem = 0; modem < this->modemScrollbarCount; ++modem) {
            OS::_free_base(DAT_GameSynchronyState.stringPointerArray[modem]);
        }
        this->modemScrollbarCount = 0;
        if (this->DPLAYX_4A != NULL) {
            // Message ID 0 cancels every pending message.
            this->DPLAYX_4A->CancelMessage(0, 0);
            this->DPLAYX_4A->DestroyPlayer(this->DPLAYX_PlayerHandle);
            this->DPLAYX_4A->Close();
            this->DPLAYX_4A = NULL;
        }
        if (this->DPLAYX_LOBBY != NULL) {
            this->DPLAYX_LOBBY->Release();
            this->DPLAYX_LOBBY = NULL;
        }
        if (this->DPLAYX_Connection != NULL) {
            GlobalUnlock(GlobalHandle(this->DPLAYX_Connection));
            GlobalFree(GlobalHandle(this->DPLAYX_Connection));
            this->DPLAYX_Connection = NULL;
        }
        this->scrollBarItemCount = 0;
        this->currentGameMode = Game::GM_SOLITARY;
        this->DAT_GameHalted = 0;
        this->syncStatus = 0;
        this->isDesyncDetected = 0;
        this->useTCPIP = FALSE;
        this->quitGameVoteState = 0;
        this->isSaveInProgress = 0;
        DAT_MouseState.waitCursorToggle = 0;
    }

}
}
