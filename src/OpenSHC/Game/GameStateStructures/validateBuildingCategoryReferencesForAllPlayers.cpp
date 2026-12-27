#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B130
    // FUNCTION: STRONGHOLDCRUSADER 0x0045AF00
    void GameStateStructures::validateBuildingCategoryReferencesForAllPlayers()
    {
        for (int playerID = 1; playerID < 9; ++playerID) {
            for (int buildingCategory = 0; buildingCategory < 20; ++buildingCategory) {
                this->validateBuildingCategoryReference(playerID, buildingCategory);
            }
        }
    }

}
}
