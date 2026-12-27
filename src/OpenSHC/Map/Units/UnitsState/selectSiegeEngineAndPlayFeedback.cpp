#include "../UnitsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00536240
        // FUNCTION: STRONGHOLDCRUSADER 0x00535E20
        void UnitsState::selectSiegeEngineAndPlayFeedback(int playerID, int unitID, int tribeID)
        {
            DAT_TribesState.removeUnitFromTribe(unitID, DAT_UnitsState.units[unitID].tribeID);
            this->units[unitID].isSelected = 1;
            this->units[unitID].selectionRelatedFlag = 1;
            this->units[unitID].ifSelectedThenPlayerID = playerID;
            ++this->unitCountOfSelection[playerID];
            DAT_TribesState.addUnitToTribeAndUpdateTribeMovementSpeed(playerID, unitID, tribeID);
            if (DAT_TribesState.tribes[tribeID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                UnitType _unitType = (UnitType)this->units[unitID].unitType;
                if (_unitType == OpenSHC::Map::Units::UT_S_CATAPULT || _unitType == OpenSHC::Map::Units::UT_S_TOWER
                    || _unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM
                    || _unitType == OpenSHC::Map::Units::UT_S_SHIELD || _unitType == OpenSHC::Map::Units::UT_S_BALLISTA
                    || _unitType == OpenSHC::Map::Units::UT_S_FBALLISTA
                    || _unitType == OpenSHC::Map::Units::UT_S_TREBUCHET
                    || _unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                    int _siegeEngineUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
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
                    } else if ((_unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                                   || _unitType == OpenSHC::Map::Units::UT_S_TREBUCHET)
                        && DAT_UnitsState.units[_siegeEngineUnitID].stoneAmmunition < 1) {
                        DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_RESOURCE_NEED25);
                    } else {
                        DAT_SFXState.playUnitSpeech(_unitType, 0);
                    }
                } else {
                    DAT_SFXState.playUnitSpeech(_unitType, 0);
                }
            }
            DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
        }

    }
}
}
