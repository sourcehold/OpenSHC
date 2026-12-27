#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C520
        // FUNCTION: STRONGHOLDCRUSADER 0x0051C1A0
        void TroopValueState::lightPitchIfNecessary(int unitID, int unitID2)
        {
            if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                return;
            }
            int const playerID = DAT_UnitsState.units[unitID].owner;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                || DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                return;
            }
            int const targetTile = DAT_UnitsState.units[unitID2].tile;
            if (!(DAT_TileMapState.LogicLayer[targetTile] & LogicHelpers::L_PLAIN2_AND_PITCH)) {
                return;
            }
            int const pitchDitchID = DAT_TileMapState.getPitchDitchIDForTile(targetTile);
            if (pitchDitchID == 0) {
                return;
            }
            if (!this->shouldLightPitchBasedOnTroopValue(targetTile, playerID, DAT_UnitsState.units[unitID2].owner)) {
                return;
            }
            DAT_UnitsState.units[unitID].shootTargetMicroX = DAT_TileMapState.pitchDitches[pitchDitchID].x * 8 + 4;
            DAT_UnitsState.units[unitID].shootTargetMicroY = DAT_TileMapState.pitchDitches[pitchDitchID].y * 8 + 4;
            DAT_UnitsState.units[unitID].shootTargetZ
                = DAT_TileMapState.HeightLayer[DAT_TileMapState.pitchDitches[pitchDitchID].tile];
            DAT_UnitsState.units[unitID].shootTargetedUnit = -1;
            DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID = pitchDitchID;
            DAT_UnitsState.units[unitID]
                .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                = DAT_TileMapState.pitchDitches[pitchDitchID].uid;
            DAT_UnitsState.units[unitID].queuedInstructionType = 34;
            DAT_UnitsState.units[unitID].targetingType = UIT_LIGHT_PITCH;
            DAT_UnitsState.units[unitID].field_0x3f8 = 0;
            DAT_UnitsState.units[unitID].forceShotPending = true;
        }

    }
}
}
