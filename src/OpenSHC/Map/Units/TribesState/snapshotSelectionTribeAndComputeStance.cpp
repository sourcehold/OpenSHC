#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
        using OpenSHC::Map::Units::Behavior::USE_DEFENSIVE;
        using OpenSHC::Map::Units::Behavior::USE_STAND_GROUND;

        // FUNCTION: STRONGHOLDCRUSADER 0x00522CA0
        void TribesState::snapshotSelectionTribeAndComputeStance(int playerID)
        {
            this->tribeCopiedToSlot0 = FALSE;
            int stanceCount[3];
            stanceCount[USE_STAND_GROUND] = 0;
            stanceCount[USE_DEFENSIVE] = 0;
            stanceCount[USE_AGGRESSIVE] = 0;
            BOOL multipleTribes = FALSE;
            int lastTribeID = -1;
            for (int unitID = 1; unitID < DAT_UnitsState::instance.maxUnitCount; ++unitID) {
                if (DAT_UnitsState::instance.units[unitID].logicalState == ULS_NORMAL
                    && !DAT_UnitsState::instance.units[unitID].dying
                    && DAT_UnitsState::instance.units[unitID].ifSelectedThenPlayerID == playerID) {
                    int const tribeID = DAT_UnitsState::instance.units[unitID].tribeID;
                    if (tribeID > 0) {
                        ++stanceCount[this->tribes[tribeID].unitStance];
                        if (lastTribeID != -1 && tribeID != lastTribeID) {
                            multipleTribes = TRUE;
                        }
                        lastTribeID = tribeID;
                    }
                }
            }
            if (lastTribeID != -1 && !multipleTribes) {
                this->tribes[0] = this->tribes[lastTribeID];
                this->tribeCopiedToSlot0 = TRUE;
                return;
            }
            if (stanceCount[USE_AGGRESSIVE] + stanceCount[USE_DEFENSIVE] + stanceCount[USE_STAND_GROUND] != 0) {
                if (stanceCount[USE_AGGRESSIVE] >= stanceCount[USE_DEFENSIVE]
                    && stanceCount[USE_AGGRESSIVE] >= stanceCount[USE_STAND_GROUND]) {
                    this->tribes[0].unitStance = USE_AGGRESSIVE;
                } else if (stanceCount[USE_DEFENSIVE] >= stanceCount[USE_STAND_GROUND]) {
                    this->tribes[0].unitStance = USE_DEFENSIVE;
                } else {
                    this->tribes[0].unitStance = USE_STAND_GROUND;
                }
            } else {
                this->tribes[0].unitStance = USE_STAND_GROUND;
            }
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
