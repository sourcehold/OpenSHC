#include "../TribesState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522270
        // FUNCTION: STRONGHOLDCRUSADER 0x00521EF0
        void TribesState::playUnitMoveSpeech(int tribeID)
        {
            int const unitID = DAT_UnitsState.selectionContainsCombatUnit(1);
            UnitType unitType;
            {
                int selectedCount;
                unitType = this->getMajoritySelectedUnitType(tribeID, &selectedCount);
            }
            switch (unitType) {
            case Map::Units::UT_E_ARCHER:
            case Map::Units::UT_E_XBOW:
            case Map::Units::UT_A_ARCHER:
            case Map::Units::UT_A_SLINGER:
            case Map::Units::UT_A_HARCHER:
            case Map::Units::UT_A_FIRETHROWER:
                DAT_SFXState.playUnitSpeech(unitType, 29);
                return;
            case Map::Units::UT_S_CATAPULT:
                if (DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    if (DAT_UnitsState.units[unitID].stoneAmmunition < 1) {
                        DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_RESOURCE_NEED25);
                        return;
                    }
                    DAT_SFXState.playUnitSpeech(unitType, 16);
                }
                break;
            case Map::Units::UT_S_TREBUCHET:
                if (DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    if (DAT_UnitsState.units[unitID].stoneAmmunition < 1) {
                        DAT_SFXState.playSpeechSFX(Audio::SFX::SEID_RESOURCE_NEED25);
                        return;
                    }
                    DAT_SFXState.playUnitSpeech(unitType, 17);
                }
                break;
            case Map::Units::UT_S_MANGONEL:
                if (DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    DAT_SFXState.playUnitSpeech(unitType, 15);
                }
                break;
            case Map::Units::UT_S_BALLISTA:
            case Map::Units::UT_S_FBALLISTA:
                if (DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    DAT_SFXState.playUnitSpeech(unitType, 18);
                }
                break;
            case Map::Units::UT_S_BATTERINGRAM:
                if (DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                    != 0) {
                    DAT_SFXState.playUnitSpeech(unitType, 19);
                }
            }
        }

    }
}
}
