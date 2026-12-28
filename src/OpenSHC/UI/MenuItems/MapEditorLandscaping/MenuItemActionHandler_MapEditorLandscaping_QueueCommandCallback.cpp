#include "../MapEditorLandscaping.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuItems/InGameMenu.func.hpp"
#include "OpenSHC/Map/Enums/EditorAffectType.hpp"
#include "OpenSHC/Map/Enums/LoweredViewTransition.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/Enums/MapOrientationInt.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_ModifierKeyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b9844c.hpp"

// a compiler barrier without code (see below)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00443C60
        // FUNCTION: STRONGHOLDCRUSADER 0x00443A30
        void MapEditorLandscaping::MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback()
        {
            // the mouse's event: 1, 3, 4 and 5 are handled here and set the flag that a right click's end then clears
            if (DAT_MouseState.rightDragAction == 1) {
                DAT_TileMapState.triggerLoweredView(Map::Enums::LVT_LOWER);
                INT_00b9844c = 1;
            } else if ((!DAT_MouseState.rightClickState || DAT_MouseState.rightDragAction == 2)
                && (DAT_ModifierKeyState.ctrl == 0 || DAT_ModifierKeyState.downArrow == 0)
                && DAT_ModifierKeyState.isVKeyDown == 0) {
                DAT_TileMapState.triggerLoweredView(Map::Enums::LVT_RAISE);
            } else if (DAT_MouseState.rightDragAction == 3) {
                DAT_TileMapState.setMapRotation(DAT_MouseState.rightDragMapOrientation);
                INT_00b9844c = 1;
            } else if (DAT_MouseState.rightDragAction == 4) {
                DAT_MouseState.zoomGestureState = 2;
                // a call in each arm (as one call with `zoomed ? 0 : 1` the match is lost)
                if (DAT_ViewportRenderState.viewportState.isZoomedOut) {
                    DAT_ViewportRenderState.resetupViewport(0);
                } else {
                    DAT_ViewportRenderState.resetupViewport(1);
                }
                DAT_WindowAndDirectDraw.menuOverlayBltMode = 2;
                DAT_UIDragDropDefinedData.MenuView_TriggerInitial = TRUE;
                INT_00b9844c = 1;
            } else if (DAT_MouseState.rightDragAction == 5) {
                DAT_MouseState.flatViewGestureState = 2;
                DAT_TileMapState.toggleFlatView(DAT_TileMapState.flatViewToggleValue1 ^ 1);
                INT_00b9844c = 1;
            }
            // a call in each arm, as above
            if (DAT_UnitsState.unitCount >= OPENSHC_MAX_UNITS - 200) {
                DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(Enums::DEID_PEOPLE_LEFT_TO_PLACE, 1);
            } else {
                DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(Enums::DEID_PEOPLE_LEFT_TO_PLACE, 0);
            }
            if (DAT_TileMapState.currentMapperCommand == Map::M_MAPPER_RIPPLE) {
                OpenSHC::UI::MenuItems::InGameMenu::HandleWallTerrainMouseDrag();
                return;
            }
            if (DAT_ViewportRenderState.viewportState.isMouseInViewport == 0) {
                DAT_MouseState.storeXYAndResetMouseState();
                return;
            }
            // a right click ends: the mapper command goes, unless the click was one of the events handled above
            if (DAT_MouseState.rightClickStop) {
                if (INT_00b9844c == 0) {
                    DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                    return;
                }
                INT_00b9844c = 0;
            }
            // no left button: only the preview under the mouse
            if (!DAT_MouseState.leftClickState) {
                DAT_ViewportRenderState.setupMouseTileXY();
                DAT_TileMapState.noop1(DAT_ViewportRenderState.viewportState.mouseFlatTile);
                if (DAT_TileMapState.currentMapperCommand != Map::M_MAPPER_BIGROCK1
                    && DAT_TileMapState.currentMapperCommand != Map::M_MAPPER_BIGROCK2
                    && DAT_TileMapState.currentMapperCommand != Map::M_MAPPER_BIGROCK3
                    && DAT_TileMapState.currentMapperCommand != Map::M_MAPPER_BIGROCK4
                    && DAT_TileMapState.currentMapperCommand != Map::M_MAPPER_BIGROCK5) {
                    if (DAT_TileMapState.currentMapperCommand == Map::M_MAPPER_NULL) {
                        return;
                    }
                    DAT_TileMapState.renderPreviewMapperWithBrush(DAT_ViewportRenderState.viewportState.mouseTileX,
                        DAT_ViewportRenderState.viewportState.mouseTileY, DAT_TileMapState.currentMapperCommand);
                    return;
                }
                DAT_TileMapState.renderWallPlacementPreview(DAT_ViewportRenderState.viewportState.mouseTileX,
                    DAT_ViewportRenderState.viewportState.mouseTileY,
                    DAT_TileMapState.rockSizeIndex * 4 + DAT_TileMapState.rockFlagStartNumber);
                return;
            }
            // the left button is down: go on when the click starts or the mouse has reached another tile
            if (!DAT_MouseState.leftClickStart
                && DAT_ViewportRenderState.viewportState.previousMouseTile
                    == DAT_ViewportRenderState.viewportState.mouseFlatTile) {
                return;
            }
            DAT_ViewportRenderState.viewportState.previousMouseTile
                = DAT_ViewportRenderState.viewportState.mouseFlatTile;
            DAT_ViewportRenderState.setupMouseTileXY();
            // the four values are read in both arms of the click test: the compiler moves them back in front of the
            // branch, behind the compare (read in front of the test, the compare loses its zero register)
            int snap;
            Map::Enums::MapOrientationInt orientation;
            int tileY;
            int tileX;
            if (DAT_MouseState.leftClickStart) {
                snap = DAT_TileMapState.editorSnapToMode;
                orientation = DAT_TileMapState.mapOrientation;
                // no code: keeps the tile reads behind the orientation read when they are moved out of the arms
                _ReadWriteBarrier();
                tileY = DAT_ViewportRenderState.viewportState.mouseTileY;
                tileX = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_TileMapState.DAT_ClickedTileX = tileX;
                DAT_TileMapState.DAT_ClickedTileY = tileY;
                if (DAT_ViewportRenderState.xyAreValid(tileX, tileY)) {
                    DAT_TileMapState.editorAffectType = Map::Enums::EAT_LAND;
                    // one test for each kind of water: the match needs the two tests and the local
                    int const tile = DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile + tileX;
                    if (DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_SEA
                        || DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_UNNAMED_0x40) {
                        DAT_TileMapState.editorAffectType = Map::Enums::EAT_WATER;
                    }
                }
            } else {
                snap = DAT_TileMapState.editorSnapToMode;
                orientation = DAT_TileMapState.mapOrientation;
                _ReadWriteBarrier();
                tileY = DAT_ViewportRenderState.viewportState.mouseTileY;
                tileX = DAT_ViewportRenderState.viewportState.mouseTileX;
            }
            // copies: with one pair of variables every case below is merged into the last one
            int x = tileX;
            int y = tileY;
            // snapping keeps the clicked tile's y or x; the two modes change places with the map's orientation
            if (orientation != Map::Enums::MO_NORTH && orientation != Map::Enums::MO_SOUTH) {
                if (snap == 2) {
                    y = DAT_TileMapState.DAT_ClickedTileY;
                } else if (snap == 1) {
                    x = DAT_TileMapState.DAT_ClickedTileX;
                }
            } else {
                if (snap == 1) {
                    y = DAT_TileMapState.DAT_ClickedTileY;
                } else if (snap == 2) {
                    x = DAT_TileMapState.DAT_ClickedTileX;
                }
            }
            // the field, not a local (a local loses the match)
            switch (DAT_TileMapState.currentMapperCommand) {
            // every case in full; the compiler shares the tails by itself
            case Map::M_MAPPER_DELETE:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_UNIT_ERASE);
                return;
            case Map::M_MAPPER_RAISE:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 1;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_RAISE_LAND);
                return;
            case Map::M_MAPPER_MOUNTAIN:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = 5;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_RAISE_HILL_OR_MOUNTAIN);
                return;
            case Map::M_MAPPER_HILL:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = 3;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_RAISE_HILL_OR_MOUNTAIN);
                return;
            case Map::M_MAPPER_LOWER:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = -1;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_RAISE_LAND);
                return;
            case Map::M_MAPPER_LAND:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_LAND);
                return;
            case Map::M_MAPPER_SEA:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_SEA;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_BEACH:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_BEACH;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_EQUALISE:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 1;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_TERRAIN_EQUALIZE);
                return;
            case Map::M_MAPPER_PLAIN1:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L2_PLATEAU_MEDIUM;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CREATE_PLATEAU);
                return;
            case Map::M_MAPPER_PLAIN2:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L2_PLATEAU_HIGH;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CREATE_PLATEAU);
                return;
            case Map::M_MAPPER_MIN:
            case Map::M_MAPPER_MAX:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = DAT_TileMapState.mapperMax;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_TERRAIN_MIN_MAX);
                return;
            // rockFlagStartNumber counts on with every rock placed and starts again after 3
            case Map::M_MAPPER_BIGROCK1:
            case Map::M_MAPPER_BIGROCK2:
            case Map::M_MAPPER_BIGROCK3:
            case Map::M_MAPPER_BIGROCK4:
            case Map::M_MAPPER_BIGROCK5: {
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = Map::M_MAPPER_BIGROCKS;
                DAT_GameSynchronyState.DAT_GameCommandParam3
                    = DAT_TileMapState.rockSizeIndex * 4 + DAT_TileMapState.rockFlagStartNumber;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_PLACE_ROCK_OR_TREE);
                int const next = DAT_TileMapState.rockFlagStartNumber + 1;
                DAT_TileMapState.rockFlagStartNumber = next;
                if (next >= 4) {
                    DAT_TileMapState.rockFlagStartNumber = 0;
                }
                return;
            }
            case Map::M_MAPPER_ROCKY:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_ROCKY;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_STONES:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_STONES_OR_DUNES;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            // param 4 is the river's kind: 0 river, 16 foam, 32 ripple; a ripple takes the brush size 1 (a ripple
            // is handed to HandleWallTerrainMouseDrag above, so its arm here is not reached)
            case Map::M_MAPPER_RIVER:
            case Map::M_MAPPER_FOAM:
            case Map::M_MAPPER_RIPPLE:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_RIVER;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = 0;
                if (DAT_TileMapState.currentMapperCommand == Map::M_MAPPER_FOAM) {
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = 16;
                }
                if (DAT_TileMapState.currentMapperCommand == Map::M_MAPPER_RIPPLE) {
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = 32;
                    DAT_GameSynchronyState.DAT_GameCommandParam2 = 1;
                }
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_FORD:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_FORD;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_BOULDERS:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_BOULDERS;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_PEBBLES:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_PEBBLES;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_IRON:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_IRON;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_OIL:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_OIL;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_MARSH:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_MARSH;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_NONE;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_DUGMOAT:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_MOAT;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_EARTH_AND_STONES;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_UNDUGMOAT:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_MOAT;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_MOAT_UNDUG;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_DIRT:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_EARTH_AND_STONES;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_GRASS:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_OASIS_GRASS;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            case Map::M_MAPPER_SCRUB:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_SCRUB;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            // a tree's, a shrub's and an animal's kind is its mapper value
            case Map::M_MAPPER_TREE_OLIVE:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = Map::M_MAPPER_TREE_OLIVE;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_PLACE_ROCK_OR_TREE);
                return;
            case Map::M_MAPPER_TREE_DATE:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = Map::M_MAPPER_TREE_DATE;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_PLACE_ROCK_OR_TREE);
                return;
            case Map::M_MAPPER_SHRUB_NEEDLE_PALM_A:
            case Map::M_MAPPER_SHRUB_NEEDLE_PALM_B:
            case Map::M_MAPPER_SHRUB_NEEDLE_PALM_C:
            case Map::M_MAPPER_SHRUB_NEEDLE_PALM_D:
            case Map::M_MAPPER_SHRUB_NEEDLE_PALM_E:
            case Map::M_MAPPER_SHRUB_PYGMY_A:
            case Map::M_MAPPER_SHRUB_PYGMY_B:
            case Map::M_MAPPER_SHRUB_PYGMY_C:
            case Map::M_MAPPER_SHRUB_PYGMY_D:
            case Map::M_MAPPER_SHRUB_PYGMY_E:
            case Map::M_MAPPER_SHRUB_PIPE_CACTUS:
            case Map::M_MAPPER_SHRUB_SUCCULENT:
            case Map::M_MAPPER_SHRUB_CYCAD:
            case Map::M_MAPPER_SHRUB_PRICKLYPEAR:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.currentMapperCommand;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_PLACE_ROCK_OR_TREE);
                return;
            case Map::M_MAPPER_TREE_COCONUT:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = Map::M_MAPPER_TREE_COCONUT;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_PLACE_ROCK_OR_TREE);
                return;
            case Map::M_MAPPER_TREE_CHERRY:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = Map::M_MAPPER_TREE_CHERRY;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_PLACE_ROCK_OR_TREE);
                return;
            case Map::M_MAPPER_DEER:
            case Map::M_MAPPER_LION:
            case Map::M_MAPPER_RABBIT:
            case Map::M_MAPPER_CAMEL:
            case Map::M_MAPPER_CROW_SEAGULL:
            case Map::M_MAPPER_SEAGULL:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.currentMapperCommand;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CREATE_ANIMAL);
                return;
            case Map::M_MAPPER_DUNES:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::LogicHelpers::L2_STONES_OR_DUNES;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            // stored as -128: the thick scrub's 128 as a signed char
            case Map::M_MAPPER_SCRUBGRASS:
                DAT_GameSynchronyState.DAT_GameCommandParam0 = x;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = y;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.editorActiveBrush;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_NONE;
                DAT_GameSynchronyState.DAT_GameCommandParam4 = (char)Map::LogicHelpers::L2_THICK_SCRUB;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SET_TERRAIN);
                return;
            }
        }

    }
}
}
