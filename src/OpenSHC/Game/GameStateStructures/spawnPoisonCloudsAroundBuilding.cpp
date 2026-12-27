#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    using namespace Map::LogicHelpers;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459C50
    // FUNCTION: STRONGHOLDCRUSADER 0x00459A20
    void GameStateStructures::spawnPoisonCloudsAroundBuilding(int buildingID)
    {
        for (int attemptsLeft = PCSP_PLACEMENT_ATTEMPTS; attemptsLeft > 0;) {
            uint const xPosition = SEC_RNG.currentNumber2 % PCSP_SPREAD_RANGE - PCSP_SPREAD_HALF
                + DAT_BuildingsState.buildings[buildingID].x;
            uint const yPosition = (SEC_RNG.currentNumber2 >> 8) % PCSP_SPREAD_RANGE - PCSP_SPREAD_HALF
                + DAT_BuildingsState.buildings[buildingID].y;
            SEC_RNG.nextRandomNumber2();
            if (!DAT_ViewportRenderState.xyAreValid(xPosition, yPosition)) {
                attemptsLeft--;
                continue;
            }
            int const tile = DAT_ViewportRenderState.translationMatrix[yPosition].addXgetTile + xPosition;
            if (DAT_TileMapState.LogicLayer[tile]
                & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER | L_CRENEL_MERLON
                    | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT)) {
                attemptsLeft--;
                continue;
            }
            for (int cloudIndex = SEC_RNG.currentNumber2 % PCSP_CLOUD_START_RANGE - PCSP_CLOUD_START_OFFSET;
                cloudIndex < PCSP_CLOUD_INDEX_END; ++cloudIndex) {
                DAT_EntityState.spawnProjectileEntity(0, 0, 0, xPosition * 8, yPosition * 8,
                    DAT_TileMapState.HeightLayer[tile], 0, 0, 0, Map::Entities::ET_COW_POISON_CLOUD, 0);
            }
            DAT_SFXState.playSFXAtLocation(xPosition, yPosition, DE::SHCDE::FX_FLIES);
            DAT_MinimapViewState.setSpawnMoment(xPosition, yPosition);
            return;
        }
    }

} // namespace Game
} // namespace OpenSHC
