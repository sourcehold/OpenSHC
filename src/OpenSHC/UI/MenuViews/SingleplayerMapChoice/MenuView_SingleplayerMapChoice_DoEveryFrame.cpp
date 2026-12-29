// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../SingleplayerMapChoice.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/SinglePlayerMapChoice.func.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/MapLockState.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace SingleplayerMapChoice {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004490C0
            // FUNCTION: STRONGHOLDCRUSADER 0x00448E90
            void MenuView_SingleplayerMapChoice_DoEveryFrame()
            {
                DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                    (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                    (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);

                // the map table's background fades in (negative, set on entry) or out (positive, before a menu switch)
                if (DAT_00b960dc != 0) {
                    DAT_GameCore.isMenuFading = 1;
                    if ((int)DAT_00b960dc < 0) {
                        DAT_ButtonBackgroundBlendStrength -= (timeGetTime() - DWORD_00b95b1c) / 40;
                        if (DAT_ButtonBackgroundBlendStrength <= 0) {
                            DAT_ButtonBackgroundBlendStrength = 0;
                            DAT_00b960dc = 0;
                        }
                    } else {
                        DAT_ButtonBackgroundBlendStrength += (timeGetTime() - DWORD_00b95b1c) / 40;
                        if (DAT_ButtonBackgroundBlendStrength >= 32) {
                            DAT_ButtonBackgroundBlendStrength = 32;
                            DAT_GameCore.menuSwitchDelay = 0;
                        }
                    }
                }

                // list the maps of the chosen mission type, and select the one named in
                // standaloneFilename
                if (DAT_GameSynchronyState.reparseMaps) {
                    DAT_GameSynchronyState.reparseMaps = FALSE;
                    DAT_MouseState.waitCursorToggle = 1;
                    OpenSHC::UI::MenuItems::General::SetCursorDependingOnProgramState();
                    DAT_ResourceManager.mapNames_syncLoadedMapNames();
                    int count = 0;
                    int selected = -1;
                    for (int id = 0; id < DAT_ResourceManager.mapFileCounter; ++id) {
                        TCHAR fileName[OPENSHC_FILE_NAME_BUFFER_LENGTH]; // the size of the original's buffer
                        _tcscpy(fileName, DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(id));
                        // ".map"
                        _tcscat(fileName, TEXT(S__MAP_005A2294));
                        DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_MAPS, fileName);
                        DAT_ResourceManager.loadMapMetaByID(id);
                        switch (DAT_MapPropertiesState.scenarioMissionSiegeOrInvasion) {
                        case OpenSHC::Map::MT_SIEGE:
                            DAT_MapPropertiesState.scenarionMissionType = 2;
                            break;
                        case OpenSHC::Map::MT_INVASION:
                            DAT_MapPropertiesState.scenarionMissionType = 3;
                            break;
                        case OpenSHC::Map::MT_ECONOMIC:
                            DAT_MapPropertiesState.scenarionMissionType = 1;
                            break;
                        case OpenSHC::Map::MT_JUST_BUILD:
                            DAT_MapPropertiesState.scenarionMissionType = 0;
                            break;
                        }
                        if (DAT_GameCore.mapType != 0
                            || DAT_MapPropertiesState.scenarionMissionType != DAT_MapMissionType
                            || DAT_GameCore.savedMapLocked >= OpenSHC::Map::MLS_MISSION) {
                            continue;
                        }
                        DAT_MenuTextInputState.DAT_ArrayOfMapIndices[count] = id;
                        // through a pointer (written as the field, the push of standaloneFilename for the
                        // compare below is scheduled in front of both stores; the original pushes it between them)
                        int* const mapIndices2 = DAT_MenuTextInputState.DAT_ArrayOfMapIndices2;
                        mapIndices2[count - 1] = id;
                        DAT_MenuTextInputState.arrayOfMapEndInt2[id] = DAT_GameCore.savedMapEndInt2;
                        if (_tcsicmp(DAT_ResourceManager.mapNames_getLoadedMapNameForIndex(id),
                                DAT_GameCore.standaloneFilename)
                            == 0) {
                            selected = count;
                        }
                        ++count;
                    }
                    DAT_MouseState.waitCursorToggle = 0;
                    DAT_GameSynchronyState.DAT_MapSelectionTotalNumber = count;
                    DAT_GameSynchronyState.DAT_MapSelectionScrollOffset = 0;
                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = -1;
                    DAT_GameSynchronyState.skirmishRelated1 = 0;
                    if (count != 0) {
                        DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = 0;
                        if (_tcslen(DAT_GameCore.standaloneFilename) != 0 && selected >= 0) {
                            DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = selected;
                            // scrolled so that the selected map is in the table's 13 rows; the globals count, and
                            // each arm calls the table (a local counter, one shared call or a for loop measures lower)
                            while (DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected >= 13) {
                                --DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected;
                                ++DAT_GameSynchronyState.DAT_MapSelectionScrollOffset;
                            }
                            OpenSHC::UI::MenuItems::SinglePlayerMapChoice::
                                MenuItemActionHandler_SingleplayerMapChoice_MapTable(
                                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
                        } else {
                            OpenSHC::UI::MenuItems::SinglePlayerMapChoice::
                                MenuItemActionHandler_SingleplayerMapChoice_MapTable(
                                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
                        }
                        DAT_GameSynchronyState.skirmishRelated1 = 1;
                        TCHAR_CLEAR(DAT_GameCore.standaloneFilename);
                    }
                    DWORD_00b95b1c = timeGetTime();
                }

                // the map table's box, narrower for sieges
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                // set in each arm (a default that an if overwrites measures lower)
                int left;
                if (DAT_MapMissionType == 2) {
                    left = x + 280;
                } else {
                    left = x + 140;
                }
                int const top = y + 253;
                int const right = x + 660;
                int const bottom = y + 534;
                DAT_PencilRenderCore.drawBlendedBlackBox(
                    left, top, right - 20, bottom, (DAT_ButtonBackgroundBlendStrength - 32) * 16 / 32 + 32);
                if (DAT_00b960dc != 0) {
                    return;
                }
                // its frame, the header line and the scroll bar's; right before left (the other order measures lower)
                int const frameRight = right + 1;
                int const frameLeft = left - 1;
                DAT_PencilRenderCore.drawLine(frameLeft, top - 1, frameRight, top - 1, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    frameLeft, bottom + 1, frameRight, bottom + 1, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    frameLeft, top + 20, frameRight, top + 20, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(frameLeft, top, frameLeft, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(frameRight, top, frameRight, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(right - 20, top, right - 20, bottom, COL_VERY_SOFT_YELLOW.shortValue);
                DAT_PencilRenderCore.drawLine(
                    right - 19, bottom - 20, right, bottom - 20, COL_VERY_SOFT_YELLOW.shortValue);
            }

        }
    }
}
}
