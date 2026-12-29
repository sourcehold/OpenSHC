#pragma warning(disable : 4996)

#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Game::GameMode;
    using Synchrony::GameCommandType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048C770
    // FUNCTION: STRONGHOLDCRUSADER 0x0048C660
    void GameSynchronyState::queueSynchronizedAutosaveProtocol()
    {
        if (this->currentGameMode != Game::GM_SOLITARY && this->currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
            && this->isHost && this->skirmishAutoSaveEveryMinutes && this->timeSkirmishGameStart) {
            BOOLEnum _inGameMenu = DAT_GameCore.getAreWeInAInGameMenu();
            if (_inGameMenu && !this->syncStatus && !this->isSaveInProgress) {
                DWORD _now = timeGetTime();
                int _elapsed = _now - this->timeSkirmishGameStart;
                if (_elapsed > this->skirmishAutoSaveEveryMinutes * 60000) {
                    this->lastAutoSaveTime = _now;
                    this->timeSkirmishGameStart = _now;
                    // The macro expands to the literal, so this keeps the match that the
                    // s_autosave_005a74b4 *global* from string-literals.hpp costs (100% -> 62.2%).
                    _tcscpy(DAT_GameSynchronyState.shortMapName, TEXT(S_AUTOSAVE_005A74B4));
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_GameCore.mapTimeInTicks;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_GameSynchronyState.computeUnitsHash();
                    DAT_GameSynchronyState.DAT_GameCommandParam2 = 1;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SAVE);
                }
            }
        }
    }

}
}
