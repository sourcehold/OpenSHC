#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace BuildingMenus {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043AB10
        // FUNCTION: STRONGHOLDCRUSADER 0x0043A8D0
        void RenderBuildingMenu_RecruitingBuilding()
        {
            DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
        }

    }
}
}
