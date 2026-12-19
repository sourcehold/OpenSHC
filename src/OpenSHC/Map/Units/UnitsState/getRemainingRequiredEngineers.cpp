#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005334A0
        int UnitsState::getRemainingRequiredEngineers(int unitID)
        {
            /* the original tests each siege engine type in turn */
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                return REQE_TREBUCHET
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                return REQE_CATAPULT
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_TOWER) {
                return REQE_SIEGE_TOWER
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM) {
                return REQE_BATTERING_RAM
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_SHIELD) {
                return REQE_PORTABLE_SHIELD
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                return REQE_MANGONEL
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                return REQE_BALLISTA
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA) {
                return REQE_FIRE_BALLISTA
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_SIEGETENT) {
                if ((this->units[unitID].fixedRng & 2) != 0) {
                    return REQE_SIEGE_TENT_LARGER
                        - DAT_UnitsState.units[unitID]
                              .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
                }
                return REQE_SIEGE_TENT
                    - DAT_UnitsState.units[unitID]
                          .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            }
            return 0;
        }

    }
}
}
