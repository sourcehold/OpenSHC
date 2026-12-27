#include "../UnitsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00535FE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00535BC0
        void UnitsState::playerMakeUnitSelection(int playerID, int tribeID)
        {
            this->unitCountOfSelection[playerID] = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && !this->units[DAT_CurrentUnitSlotID].dying && this->units[DAT_CurrentUnitSlotID].owner == playerID
                    && DAT_TribesState.unitIsSelectedByPlayer(DAT_CurrentUnitSlotID)) {
                    this->units[DAT_CurrentUnitSlotID].ifSelectedThenPlayerID = playerID;
                    this->units[DAT_CurrentUnitSlotID].selectionRelatedFlag = 1;
                    ++this->unitCountOfSelection[playerID];
                }
            }
            DAT_TribesState.snapshotSelectionTribeAndComputeStance(playerID);
            DAT_TribesState.removeSelectedUnitsFromTheirCurrentTribes(playerID);
            int _newTribeID = DAT_TribesState.createPlayerTribe(playerID, 1, tribeID);
            DAT_TribesState.addUnitsToTribeAndComputeMovementSpeed(playerID, _newTribeID);
            DAT_TribesState.restoreSelectionTribeSnapshot(playerID, _newTribeID);
            if (DAT_TribesState.tribes[_newTribeID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                return;
            }
            UnitType _unitType = DAT_TribesState.getMajoritySelectedUnitType(_newTribeID, NULL);
            if (_unitType == OpenSHC::Map::Units::UT_S_CATAPULT || _unitType == OpenSHC::Map::Units::UT_S_TOWER
                || _unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM || _unitType == OpenSHC::Map::Units::UT_S_SHIELD
                || _unitType == OpenSHC::Map::Units::UT_S_BALLISTA || _unitType == OpenSHC::Map::Units::UT_S_FBALLISTA
                || _unitType == OpenSHC::Map::Units::UT_S_TREBUCHET
                || _unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                int _siegeEngineUnitID = DAT_TribesState.tribes[_newTribeID].selectionTargetUnitID;
                int _remainingEngineers = DAT_UnitsState.getRemainingRequiredEngineers(_siegeEngineUnitID);
                if (_remainingEngineers > 0) {
                    if (DAT_UnitsState.units[_siegeEngineUnitID]
                                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            == 0
                        || _remainingEngineers > 3) {
                        DAT_SFXState.playUnitSpeechEffect(14);
                    } else if (_remainingEngineers == 1) {
                        DAT_SFXState.playUnitSpeechEffect(11);
                    } else if (_remainingEngineers == 2) {
                        DAT_SFXState.playUnitSpeechEffect(12);
                    } else if (_remainingEngineers == 3) {
                        DAT_SFXState.playUnitSpeechEffect(13);
                    }
                    DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                    return;
                }
                if (_unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                    || _unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                    if ((DAT_UnitsState.units[_siegeEngineUnitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                            || DAT_UnitsState.units[_siegeEngineUnitID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET)
                        && DAT_UnitsState.units[_siegeEngineUnitID].stoneAmmunition < 1) {
                        DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_RESOURCE_NEED25);
                        DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                        return;
                    }
                }
            }
            DAT_SFXState.playUnitSpeech(_unitType, 0);
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        }

    }
}
}
