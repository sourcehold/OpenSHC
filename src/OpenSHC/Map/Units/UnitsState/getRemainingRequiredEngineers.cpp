#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005338C0
        // FUNCTION: STRONGHOLDCRUSADER 0x005334A0
        int UnitsState::getRemainingRequiredEngineers(int unitID)
        {
            /* the original tests each siege engine type in turn */
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                return Buildings::SECR_TREBUCHET
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                return Buildings::SECR_CATAPULT
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_TOWER) {
                return Buildings::SECR_SIEGE_TOWER
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM) {
                return Buildings::SECR_BATTERING_RAM
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_SHIELD) {
                return Buildings::SECR_PORTABLE_SHIELD
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                return Buildings::SECR_MANGONEL
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                return Buildings::SECR_BALLISTA
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA) {
                return Buildings::SECR_FIRE_BALLISTA
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_SIEGETENT) {
                if ((this->units[unitID].fixedRng & 2) != 0) {
                    return Buildings::SECR_SIEGE_TENT_LARGER
                        - DAT_UnitsState.units[unitID]
                              .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                }
                return Buildings::SECR_SIEGE_TENT
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            return 0;
        }

    }
}
}
