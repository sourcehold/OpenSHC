#include "../EditScenario.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_CopyOfScenarioGold.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace EditScenario {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BED80
            // FUNCTION: STRONGHOLDCRUSADER 0x004BEC10
            void MenuView_EditScenario_Prepare()
            {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "frontend_builder2.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder2_tgx_005a206c);
                DAT_MapPropertiesState.updateEventYearsAndCommitBuildingAvailability();
                DAT_CopyOfScenarioGold = DAT_GameState.mapAndTime.scenarioGold;
            }

        }
    }
}
}
