#include "../BuildingsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041C820
        // FUNCTION: STRONGHOLDCRUSADER 0x0041C810
        BOOLEnum BuildingsState::lightUpBuilding(int buildingID, int burnerPlayerID, int spareGrounds)
        {
            int const buildingType = this->buildings[buildingID].buildingType;
            switch (buildingType) {
            case BT_CAMPFIRE:
            case BT_PARADEGROUND:
            case BT_CAMPGROUND:
            case BT_PARADEGROUND2:
            case BT_PARADEGROUND3:
            case BT_PARADEGROUND4:
            case BT_PARADEGROUND5:
                break;
            default:
                if (this->buildings[buildingID].cooldownTimer != 0) {
                    return FALSE;
                }
                break;
            }
            if (this->buildings[buildingID].fireDuration != 0) {
                return TRUE;
            }
            if (this->getBuildingFlammabilityFactor(buildingID) == 0) {
                return FALSE;
            }
            if (this->buildings[buildingID].owner == burnerPlayerID
                && this->getBuildingFlammabilityFactor(buildingID) != 4) {
                return FALSE;
            }
            if (spareGrounds != 0) {
                switch (buildingType) {
                case BT_CAMPFIRE:
                case BT_PARADEGROUND:
                case BT_CAMPGROUND:
                case BT_PARADEGROUND2:
                case BT_PARADEGROUND3:
                case BT_PARADEGROUND4:
                case BT_PARADEGROUND5:
                    return TRUE;
                }
            }
            this->buildings[buildingID].fireDuration = 1;
            this->buildings[buildingID].ifFireThenResponsiblePlayer = burnerPlayerID;
            if (this->buildings[buildingID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                && (int)DAT_GameCore.mapTimeInTicks
                        - DAT_GameState.playerDataArray[this->buildings[buildingID].owner].ignitionTime
                    > FALM_TICKS_BETWEEN_WARNINGS) {
                DAT_GameState.playerDataArray[this->buildings[buildingID].owner].ignitionTime
                    = DAT_GameCore.mapTimeInTicks;
                DAT_SFXState.playWAVSFX(SFX_BuildingsAreOnFireSire);
            }
            int const x = this->buildings[buildingID].x;
            int const y = this->buildings[buildingID].y;
            int i = 0;
            do {
                DAT_TileMapState.getBuildingSizeIndexMappingData(i, this->buildings[buildingID].widthOrHeight);
                int const tile = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.buildingY + y].addXgetTile
                    + DAT_TileMapState.buildingX + x;
                if (DAT_EntityState.getFireEntityIDAtTile(tile) == 0) {
                    int const entityID = Entities::IgniteFireAtMiniTile_Convenience(burnerPlayerID,
                        (DAT_TileMapState.buildingX + x) * 8, (DAT_TileMapState.buildingY + y) * 8,
                        DAT_TileMapState.HeightLayer[tile] - 8, 2);
                    if (entityID != 0) {
                        DAT_EntityState.entityArray[entityID].firePhase_OR_flagState = -(SEC_RNG.currentNumber2 % 120);
                        SEC_RNG.nextRandomNumber2();
                    }
                }
                ++i;
            } while (i < DAT_TileMapState.constructionTileCount);
            return TRUE;
        }

    }
}
}
