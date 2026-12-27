#include "../LobbyMenu.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapNameCache.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/INT_00b95ab8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440C10
        // FUNCTION: STRONGHOLDCRUSADER 0x00440A50
        void LobbyMenu::MenuItemActionHandler_LobbyMenu_MapSelectHeader(int param_1)
        {
            // 0, 1 or 2 for a click on the name, players or balance column; negative to sort by a stored order again
            int const request = param_1;
            DAT_GameSynchronyState.mapExistenceAckCountdown = 0;
            int column = param_1;
            if (param_1 >= 0) {
                if (DAT_00b960dc != 0) {
                    return;
                }
                if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE) {
                    return;
                }
                if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_BASIC_AI_LORD_SELECT) {
                    return;
                }
                if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_EXTENDED_AI_LORD_SELECT) {
                    return;
                }
            } else {
                // each stored order sets the one its column's click turns into it (the column first, then the
                // order: the other way round loses the match)
                column = -param_1;
                if (column == 1) {
                    column = 0;
                    DAT_GameSynchronyState.lobbyMapSortOrder = 2;
                } else if (column == 2) {
                    column = 0;
                    DAT_GameSynchronyState.lobbyMapSortOrder = 1;
                } else if (column == 3) {
                    column = 2;
                    DAT_GameSynchronyState.lobbyMapSortOrder = 4;
                } else if (column == 4) {
                    column = 2;
                    DAT_GameSynchronyState.lobbyMapSortOrder = 3;
                } else if (column >= 5) {
                    DAT_GameSynchronyState.lobbyMapSortOrder = column - 1;
                    if (DAT_GameSynchronyState.lobbyMapSortOrder == 4) {
                        DAT_GameSynchronyState.lobbyMapSortOrder = 11;
                    }
                    column = 1;
                }
            }
            switch (column) {
            case 0: {
                // by name, which is the maps' own order, the other way round on the next click
                int const last = DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 1;
                if (DAT_GameSynchronyState.lobbyMapSortOrder == 1) {
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < last; ++i) {
                            int const second = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const first = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if (first < second) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = second;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = first;
                                ++swaps;
                            }
                        }
                    }
                    DAT_GameSynchronyState.lobbyMapSortOrder = 2;
                } else {
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < last; ++i) {
                            int const second = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const first = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if (first > second) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = second;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = first;
                                ++swaps;
                            }
                        }
                    }
                    DAT_GameSynchronyState.lobbyMapSortOrder = 1;
                }
                break;
            }
            case 1: {
                // by players, each click starting one player count further on; the parameter's slot counts the
                // seven tries (a local for them loses the match)
                if ((int)DAT_GameSynchronyState.lobbyMapSortOrder < 5) {
                    DAT_GameSynchronyState.lobbyMapSortOrder = 5;
                }
                for (param_1 = 7; param_1 > 0;) {
                    int const shift = DAT_GameSynchronyState.lobbyMapSortOrder - 5;
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 1; ++i) {
                            int const second = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const first = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if ((DAT_GameSynchronyState.mapPlayerCountArray[first] + shift) % 8
                                > (DAT_GameSynchronyState.mapPlayerCountArray[second] + shift) % 8) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = second;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = first;
                                ++swaps;
                            }
                        }
                    }
                    --param_1;
                    int const order = DAT_GameSynchronyState.lobbyMapSortOrder;
                    ++DAT_GameSynchronyState.lobbyMapSortOrder;
                    if (DAT_GameSynchronyState.lobbyMapSortOrder == 12) {
                        DAT_GameSynchronyState.lobbyMapSortOrder = 5;
                    }
                    if (DAT_GameSynchronyState.mapPlayerCountArray[DAT_MenuTextInputState.DAT_ArrayOfMapIndices[0]]
                        == 13 - order) {
                        break;
                    }
                }
                break;
            }
            case 2: {
                // by balance, the other way round on the next click; every pass takes the second index first
                // (the first one first loses the match)
                int const last = DAT_GameSynchronyState.DAT_MapSelectionTotalNumber - 1;
                if (DAT_GameSynchronyState.lobbyMapSortOrder == 3) {
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < last; ++i) {
                            int const second = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const first = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if (DAT_GameSynchronyState.mapBalanceArray[first]
                                < DAT_GameSynchronyState.mapBalanceArray[second]) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = second;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = first;
                                ++swaps;
                            }
                        }
                    }
                    DAT_GameSynchronyState.lobbyMapSortOrder = 4;
                } else {
                    for (int swaps = 1; swaps != 0;) {
                        swaps = 0;
                        for (int i = 0; i < last; ++i) {
                            int const second = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1];
                            int const first = DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i];
                            if (DAT_GameSynchronyState.mapBalanceArray[first]
                                > DAT_GameSynchronyState.mapBalanceArray[second]) {
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i] = second;
                                DAT_MenuTextInputState.DAT_ArrayOfMapIndices[i + 1] = first;
                                ++swaps;
                            }
                        }
                    }
                    DAT_GameSynchronyState.lobbyMapSortOrder = 3;
                }
                break;
            }
            }
            if (request >= 0) {
                INT_00b95ab8 = 1;
                OpenSHC::UI::MenuItems::LobbyMenu::MenuItemActionHandler_LobbyMenu_MapSelectTable(
                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
                return;
            }
            // a stored order: find the chosen map again and scroll the table to it
            for (int found = 0; found < DAT_GameSynchronyState.DAT_MapSelectionTotalNumber; ++found) {
                if (OpenSHC::OS::__stricmp(DAT_MapNameCache,
                        DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(
                            DAT_MenuTextInputState.DAT_ArrayOfMapIndices[found]))
                    != 0) {
                    continue;
                }
                DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = found;
                DAT_GameSynchronyState.DAT_MapSelectionScrollOffset = 0;
                if (found < 0) {
                    DAT_GameSynchronyState.DAT_MapSelectionScrollOffset = found;
                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = 0;
                } else if (found > 7) {
                    DAT_GameSynchronyState.DAT_MapSelectionScrollOffset = found - 7;
                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = 7;
                }
                return;
            }
        }

    }
}
}
