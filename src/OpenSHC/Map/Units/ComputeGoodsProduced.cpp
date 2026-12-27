#include "../Units.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00531190
    // FUNCTION: STRONGHOLDCRUSADER 0x00530D70
    int Units::ComputeGoodsProduced(int unitID, int goodsCount, BOOLEnum boost)
    {
        int productivity = DAT_GameState.playerDataArray[DAT_UnitsState.units[unitID].owner].fearFactorProductivity;
        DAT_UnitsState.units[unitID].productivityDiv100 = 0;
        // Lowered productivity means more breaks, not fewer goods.
        if (productivity <= 100) {
            productivity = 100;
        }
        // Every mode but solitary boosts productivity.
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY && boost) {
            productivity += OpenSHC::Map::Units::GDPB_NON_SOLITARY_PRODUCTIVITY;
        }
        // Fractional bonus goods are kept as a percentage and added next time.
        // the original multiplies by 100 and divides by 100 again (without: quick_diff 0.9737 -> 0.4058)
        int const bonusPercentage
            = (productivity - 100) * goodsCount * 100 / 100 + DAT_UnitsState.units[unitID].productivityMod100;
        // a variable, so one idiv gives quotient and remainder (a literal 100: quick_diff 0.9737 -> 0.7561)
        int divisor = 100;
        DAT_UnitsState.units[unitID].productivityDiv100 = bonusPercentage / divisor;
        DAT_UnitsState.units[unitID].productivityMod100 = bonusPercentage % divisor;
        return DAT_UnitsState.units[unitID].productivityDiv100 + goodsCount;
    }

}
}
