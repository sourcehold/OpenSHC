#include "../DeleteGameRecord.func.hpp"

#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/UI/MenuItems/RankingGames.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00ed2788.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace DeleteGameRecord {

            using OpenSHC::UI::Enums::MenuModalType;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA0F0
            // FUNCTION: STRONGHOLDCRUSADER 0x004D9D60
            void MenuItemActionHandler_DeleteGameRecord_Main(int action)
            {
                if (action == 22) {
                    OpenSHC::Game::Skirmish::SkirmishLeaderboard_DeleteEntry(DAT_00ed2788);
                    OpenSHC::UI::MenuItems::RankingGames::Skirmish_PrepareLeaderboardView();
                }
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            }

        }
    }
}
}
