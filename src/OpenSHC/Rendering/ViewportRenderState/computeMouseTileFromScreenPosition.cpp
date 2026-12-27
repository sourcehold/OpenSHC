#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapRenderDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E6260
    // FUNCTION: STRONGHOLDCRUSADER 0x004E5ED0
    void ViewportRenderState::computeMouseTileFromScreenPosition(int screenX, int screenY)
    {
        int probeScreenY = screenY - 8;
        int foundTile = 0;
        int orientationBase = 8;

        this->viewportState.isCursorOnWallOrKeep = 0;
        this->viewportState.cursorTile = 0;
        this->viewportState.mouseX = 0;
        this->viewportState.mouseY = 0;
        if (this->viewportState.isMouseInViewport == 0) {
            return;
        }

        int quadrantX;
        if (this->viewportState.isZoomedOut == 0) {
            quadrantX = ((this->viewportState.viewportX % 32 - this->windowX) + screenX) >> 1 & 0xf;
        } else {
            quadrantX = ((this->viewportState.viewportX % 32 + screenX * 2) - this->windowX) >> 1 & 0xf;
        }

        if (DAT_TileMapState.mapOrientation == 0) {
            orientationBase = 8;
        } else if (DAT_TileMapState.mapOrientation == 6) {
            orientationBase = 80408;
        } else if (DAT_TileMapState.mapOrientation == 4) {
            orientationBase = 160808;
        } else if (DAT_TileMapState.mapOrientation == 2) {
            orientationBase = 241208;
        }
        int probeOffset = -8;

        // a do-while on purpose: the same loop as a for adds an entry test the original does not have (0.88 -> 0.59)
        do {
            if ((DAT_TileMapState.disableElevationRendering != 0 || DAT_TileMapState.flatViewToggleValue2 != 0)
                && probeOffset != -8) {
                break;
            }

            int lookupIndex;
            int tileRowY;
            if (this->viewportState.isZoomedOut == 0) {
                int unclampedY = (this->viewportState.viewportY - this->windowY) + 8 + probeScreenY;
                tileRowY = ((this->viewportState.viewportY % 16 - this->windowY) + probeScreenY - 8) & 0xf;
                int unclampedX = (screenX - this->windowX) + this->viewportState.viewportX;
                lookupIndex = (unclampedX / 32) + (unclampedY / 16) * 401 + orientationBase;
            } else {
                int unclampedX = ((screenX * 2 + 160) - this->windowX) + this->viewportState.viewportX;
                tileRowY = ((this->viewportState.viewportY % 16 - this->windowY) + probeScreenY * 2 + 8) & 0xf;
                int unclampedY = (this->viewportState.viewportY - this->windowY) + 8 + probeScreenY * 2;
                lookupIndex = (unclampedY / 16) * 401 + (unclampedX / 32) + orientationBase;
            }

            int quadrant = DAT_MapRenderDefinedData.screenPointQuadrants[tileRowY][quadrantX];
            if (quadrant == 1) {
                lookupIndex += 200;
            } else if (quadrant == 2) {
                lookupIndex += 201;
            } else if (quadrant == 3) {
                lookupIndex += 401;
            }

            int tile = this->screenPointToTileNumber[lookupIndex];
            if ((DAT_TileMapState.LogicLayer[tile] & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                != 0) {
                break;
            }

            int tileHeightOffset = DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[tile]];
            if ((DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) != 0) {
                int const buildingID = DAT_TileMapState.BuildingLayer[tile];
                tileHeightOffset += DAT_BuildingsState.getBuildingHeightForBuildingID(buildingID);
            }
            if (this->viewportState.isZoomedOut != 0) {
                tileHeightOffset /= 2;
            }

            if ((probeOffset - tileHeightOffset) + 8 + screenY <= screenY
                || DAT_TileMapState.disableElevationRendering != 0 || DAT_TileMapState.flatViewToggleValue2 != 0) {
                foundTile = tile;
            }

            probeScreenY++;
            probeOffset++;
        } while (probeOffset < 255);

        this->viewportState.mouseAtomRefFloorTile = foundTile;
        if (DAT_TileMapState.PathConnectionLayer[foundTile] == 0
            || (DAT_TileMapState.LogicLayer[foundTile] & Map::LogicHelpers::L_CRENEL) != 0) {
            int neighbourTile
                = DAT_TileMapState.directionTranslationMatrix[this->tileTranslationMatrix_YComponent[foundTile]]
                                                             [(DAT_TileMapState.screenSouthEastDirection + 4) % 8]
                + foundTile;
            uint tileFlags = DAT_TileMapState.LogicLayer[foundTile];
            if ((tileFlags & Map::LogicHelpers::L_MOAT) == 0) {
                if ((tileFlags & Map::LogicHelpers::L_CRENEL) != 0) {
                    if ((DAT_TileMapState.LogicLayer[neighbourTile] & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                        foundTile = neighbourTile;
                    }
                } else if ((tileFlags & Map::LogicHelpers::L_BUILDING) != 0) {
                    switch (DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[foundTile]].buildingType) {
                    case OpenSHC::Map::Buildings::BT_MANORHOUSE:
                    case OpenSHC::Map::Buildings::BT_STONEKEEP:
                    case OpenSHC::Map::Buildings::BT_STRONGHOLD:
                    case OpenSHC::Map::Buildings::BT_KEEPFOUR:
                    case OpenSHC::Map::Buildings::BT_KEEPFIVE:
                    case OpenSHC::Map::Buildings::BT_TOWER:
                    case OpenSHC::Map::Buildings::BT_TOWER1:
                    case OpenSHC::Map::Buildings::BT_TOWER2:
                    case OpenSHC::Map::Buildings::BT_TOWER3:
                    case OpenSHC::Map::Buildings::BT_TOWER4:
                    case OpenSHC::Map::Buildings::BT_TOWER5:
                        if ((DAT_TileMapState.LogicLayer[neighbourTile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                            != 0) {
                            foundTile = neighbourTile;
                        }
                        break;
                    default:
                        foundTile = 0;
                        break;
                    }
                } else {
                    foundTile = 0;
                }
            }
        }

        if ((DAT_TileMapState.LogicLayer[foundTile]
                & (Map::LogicHelpers::L_WALL_OR_GATEHOUSE | Map::LogicHelpers::L_CRENEL
                    | Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                != 0
            && (DAT_TileMapState.LogicLayer[foundTile] & Map::LogicHelpers::L_STOCKPILE) == 0) {
            this->viewportState.isCursorOnWallOrKeep = 1;
        }
        this->viewportState.cursorTile = foundTile;
        this->viewportState.cursorPitchDitchID = 0;
        if (foundTile != 0) {
            this->viewportState.mouseY = this->tileTranslationMatrix_YComponent[foundTile];
            this->viewportState.mouseX = foundTile - this->translationMatrix[this->viewportState.mouseY].addXgetTile;
            if (DAT_TileMapState.flatViewToggleValue1 != 0) {
                foundTile = this->viewportState.mouseFlatTile;
            }
            this->viewportState.enemyMoatAtCursor = DAT_TileMapState.LogicLayer[foundTile] & Map::LogicHelpers::L_MOAT;
            this->viewportState.diggableMoatAtCursor
                = DAT_TileMapState.LogicLayer[foundTile] & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
            int moatID = DAT_TileMapState.returnOwnedMoatAtTile(foundTile);
            if (moatID == 0) {
                this->viewportState.enemyMoatAtCursor = 0;
                this->viewportState.diggableMoatAtCursor = 0;
            }
            this->viewportState.ownMoatAtCursor = this->viewportState.enemyMoatAtCursor;
            if (DAT_GameState.mapAndTime.playerTeams[DAT_TileMapState.moats[moatID].owner]
                == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                this->viewportState.enemyMoatAtCursor = 0;
            } else {
                this->viewportState.diggableMoatAtCursor = 0;
                this->viewportState.ownMoatAtCursor = 0;
            }
            if ((DAT_TileMapState.LogicLayer[foundTile] & Map::LogicHelpers::L_PLAIN2_AND_PITCH) != 0) {
                this->viewportState.cursorPitchDitchID = DAT_TileMapState.getPitchDitchIDForTile(foundTile);
            }
        } else {
            this->viewportState.mouseY = 0;
            this->viewportState.mouseX = 0;
            this->viewportState.isCursorOnWallOrKeep = 0;
            this->viewportState.enemyMoatAtCursor = 0;
            this->viewportState.diggableMoatAtCursor = 0;
            this->viewportState.ownMoatAtCursor = 0;
        }
    }

}
}
