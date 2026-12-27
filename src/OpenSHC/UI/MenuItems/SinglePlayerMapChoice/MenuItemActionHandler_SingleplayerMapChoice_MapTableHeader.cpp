#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004494C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00449290
        void SinglePlayerMapChoice::MenuItemActionHandler_SingleplayerMapChoice_MapTableHeader(int column)
        {
            // A click on a column header sorts the map list by that column, and a second click reverses the order
            switch (column) {
            case 0: {
                // Name: the order kept in DAT_ArrayOfMapIndices2, backwards after the first click
                if (DAT_MenuTextInputState.fileListSortOrder == 0) {
                    for (int i = 0; i < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber; ++i) {
                        DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i]
                            = DAT_MenuTextInputState
                                  .DAT_ArrayOfMapIndices2[DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 2 - i];
                    }
                    DAT_MenuTextInputState.fileListSortOrder = 1;
                    break;
                }
                int i = 0;
                if (i < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber) {
                    // A guarded do-while (a for or a while loop: quick_diff 0.9738 -> 0.9283)
                    do {
                        DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i]
                            = DAT_MenuTextInputState.DAT_ArrayOfMapIndices2[i - 1];
                        ++i;
                    } while (i < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber);
                }
                DAT_MenuTextInputState.fileListSortOrder = 0;
                break;
            }
            case 1: {
                // Date: a bubble sort on the file times, newest first after the first click
                int const last = DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 1;
                if (DAT_MenuTextInputState.fileListSortOrder == 2) {
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < last; ++i) {
                            int const nextMapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const mapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if (DAT_ResourceManager.mapFileTimes[mapIndex]
                                > DAT_ResourceManager.mapFileTimes[nextMapIndex]) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = nextMapIndex;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = mapIndex;
                                ++swaps;
                            }
                        }
                    }
                    DAT_MenuTextInputState.fileListSortOrder = 3;
                    break;
                }
                for (int swaps = 1; swaps != 0;) {
                    swaps = 0;
                    for (int i = 0; i < last; ++i) {
                        int const nextMapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                        int const mapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                        if (DAT_ResourceManager.mapFileTimes[mapIndex]
                            < DAT_ResourceManager.mapFileTimes[nextMapIndex]) {
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = nextMapIndex;
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = mapIndex;
                            ++swaps;
                        }
                    }
                }
                DAT_MenuTextInputState.fileListSortOrder = 2;
                break;
            }
            case 2: {
                // The third column: a bubble sort on arrayOfMapEndInt2, with its own order flag
                int const last = DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 1;
                if (DAT_GameSynchronyState.lobbyMapSortOrder == 5) {
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < last; ++i) {
                            int const nextMapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const mapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if (DAT_MenuTextInputState.arrayOfMapEndInt2[mapIndex]
                                < DAT_MenuTextInputState.arrayOfMapEndInt2[nextMapIndex]) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = nextMapIndex;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = mapIndex;
                                ++swaps;
                            }
                        }
                    }
                    DAT_GameSynchronyState.lobbyMapSortOrder = 6;
                    break;
                }
                for (int swaps = 1; swaps != 0;) {
                    swaps = 0;
                    for (int i = 0; i < last; ++i) {
                        int const nextMapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                        int const mapIndex = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                        if (DAT_MenuTextInputState.arrayOfMapEndInt2[mapIndex]
                            > DAT_MenuTextInputState.arrayOfMapEndInt2[nextMapIndex]) {
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = nextMapIndex;
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = mapIndex;
                            ++swaps;
                        }
                    }
                }
                DAT_GameSynchronyState.lobbyMapSortOrder = 5;
                break;
            }
            }
            OpenSHC::UI::MenuItems::SinglePlayerMapChoice::MenuItemActionHandler_SingleplayerMapChoice_MapTable(
                DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
            DAT_MenuTextInputState.lastClickedListIndex = -1;
        }

    }
}
}
