#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053BA30
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B610
    void Units::VersionUpgradeMapUnitsLordHealthTo_169()
    {
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            return;
        }
        for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
            if (DAT_UnitsState.units[unitID].unitType == Units::UT_LORD) {
                int owner = DAT_UnitsState.units[unitID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
                    && DAT_GameSynchronyState.currentAIArray[owner] != 0) {
                    // The health of AI lords depends on the AI character
                    DAT_UnitsState.units[unitID].maxHealthRatingLord
                        = DAT_SkirmishDefinedData.MaxLordHealthMapping[DAT_GameState.playerDataArray[owner].aiType - 1]
                              .aiTypeA;
                    if (DAT_UnitsState.units[unitID].health == DAT_UnitsState.units[unitID].maxHealth) {
                        DAT_UnitsState.units[unitID].health = DAT_UnitsState.units[unitID].health
                            * DAT_SkirmishDefinedData
                                  .MaxLordHealthMapping[DAT_GameState.playerDataArray[owner].aiType - 1]
                                  .maxHealthMultiplier
                            / 100;
                        DAT_UnitsState.units[unitID].maxHealth = DAT_UnitsState.units[unitID].maxHealth
                            * DAT_SkirmishDefinedData
                                  .MaxLordHealthMapping[DAT_GameState.playerDataArray[owner].aiType - 1]
                                  .maxHealthMultiplier
                            / 100;
                    }
                }
            }
        }
    }

}
}
