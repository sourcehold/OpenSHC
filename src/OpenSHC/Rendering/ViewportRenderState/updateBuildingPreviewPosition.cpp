#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapRenderDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

// The compiler intrinsic _WriteBarrier() emits no code.
extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::Map::Buildings::BuildingTypeShort;
    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
    using OpenSHC::UI::Enums::MenuViewType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E87C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004E8430
    void ViewportRenderState::updateBuildingPreviewPosition(int mouseXScreenSpace, int mouseYScreenSpace)
    {
        int lookupIndex = 8;

        this->viewportState.isMouseInViewport = 1;
        if (mouseYScreenSpace - this->windowY < 0) {
            this->viewportState.isMouseInViewport = 0;
        }
        if (mouseYScreenSpace - this->windowY >= this->screenPixelHeight) {
            this->viewportState.isMouseInViewport = 0;
        }
        if (mouseXScreenSpace - this->windowX < 0) {
            this->viewportState.isMouseInViewport = 0;
        }
        if (mouseXScreenSpace - this->windowX >= this->screenPixelWidth) {
            this->viewportState.isMouseInViewport = 0;
        }

        if (DAT_TextureRenderCoreObject.activeMenuTabIndex != 0) {
            int const tab = DAT_TextureRenderCoreObject.activeMenuTabIndex - 1;
            for (int i = 0; DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][0].x != -1; i++) {
                if (mouseXScreenSpace
                        >= DAT_MenuHandlerState.x + DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][0].x
                    && mouseXScreenSpace <= DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][1].x
                            + DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][0].x + DAT_MenuHandlerState.x
                    && mouseYScreenSpace
                        >= DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][0].y + DAT_MenuHandlerState.y
                    && mouseYScreenSpace <= DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][1].y
                            + DAT_MapRenderDefinedData.menuTabPanelRects[tab][i][0].y + DAT_MenuHandlerState.y) {
                    this->viewportState.isMouseInViewport = 0;
                    return;
                }
            }
        }

        if (this->viewportState.isMouseInViewport == 0) {
            if (DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_BUILD_MENU) {
                return;
            }
            if (DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_SIEGETENT_BATTERINGRAM
                && DAT_TileMapState.unitSelectionMode != 1) {
                return;
            }

            mouseXScreenSpace = 0;
            mouseYScreenSpace = 0;
            DAT_MinimapViewState.convertMinimapClickToTileXY(&mouseXScreenSpace, &mouseYScreenSpace);
            if (mouseXScreenSpace == -1) {
                return;
            }

            int minimapTile = this->translationMatrix[mouseYScreenSpace].addXgetTile + mouseXScreenSpace;
            this->viewportState.mouseRuinBuildingType = 0;
            this->viewportState.mouseTileBuildingID = DAT_TileMapState.BuildingLayer[minimapTile];
            this->viewportState.mouseTileUnitID = DAT_TileMapState.UnitLayer[minimapTile];
            this->viewportState.mouseRayEntityID = DAT_TileMapState.EntityLayer[minimapTile];

            int minimapGateTile = 0;
            short minimapBuildingID = DAT_TileMapState.BuildingLayer[minimapTile];
            if (minimapBuildingID <= 0
                && (DAT_TileMapState.LogicLayer[minimapTile] & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                minimapGateTile = minimapTile;
            } else if (DAT_TileMapState.BuildingLayer[minimapTile] <= 0) {
                this->viewportState.mouseRuinBuildingType = DAT_TileMapState.BuildingWasLayer[minimapTile];
            }
            if (0 <= minimapGateTile) {
                this->viewportState.mouseRayBuildingID = 0;
                this->viewportState.cursorWallTile = minimapGateTile;
            }

            this->viewportState.mouseX = mouseXScreenSpace;
            this->viewportState.mouseTileX = mouseXScreenSpace;
            this->viewportState.mouseAtomRefFloorTile = minimapTile;
            this->viewportState.cursorTile = minimapTile;
            this->viewportState.mouseFlatTile = minimapTile;
            this->viewportState.mouseY = mouseYScreenSpace;
            this->viewportState.mouseTileY = mouseYScreenSpace;
            this->viewportState.enemyMoatAtCursor
                = DAT_TileMapState.LogicLayer[minimapTile] & Map::LogicHelpers::L_MOAT;
            if (DAT_TileMapState.returnOwnedMoatAtTile(minimapTile) == 0) {
                this->viewportState.enemyMoatAtCursor = 0;
            }
            this->viewportState.diggableMoatAtCursor
                = DAT_TileMapState.LogicLayer[minimapTile] & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
            return;
        }

        int quadrantX;
        int quadrantY;
        if (this->viewportState.isZoomedOut == 0) {
            quadrantX = ((this->viewportState.viewportX % 32 - this->windowX) + mouseXScreenSpace) >> 1 & 0xf;
            quadrantY = (this->viewportState.viewportY % 16 - this->windowY) + mouseYScreenSpace - 8;
        } else {
            quadrantX = ((this->viewportState.viewportX % 32 + mouseXScreenSpace * 2) - this->windowX) >> 1 & 0xf;
            quadrantY = (this->viewportState.viewportY % 16 + mouseYScreenSpace * 2 - 8) - this->windowY;
        }
        quadrantY &= 0xf;

        // the orientation's first index in screenPointToTileNumber; an if chain, a for loop loses the match
        if (DAT_TileMapState.mapOrientation == 0) {
            lookupIndex = 8;
        } else if (DAT_TileMapState.mapOrientation == 6) {
            lookupIndex = 80408;
        } else if (DAT_TileMapState.mapOrientation == 4) {
            lookupIndex = 160808;
        } else if (DAT_TileMapState.mapOrientation == 2) {
            lookupIndex = 241208;
        }

        if (this->viewportState.isZoomedOut == 0) {
            int const unclampedY = (this->viewportState.viewportY - this->windowY) + mouseYScreenSpace + 8;
            int const unclampedX = (this->viewportState.viewportX - this->windowX) + mouseXScreenSpace;
            lookupIndex += unclampedX / 32 + unclampedY / 16 * 401;
        } else {
            int const unclampedY = ((mouseYScreenSpace * 2 + 8) - this->windowY) + this->viewportState.viewportY;
            int const unclampedX = ((mouseXScreenSpace * 2 + 160) - this->windowX) + this->viewportState.viewportX;
            lookupIndex += unclampedX / 32 + unclampedY / 16 * 401;
        }
        int quadrant = DAT_MapRenderDefinedData.screenPointQuadrants[quadrantY][quadrantX];
        if (quadrant == 1) {
            lookupIndex += 200;
        } else if (quadrant == 2) {
            lookupIndex += 201;
        } else if (quadrant == 3) {
            lookupIndex += 401;
        }

        this->viewportState.mouseFlatTile = this->screenPointToTileNumber[lookupIndex];
        this->viewportState.mouseTileLogic = DAT_TileMapState.EntityLayer[this->viewportState.mouseFlatTile];
        this->viewportState.mouseTileLogic = DAT_TileMapState.LogicLayer[this->viewportState.mouseFlatTile];
        this->viewportState.mouseTileBuildingID = DAT_TileMapState.BuildingLayer[this->viewportState.mouseFlatTile];
        this->viewportState.mouseTileUnitID = DAT_TileMapState.UnitLayer[this->viewportState.mouseFlatTile];
        this->viewportState.mouseRuinBuildingType = 0;

        if (this->viewportState.mouseRayUnitID != 0) {
            this->viewportState.mouseRayLastUnitID = this->viewportState.mouseRayUnitID;
            this->viewportState.mouseRayLastUnitTime = timeGetTime();
            if (DAT_UnitsState.units[this->viewportState.mouseRayUnitID].unitType == OpenSHC::Map::Units::UT_S_TOWER
                && DAT_UnitsState.units[this->viewportState.mouseRayUnitID].state.siegeTower
                    == OpenSHC::Map::Units::States::USTW_DOCKED) {
                this->viewportState.mouseRayBuildingID
                    = DAT_UnitsState.units[this->viewportState.mouseRayUnitID].workplaceBuildingID_1;
                this->viewportState.mouseRayUnitID = 0;
            }
        }

        // the micro x is stored and read back from the member: its load is a block-local temporary (one step of
        // the scratch register rotation), the read back leaves no instruction
        this->viewportState.mouseMicroX = DAT_MapRenderDefinedData.pixelMicroX[quadrantY][quadrantX];
        int subY = DAT_MapRenderDefinedData.pixelMicroY[quadrantY][quadrantX];
        this->viewportState.mouseMicroY = subY;
        int const subX = this->viewportState.mouseMicroX * 2;
        this->viewportState.mouseMicroOffsetX = DAT_UnitPropertiesDefinedData.microPositionOffsets[subY * 8][subX];
        this->viewportState.mouseMicroOffsetY = DAT_UnitPropertiesDefinedData.microPositionOffsets[subY * 8][subX + 1];
        this->setupMouseTileXYFromFlatTile();
        int const flatTile = this->viewportState.mouseFlatTile;
        int lastBuildingID = -1;
        int hoveredBuildingID = -1;
        int hoveredGateTile = -1;
        short hoveredBuildingLayer = DAT_TileMapState.BuildingLayer[flatTile];
        if (hoveredBuildingLayer <= 0
            && (DAT_TileMapState.LogicLayer[flatTile] & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
            hoveredGateTile = flatTile;
        } else if (DAT_TileMapState.BuildingLayer[flatTile] <= 0) {
            this->viewportState.mouseRuinBuildingType = DAT_TileMapState.BuildingWasLayer[flatTile];
        }

        // back to the orientation's first index, for the probe below (again an if chain: a for loop loses the match)
        lookupIndex = 8;
        if (DAT_TileMapState.mapOrientation == 0) {
            lookupIndex = 8;
        } else if (DAT_TileMapState.mapOrientation == 6) {
            lookupIndex = 80408;
        } else if (DAT_TileMapState.mapOrientation == 4) {
            lookupIndex = 160808;
        } else if (DAT_TileMapState.mapOrientation == 2) {
            lookupIndex = 241208;
        }

        int zoomDivisor = 1;
        if (this->viewportState.isZoomedOut != 0) {
            zoomDivisor = 2;
        }

        for (int probeOffset = -8; probeOffset < 255; probeOffset++) {
            int const probeScreenY = mouseYScreenSpace + probeOffset;
            int const probeDoubledY = probeScreenY * 2 + 24;
            if ((DAT_TileMapState.disableElevationRendering != 0 || DAT_TileMapState.flatViewToggleValue2 != 0)
                && probeOffset != -8) {
                break;
            }

            int probeIndex;
            int probeRowY;
            if (this->viewportState.isZoomedOut == 0) {
                int probeY = (this->viewportState.viewportY - this->windowY) + 16 + probeScreenY;
                int probeX = (this->viewportState.viewportX - this->windowX) + mouseXScreenSpace;
                probeRowY = ((this->viewportState.viewportY % 16 - this->windowY) + probeScreenY) & 0xf;
                probeIndex = (probeX / 32) + (probeY / 16) * 401 + lookupIndex;
            } else {
                int probeX = ((mouseXScreenSpace * 2 + 160) - this->windowX) + this->viewportState.viewportX;
                int const windowTop = this->windowY;
                probeRowY = ((this->viewportState.viewportY % 16 - windowTop) + probeDoubledY) & 0xf;
                int probeY = (this->viewportState.viewportY - windowTop) + probeDoubledY;
                probeIndex = (probeY / 16) * 401 + (probeX / 32) + lookupIndex;
            }

            int probeQuadrant = DAT_MapRenderDefinedData.screenPointQuadrants[probeRowY][quadrantX];
            if (probeQuadrant == 1) {
                probeIndex += 200;
            } else if (probeQuadrant == 2) {
                probeIndex += 201;
            } else if (probeQuadrant == 3) {
                probeIndex += 401;
            }

            int probeTile = this->screenPointToTileNumber[probeIndex];
            if ((DAT_TileMapState.LogicLayer[probeTile]
                    & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                != 0) {
                break;
            }

            int probeBuildingID = DAT_TileMapState.BuildingLayer[probeTile];
            // The wall arm is the first arm in the code but the last one to get its scratch registers (its height
            // index takes edx, the ruin arm's eax). So its body stands behind the building arm's test, where the
            // building arm falls into it (the flag test is threaded away), and the compiler moves it up into the
            // goto after register allocation. _WriteBarrier() emits no code; it keeps the goto's block from being
            // folded into the wall test before that.
            int isWallProbe = 0;
            if (probeBuildingID <= 0) {
                if ((DAT_TileMapState.LogicLayer[probeTile] & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                    _WriteBarrier();
                    isWallProbe = 1;
                    goto checkWallProbe;
                } else {
                    if (probeScreenY
                                - DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[probeTile]]
                                    / zoomDivisor
                            <= mouseYScreenSpace
                        || DAT_TileMapState.disableElevationRendering != 0
                        || DAT_TileMapState.flatViewToggleValue2 != 0) {
                        hoveredBuildingID = -1;
                        this->viewportState.mouseRuinBuildingType = DAT_TileMapState.BuildingWasLayer[probeTile];
                    }
                }
            } else if (probeBuildingID != this->viewportState.mouseTileBuildingID
                && probeBuildingID != hoveredBuildingID && probeBuildingID != lastBuildingID) {
                if ((probeScreenY
                        - DAT_GMImageHeaders.imh[DAT_TileMapState.GfxLayer[probeTile]].tileOffset / zoomDivisor)
                        - DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[probeTile]]
                            / zoomDivisor
                    <= mouseYScreenSpace) {
                    hoveredBuildingID = probeBuildingID;
                    hoveredGateTile = -1;
                }
            checkWallProbe:
                if (isWallProbe != 0) {
                    if (probeScreenY
                                - DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[probeTile]]
                                    / zoomDivisor
                            <= mouseYScreenSpace
                        || DAT_TileMapState.disableElevationRendering != 0
                        || DAT_TileMapState.flatViewToggleValue2 != 0) {
                        hoveredBuildingID = -1;
                        hoveredGateTile = probeTile;
                    }
                    continue;
                }
                lastBuildingID = probeBuildingID;
            }
        }

        this->viewportState.cursorWallTile = 0;
        if (hoveredBuildingID != -1) {
            BuildingTypeShort hoveredBuildingType = DAT_BuildingsState.buildings[hoveredBuildingID].buildingType;
            if ((hoveredBuildingType == OpenSHC::Map::Buildings::BT_GRANARY
                    || hoveredBuildingType == OpenSHC::Map::Buildings::BT_ARMORY)
                && DAT_BuildingsState.buildings[hoveredBuildingID].buildingIsVisuallyActive != 0) {
                this->viewportState.mouseRayBuildingID = hoveredBuildingID;
                this->viewportState.mouseRayUnitID = 0;
            }
        } else if (hoveredGateTile >= 0) {
            this->viewportState.mouseRayBuildingID = 0;
            this->viewportState.cursorWallTile = hoveredGateTile;
        }

        if (this->viewportState.mouseRuinBuildingType != 0) {
            uint textNumInGroup = this->viewportState.mouseRuinBuildingType;
            switch (this->viewportState.mouseRuinBuildingType) {
            case 86:
                textNumInGroup = 74;
                break;
            case 87:
                textNumInGroup = 75;
                break;
            case 88:
                textNumInGroup = 76;
                break;
            case 89:
                textNumInGroup = 77;
                break;
            case 79:
                textNumInGroup = 78;
                break;
            case 41:
                textNumInGroup = 42;
                break;
            case 42:
                textNumInGroup = 44;
                break;
            }
            // set the text also for ruins tooltip: "This was a Round Tower"
            DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(5, 78, textNumInGroup, 0, 40, -1);
        }

        this->computeMouseTileFromScreenPosition(mouseXScreenSpace, mouseYScreenSpace);
    }

}
}
