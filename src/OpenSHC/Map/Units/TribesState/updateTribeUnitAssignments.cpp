#include "../TribesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitLogicState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00527750
        // FUNCTION: STRONGHOLDCRUSADER 0x00527330
        void TribesState::updateTribeUnitAssignments()
        {
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            uint _unitID;
            this->clans = 0;
            this->highestActiveTribeID = 1;
            /*
              A `for`, not the original's do-while, because the two `continue`s have to run
              the increment: the label they replace sat in front of it. The first test is
              always true, so the two forms are equivalent. This costs 2.9 points
              (60.0% -> 57.1%) for the entry test the do-while does not have; writing the
              arms out with a `clearTribe` call in each instead measures worse still
              (quick_diff 0.6076 against 0.6250), so the `for` stands. The import's
              `if (0x4e1 < instance) {}` had an empty body, which made this loop run
              forever.
             */
            for (OpenSHC::DAT_CurrentTribeID = 1; (int)OpenSHC::DAT_CurrentTribeID < OPENSHC_MAX_TRIBES;
                OpenSHC::DAT_CurrentTribeID = OpenSHC::DAT_CurrentTribeID + 1) {
                /*
                  The state, the size and the time are all compared as 16-bit values
                  (`movzx ecx, word ptr`, then `cmp cx, bx` / `cmp cx, 3` / `jle`), so they
                  stay `short` here; the earlier `(ushort)` casts turned the signed `jle` on
                  the size into a test only zero could pass. It costs 1.4 points
                  (58.4% -> 57.0%), which is the price of being right about negative sizes.
                 */
                short const _state = this->tribes[OpenSHC::DAT_CurrentTribeID].tribeState;
                // zeroed here, where the original clears ebx (it is the zero of the 16-bit tests below as well)
                int _tribeUnitIndex = 0;
                if (_state) {
                    int _tribeID = OpenSHC::DAT_CurrentTribeID;
                    if (_state != 3) {
                        short const _size = this->tribes[OpenSHC::DAT_CurrentTribeID].size;
                        /*
                          The unit sweep is the fall-through. The original compares the
                          size against the zero it is holding in bx and jumps 0x7d forward
                          when it is not positive (`cmp cx, bx; jle 0x7d`), so the sweep
                          follows the test and the four-line time check goes in the far
                          block. The `<= 0` sense itself is right and stays - see above.
                         */
                        if (0 < _size) {
                            int _keptUnitCount = 0;
                            int const _tribeSize = (int)_size;
                            if (0 < _tribeSize) {
                                do {
                                    _unitID = this->getSpecificUnitFromTribe(_tribeID, _tribeUnitIndex);
                                    int _unitLogicalState = DAT_UnitsState.units[_unitID].logicalState;
                                    _tribeUnitIndex++;
                                    /*
                                      `<= 0` gives the original's `test edx, edx; jle` and its whole state chain.
                                      Match-driven: the removal is written once per test group, with the reload of
                                      _tribeID once behind them (the late merge joins the two calls again, the code
                                      is the same). The second arm uses this and _tribeID but not _tribeUnitIndex,
                                      so the colouring serves this, _tribeID, _tribeUnitIndex in that order: esi,
                                      edi, ebx as in the original. As one `||` chain _tribeUnitIndex is served ahead
                                      of _tribeID and the two swap edi/ebx.
                                     */
                                    if (_unitLogicalState <= 0
                                        || (2 < _unitLogicalState
                                            && _unitLogicalState != Map::Units::ULS_TRANSITIONING)) {
                                        this->removeUnitFromTribe(_unitID, _tribeID);
                                    } else if (DAT_UnitsState.units[_unitID].dying != 0
                                        || DAT_UnitsState.units[_unitID].tribeID != _tribeID) {
                                        this->removeUnitFromTribe(_unitID, _tribeID);
                                    } else {
                                        _keptUnitCount++;
                                        continue;
                                    }
                                    _tribeID = OpenSHC::DAT_CurrentTribeID;
                                } while (_tribeUnitIndex < _tribeSize);
                                if (_keptUnitCount) {
                                    this->clans++;
                                    this->highestActiveTribeID = OpenSHC::DAT_CurrentTribeID;
                                    continue;
                                }
                            }
                        } else {
                            /*
                              Match-driven: the reservation tick is read from the field at each use, and the zero test
                              comes a second time behind the join of the first two tests. With the value in a local, or
                              with the second zero test nested in the arm of the first, the compiler folds it away; the
                              original has it (`cmp ax, bx` twice, the time compare on a sign-extended copy in ecx).
                             */
                            if ((this->tribes[OpenSHC::DAT_CurrentTribeID].reservedUntilTick == 0
                                    || (int)this->tribes[OpenSHC::DAT_CurrentTribeID].reservedUntilTick
                                        >= (int)DAT_GameCore.mapTimeInTicks)
                                && this->tribes[OpenSHC::DAT_CurrentTribeID].reservedUntilTick != 0)
                                continue;
                        }
                    }
                    this->clearTribe(_tribeID);
                }
            }
        }

    }
}
}
