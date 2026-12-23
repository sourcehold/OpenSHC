#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/IO/Graphics/GmIDInt.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/EntityTypeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitStateShort.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_00ed3148.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_GmImageAddressToBeRendered.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MapRenderDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_DrawSomeX.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_DrawSomeY.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_ImageID.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_RowsLeft.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_SecondBlitImageIndex.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_WhatToDraw.hpp"
#include "OpenSHC/Globals/DAT_RenderMap_YOffset.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"
#include "OpenSHC/Globals/INT_00ed314c.hpp"
#include "OpenSHC/Globals/INT_00ed3154.hpp"
#include "OpenSHC/Globals/INT_00ed315c.hpp"

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::IO::Graphics::GmIDInt;
    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::Map::Buildings::BuildingTypeShort;
    using OpenSHC::Map::Entities::EntityType;
    using OpenSHC::Map::Entities::EntityTypeShort;
    using OpenSHC::Map::Units::UnitLogicState;
    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::Map::Units::UnitTypeShort;
    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::Map::Units::States::UnitStateShort;
    using OpenSHC::Rendering::ScreenResolutionEnum;
    using OpenSHC::Rendering::Enums::RenderTarget;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
    using OpenSHC::UI::Enums::MenuModalType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004E8CF0
    void ViewportRenderState::renderMap()
    {
        // declared ahead of their first assignment: folding them in changes the code (each one measured)
        short* miscDisplayTile;
        int rowStartTileUnk;
        EntityTypeShort currentEntityType;
        UnitStateShort currentUnitState;
        short drawWidthUnk;
        short unitBuildingHeight;
        UnitTypeShort currentUnitType;
        BuildingTypeShort currentBuildingType;
        int pixelColour;
        ushort miscDisplay;
        GmID floaterGmID;
        BOOLEnum terrainDrawnUnk;
        BOOLEnum innerColumn;
        BOOLEnum wallDrawnUnk;
        byte byteValueUnk;
        int layerTileIndex;
        short* drawPosField;
        int imageIndexUnk;
        int lowBitsUnk;
        int shortValueUnk;
        int _visualTileOffset;
        int* whiteCapFrames;
        uint isMainTileUnk;
        int valueUnk;
        int _numberToDisplay;
        short heightUnk;
        int yOffsetUnk;
        int scratchUnk;
        int assassinDistance;
        int imageIndex;
        int offF;
        int offG;
        int flagY;
        int offH;
        int offI;
        int flagYB;
        int frameUnk;
        int boundUnk;
        uint indexUnk;
        short unitDrawX;
        short drawYOffsetA;
        short field86A;
        short graphicSizeA;
        short field88A;
        short drawYOffsetB;
        short drawYOffsetC;
        short field86B;
        short graphicSizeB;
        short field88B;
        short drawYOffsetD;
        short field6e;
        short blendA;
        short blendB;
        int overlayPicture;
        int columnUnk;
        uint idUnk;
        int unitID;
        int drawLimitUnk;
        uint entityID;
        uint tileBuildingID;
        int _vpWidthPlus1_1;
        int zoomColumnUnk;
        uint _displayLayerLogicalValue;
        int _zoomOffset;
        int waveFrameUnk;
        int entityStep;
        int* screenTileRow;
        int renderPass;
        int row;
        int savedHeightUnk;
        uint alphaUnk;
        int _vpWidthPlus1;
        int _tile;
        int tileIndex;
        int offsetX;
        int offsetY;
        int _yOffset_01;
        int unitVanish;
        int unitField64;
        int imageA;
        int offA;
        int offB;
        int offC;
        int imageB;
        int imageC;
        int flagX;
        int imageD;
        int offD;
        int offE;
        int imageE;
        int imageF;
        int flagXB;
        int selectX;
        BOOLEnum _flatView;
        int _viewportHeight;
        int viewportWidth;

        columnUnk = 0;
        boundUnk = 0;
        _displayLayerLogicalValue = 0;
        renderPass = 0;
        drawLimitUnk = 600;
        _flatView = FALSE;
        int entitiesDrawn = 0;
        _zoomOffset = 0;
        pixelColour = 0;
        if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
            drawLimitUnk = 768;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
            drawLimitUnk = 1024;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
            drawLimitUnk = 1200;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
            drawLimitUnk = 720;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
            drawLimitUnk = 900;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
            drawLimitUnk = 1080;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
            drawLimitUnk = 1200;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
            drawLimitUnk = 1440;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
            drawLimitUnk = 1600;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
            drawLimitUnk = 768;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
            drawLimitUnk = 1050;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
            drawLimitUnk = 900;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
            drawLimitUnk = 768;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
            drawLimitUnk = 600;
        }
        this->updateWaterAnimationFrames();
        this->assignRandomTiles();
        if ((DAT_TileMapState.flatViewToggleValue1 != 0) && (DAT_TileMapState.flatViewToggleValue2 != 0)) {
            _flatView = TRUE;
        }
        if (this->viewportState.isZoomedOut != 0) {
            boundUnk = 4;
            _zoomOffset = 4;
        }
        _viewportHeight = this->viewportState.viewportHeight;
        _vpWidthPlus1_1 = _viewportHeight + 1;
        this->viewportState.rowStartDrawX = boundUnk * 32 + 70;
        boundUnk = this->viewportState.viewportWidth + 42;
        DAT_RenderMap_DrawSomeY = 8;
        if (DAT_TileMapState.mapOrientation == 0) {
        // another orientation shares this offset, as in the original
        orientationZeroOffset:
            _visualTileOffset = 8;
        } else if (DAT_TileMapState.mapOrientation == 6) {
            _visualTileOffset = 80408;
        } else if (DAT_TileMapState.mapOrientation == 4) {
            _visualTileOffset = 160808;
        } else {
            _visualTileOffset = 241208;
            if (DAT_TileMapState.mapOrientation != 2)
                goto orientationZeroOffset;
        }
        if (this->viewportState.field_0x94 != 0) {
            if (this->viewportState.isZoomedOut == 0) {
                columnUnk = 64;
                renderPass = 8;
            } else {
                columnUnk = 128;
                renderPass = 16;
            }
            DAT_RenderMap_DrawSomeY = columnUnk + 8;
        }
        _yOffset_01 = (this->viewportState.viewportY + columnUnk) / 16;
        layerTileIndex = (this->viewportState.viewportX / 32) + _visualTileOffset;
        /*
          ***
           This piece of logic together with the huge array in the ViewportState gets
           the tile the top left corner of the screen is showing, offset by some margin
           to the right, not sure why that applies
           ***
         */

        rowStartTileUnk = layerTileIndex - 2 + _yOffset_01 * 401;
        this->resetBatchedRender();
        _tile = this->screenPointToTileNumber[rowStartTileUnk + 2];
        tileIndex = this->tileTranslationMatrix_YComponent[_tile];
        _tile -= this->translationMatrix[tileIndex].addXgetTile;
        offsetX = this->viewportState.centerTileOffsetX;
        offsetY = this->viewportState.centerTileOffsetY;
        if (DAT_TileMapState.mapOrientation == 6) {
            valueUnk = -offsetY;
            offsetY = offsetX;
            offsetX = valueUnk;
        } else if (DAT_TileMapState.mapOrientation == 4) {
            offsetY = -offsetY;
            offsetX = -offsetX;
        } else if (DAT_TileMapState.mapOrientation == 2) {
            valueUnk = offsetY;
            offsetX = -offsetX;
            offsetY = offsetX;
            offsetX = valueUnk;
        }
        this->viewportState.tileCenterX = offsetY + _tile;
        this->viewportState.tileCenterY = offsetX + tileIndex;
        DAT_TextureRenderCoreObject.isZoom2 = this->viewportState.isZoomedOut;
        // the original loads the menu view (and the tab for the two in-game menus) here and uses it for nothing:
        // both arms of the test are the same and MSVC merges them after register allocation
        int menuView = DAT_GameCore.currentMenuViewType;
        if (menuView == UI::Enums::MVT_BUILD_MENU || menuView == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
            menuView = DAT_GameCore.activeMenuTab.tabType;
        }
        if (menuView == 0) {
            if (this->viewportState.isZoomedOut == 0) {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    columnUnk, DAT_WindowAndDirectDraw.resolutionY + 24);
            } else {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    columnUnk, DAT_WindowAndDirectDraw.resolutionY * 2 + 32);
            }
        } else {
            if (this->viewportState.isZoomedOut == 0) {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    columnUnk, DAT_WindowAndDirectDraw.resolutionY + 24);
            } else {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    columnUnk, DAT_WindowAndDirectDraw.resolutionY * 2 + 32);
            }
        }
        this->viewportState.ptrColor = DAT_WindowAndDirectDraw.surfacePointer_mapGame;
        this->viewportState.ptrColor += this->viewportState.currentCameraOffsetX + DAT_MouseState.screenSpaceX;
        this->viewportState.ptrColor += (this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY) * 4056;
        this->viewportState.mouseRayBuildingID = 0;
        this->viewportState.mouseRayUnitID = 0;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        for (columnUnk = 1; columnUnk < DAT_UnitsState.maxUnitCount; columnUnk++) {
            if (DAT_UnitsState.units[columnUnk].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE) {
                DAT_UnitsState.units[columnUnk].drawX = 0;
                DAT_UnitsState.units[columnUnk].drawY = 0;
                DAT_UnitsState.units[columnUnk].drawWidth = 0;
                DAT_UnitsState.units[columnUnk].drawHeight1 = 0;
            }
        }
        for (columnUnk = 1; columnUnk < DAT_BuildingsState.maxBuildingsCount; columnUnk++) {
            DAT_BuildingsState.buildings[columnUnk].visibleTileCount = 0;
        }
        for (row = renderPass; row < boundUnk; row++) {
            this->renderUnits();
            if (!(row < boundUnk - 42)
                && (DAT_TileMapState.LogicLayer[this->screenPointToTileNumber[_zoomOffset + rowStartTileUnk + 8]]
                       & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                    != 0) {
                break;
            }
            if (_vpWidthPlus1_1 == _viewportHeight + 1) {
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
                _vpWidthPlus1 = _viewportHeight;
            } else {
                _vpWidthPlus1 = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
            }
            for (columnUnk = _zoomOffset; columnUnk < _vpWidthPlus1; columnUnk = columnUnk + 1) {
                int const orientation = DAT_TileMapState.mapOrientation;
                layerTileIndex = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                DAT_00ed3148 = DAT_TileMapState.LogicLayer[layerTileIndex];
                if ((DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) != 0) {
                    DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[38] + 320;
                    DAT_RenderMap_YOffset = 0;
                    OpenSHC::Rendering::RenderTerrainTilesCenterPiece();
                } else {
                    /*
                      draw every tile
                     */

                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.GfxLayer[layerTileIndex];
                    if ((columnUnk < 2) || (innerColumn = TRUE, !(columnUnk < _vpWidthPlus1 - 2))) {
                        innerColumn = FALSE;
                    }
                    if (this->DAT_MapEditorDisplayLayer != 0) {
                        if (this->DAT_MapEditorDisplayLayer == 1) {
                            _displayLayerLogicalValue
                                = (uint)(short)DAT_TileMapState.PathConnectionLayer[layerTileIndex];
                        } else if (this->DAT_MapEditorDisplayLayer == 2) {
                            _displayLayerLogicalValue = (uint)(char)DAT_TileMapState.PathLinkageLayer[layerTileIndex];
                        }
                        if (_displayLayerLogicalValue != 0) {
                            if (this->DAT_MapEditorDisplayLayer == 2) {
                                _displayLayerLogicalValue &= 0xff;
                                _displayLayerLogicalValue = 255 - _displayLayerLogicalValue;
                                // one call for the three rotated orientations, as in the original
                                int rotateBy;
                                if (orientation == 2) {
                                    rotateBy = 6;
                                    goto rotateLinkage;
                                }
                                if (orientation == 4) {
                                    rotateBy = 4;
                                    goto rotateLinkage;
                                }
                                if (orientation == 6) {
                                    rotateBy = 2;
                                rotateLinkage:
                                    _displayLayerLogicalValue = DAT_DirectionAlgorithmState.rotateByteLeft(
                                        (byte)_displayLayerLogicalValue, rotateBy);
                                }
                                if ((int)_displayLayerLogicalValue >= 256) {
                                    _displayLayerLogicalValue -= 256;
                                }
                                DAT_GmImageAddressToBeRendered
                                    = GMFirstPictureIndex[38] + 64 + _displayLayerLogicalValue;
                            } else {
                                _displayLayerLogicalValue &= 0x3f;
                                DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[38] + _displayLayerLogicalValue;
                            }
                        }
                    }
                    _yOffset_01 = GMFirstPictureIndex[157];
                    entityID = (uint)DAT_TileMapState.EntityLayer[layerTileIndex];
                    short* const organism = &DAT_TileMapState.OrganismLayer[layerTileIndex];
                    // dead address-taking: the original keeps this pointer in a stack slot
                    if (false) {
                        void keepInMemory(short* const*);
                        keepInMemory(&organism);
                    }
                    valueUnk = *organism;
                    waveFrameUnk = 0;
                    INT_00ed3154 = 0;
                    if ((DAT_00ed3148
                            & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE
                                | Map::LogicHelpers::L_RIVER | Map::LogicHelpers::L_MARSH | Map::LogicHelpers::L_OIL))
                        != 0) {
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_SEA) != 0) {
                            idUnk = (uint)(short)DAT_TileMapState.RandomLayer[layerTileIndex];
                            INT_00ed315c = idUnk & 0x7f;
                            INT_00ed314c = idUnk & 0xf;
                            DAT_RenderMap_YOffset = 0;
                            DAT_RenderMap_RowsLeft = 8;
                            if ((DAT_TileMapState.Logic2Layer[layerTileIndex] & Map::LogicHelpers::L2_PLATEAU_HIGH)
                                != 0) {
                                INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c = this->animationFrame16 + INT_00ed314c;
                                if (INT_00ed314c >= 16) {
                                    INT_00ed314c -= 16;
                                }
                                DAT_GmImageAddressToBeRendered
                                    = DAT_TileMapState.GfxLayer[layerTileIndex] + INT_00ed314c;
                            } else {
                                miscDisplay = DAT_TileMapState.MiscDisplayLayer[layerTileIndex];
                                if ((miscDisplay & Map::LogicHelpers::MD_SEA_UNNAMED_0x80) != 0) {
                                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.GfxLayer[layerTileIndex]
                                        + DAT_MapRenderDefinedData
                                              .waveFrameOffsets[(this->animationFrame36 + INT_00ed314c / 2) % 12];
                                } else if ((miscDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                    int const gfx = DAT_TileMapState.GfxLayer[layerTileIndex];
                                    if (gfx == GMFirstPictureIndex[166] + 1500) {
                                        int const waveFrame = (this->animationFrame36 + INT_00ed315c) % 32;
                                        if (waveFrame < 18) {
                                            DAT_GmImageAddressToBeRendered = gfx + waveFrame % 6;
                                        } else {
                                            DAT_GmImageAddressToBeRendered
                                                = DAT_MapRenderDefinedData.waveFrameOffsets[waveFrame % 12] + 1488
                                                + GMFirstPictureIndex[166];
                                        }
                                    } else if (gfx == GMFirstPictureIndex[166] + 1506) {
                                        int const waveFrame = (this->animationFrame36 + INT_00ed315c) % 32;
                                        if (waveFrame < 18) {
                                            DAT_GmImageAddressToBeRendered = gfx + waveFrame % 12;
                                        } else {
                                            DAT_GmImageAddressToBeRendered
                                                = DAT_MapRenderDefinedData.waveFrameOffsets[waveFrame % 12] + 1488
                                                + GMFirstPictureIndex[166];
                                        }
                                    } else if (gfx == GMFirstPictureIndex[166] + 1518) {
                                        int const waveFrame = (this->animationFrame36 + INT_00ed315c) % 32;
                                        if (waveFrame < 18) {
                                            DAT_GmImageAddressToBeRendered = gfx + waveFrame % 18;
                                        } else {
                                            DAT_GmImageAddressToBeRendered
                                                = DAT_MapRenderDefinedData.waveFrameOffsets[waveFrame % 12] + 1488
                                                + GMFirstPictureIndex[166];
                                        }
                                    }
                                } else {
                                    if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                        DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.GfxLayer[layerTileIndex]
                                            + DAT_MapRenderDefinedData.seaShoreFrameOffsets[this->animationFrame32]
                                                * 34;
                                    } else {
                                        if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) == 0) {
                                            INT_00ed314c = idUnk & 7;
                                            whiteCapFrames = this->landscapeSeaWhiteCapsAnimationFrames;
                                            for (_yOffset_01 = 9; _yOffset_01 != 0; _yOffset_01--) {
                                                if (layerTileIndex == whiteCapFrames[-60]) {
                                                    waveFrameUnk = *whiteCapFrames + 1 + (idUnk & 3) * 8;
                                                }
                                                if (layerTileIndex == whiteCapFrames[-59]) {
                                                    waveFrameUnk = whiteCapFrames[1] + 1 + (idUnk & 3) * 8;
                                                }
                                                if (layerTileIndex == whiteCapFrames[-58]) {
                                                    waveFrameUnk = whiteCapFrames[2] + 1 + (idUnk & 3) * 8;
                                                }
                                                if (layerTileIndex == whiteCapFrames[-57]) {
                                                    waveFrameUnk = whiteCapFrames[3] + 1 + (idUnk & 3) * 8;
                                                }
                                                if (layerTileIndex == whiteCapFrames[-56]) {
                                                    waveFrameUnk = whiteCapFrames[4] + 1 + (idUnk & 3) * 8;
                                                }
                                                whiteCapFrames += 5;
                                            }
                                        }
                                    }
                                }
                            }
                            DAT_SFXState.notifyAmbientSoundEvent(2);
                            _yOffset_01 = GMFirstPictureIndex[157];
                        } else if ((DAT_00ed3148 & Map::LogicHelpers::L_RIVER) != 0) {
                            DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                            DAT_RenderMap_YOffset
                                = DAT_TileMapState
                                      .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                            byte const logic2 = DAT_TileMapState.Logic2Layer[layerTileIndex];
                            if ((logic2 & 200) != 0) {
                                INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c = DAT_TileMapState.WallGFXLayer[layerTileIndex] + this->animationFrame16;
                                DAT_GmImageAddressToBeRendered
                                    = INT_00ed314c % 16 + DAT_TileMapState.GfxLayer[layerTileIndex];
                            } else if ((logic2 & 7) != 0) {
                                INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c
                                    = DAT_TileMapState.WallGFXLayer[layerTileIndex] + this->animationFrame16 / 2;
                                DAT_GmImageAddressToBeRendered
                                    = INT_00ed314c % 8 + DAT_TileMapState.GfxLayer[layerTileIndex];
                            } else if ((logic2 & 0x10) != 0) {
                                INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c = DAT_TileMapState.WallGFXLayer[layerTileIndex] + this->animationFrame16;
                                DAT_GmImageAddressToBeRendered
                                    = INT_00ed314c % 16 + DAT_TileMapState.GfxLayer[layerTileIndex];
                            } else if ((logic2 & 0x20) != 0) {
                                INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c = (DAT_TileMapState.WallGFXLayer[layerTileIndex] >> 10)
                                    + this->animationFrame16 / 2;
                                DAT_GmImageAddressToBeRendered
                                    = INT_00ed314c % 8 + DAT_TileMapState.GfxLayer[layerTileIndex];
                            }
                            DAT_SFXState.notifyAmbientSoundEvent(7);
                            _yOffset_01 = GMFirstPictureIndex[157];
                        } else if (DAT_00ed3148
                            == (Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE | Map::LogicHelpers::L_MARSH
                                | Map::LogicHelpers::L_OIL)) {
                            DAT_RenderMap_YOffset
                                = DAT_TileMapState
                                      .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                            DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                            byteValueUnk = (byte)DAT_TileMapState.RandomLayer[layerTileIndex];
                            lowBitsUnk = byteValueUnk & 7;
                            if (this->slowAnimationTicked != 0) {
                                DAT_TileMapState.WallGFXLayer[layerTileIndex]++;
                            }
                            INT_00ed314c = (uint)DAT_TileMapState.WallGFXLayer[layerTileIndex];
                            // the marsh-frame arm first, as the original lays it out
                            if ((byteValueUnk & 7) == 0) {
                                if (INT_00ed314c >= 511) {
                                    DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                    INT_00ed314c = 0;
                                }
                                DAT_GmImageAddressToBeRendered
                                    = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsA[INT_00ed314c]
                                    + (uint)DAT_TileMapState.GfxLayer[layerTileIndex];
                            } else {
                                if (lowBitsUnk == 1) {
                                    if (INT_00ed314c >= 511) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    byteValueUnk = DAT_MapRenderDefinedData.marshFrameOffsetsB[INT_00ed314c];
                                } else {
                                    if ((lowBitsUnk != 4) && (lowBitsUnk != 5)) {
                                        if (INT_00ed314c >= 127) {
                                            DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                            INT_00ed314c = 0;
                                        }
                                        DAT_GmImageAddressToBeRendered
                                            = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsC[INT_00ed314c]
                                            + (uint)DAT_TileMapState.GfxLayer[layerTileIndex];
                                        goto readBuildingLayer;
                                    }
                                    if (INT_00ed314c >= 255) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    byteValueUnk = DAT_MapRenderDefinedData.marshFrameOffsetsC[INT_00ed314c];
                                }
                                DAT_GmImageAddressToBeRendered
                                    = (int)(char)byteValueUnk + (uint)DAT_TileMapState.GfxLayer[layerTileIndex];
                            }
                        } else {
                            idUnk = (uint)DAT_TileMapState.HeightLayer[layerTileIndex];
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0
                                && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES)
                                    != 0) {
                                idUnk -= 8;
                            }
                            DAT_RenderMap_YOffset = DAT_TileMapState.heightBasedScreenYOffset[idUnk];
                            if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                    & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                    == 0
                                || DAT_TileMapState.disableElevationRendering != 0) {
                                INT_00ed3154 = 0;
                            } else {
                                INT_00ed3154 = 90;
                            }
                            DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                        }
                    } else {
                        idUnk = (uint)DAT_TileMapState.HeightLayer[layerTileIndex];
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0
                            && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES)
                                != 0) {
                            idUnk -= 8;
                        }
                        DAT_RenderMap_YOffset = DAT_TileMapState.heightBasedScreenYOffset[idUnk];
                        if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                == 0
                            || DAT_TileMapState.disableElevationRendering != 0) {
                            INT_00ed3154 = 0;
                        } else {
                            INT_00ed3154 = 90;
                        }
                        DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                    }
                // the hidden-tile path skips to the building read, as in the original
                readBuildingLayer:
                    tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                    if (_flatView) {
                        DAT_RenderMap_YOffset = 8;
                        if (this->DAT_MapEditorDisplayLayer != 0) {
                            DAT_RenderMap_RowsLeft = 0;
                            INT_00ed3154 = 0;
                        } else {
                            idUnk = (uint)(short)DAT_TileMapState.RandomLayer[layerTileIndex];
                            INT_00ed314c = idUnk & 0xf;
                            DAT_RenderMap_RowsLeft = 0;
                            INT_00ed3154 = 0;
                            if (tileBuildingID == 0 || (DAT_00ed3148 & Map::LogicHelpers::L_MOAT) != 0) {
                                if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                                    if ((DAT_00ed3148 & Map::LogicHelpers::L_STAIRS) != 0) {
                                        DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                        if ((DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 134U)
                                            || (DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 136U)) {
                                            DAT_GmImageAddressToBeRendered = _yOffset_01 + 42;
                                        } else {
                                            DAT_GmImageAddressToBeRendered = _yOffset_01 + 40;
                                        }
                                    } else {
                                        if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0) {
                                            DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                            if (DAT_TileMapState.DamageLayer[layerTileIndex] != 0) {
                                                DAT_GmImageAddressToBeRendered = (idUnk & 1) + 44 + _yOffset_01;
                                            } else {
                                                DAT_GmImageAddressToBeRendered = (idUnk & 3) + 36 + _yOffset_01;
                                            }
                                        } else {
                                            if (DAT_TileMapState.DamageLayer[layerTileIndex] != 0) {
                                                DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                                DAT_GmImageAddressToBeRendered = (idUnk & 1) + 44 + _yOffset_01;
                                            }
                                        }
                                    }
                                } else {
                                    if ((DAT_00ed3148 & Map::LogicHelpers::L_ROCKY) != 0) {
                                        _yOffset_01 = *organism;
                                        if (_yOffset_01 >= 2000) {
                                            _yOffset_01 -= 2000;
                                            if (DAT_LandscapeState.rocks[_yOffset_01].size > 1) {
                                                scratchUnk
                                                    = DAT_LandscapeState.getRandomRockImageOffset((idUnk & 3) + 1);
                                                DAT_GmImageAddressToBeRendered = scratchUnk - 1
                                                    + GMFirstPictureIndex[DAT_LandscapeState.rocks[_yOffset_01]
                                                            .rockGmID];
                                            }
                                        } else {
                                            _yOffset_01 = DAT_LandscapeState.getRandomRockImageOffset((idUnk & 3) + 1);
                                            DAT_GmImageAddressToBeRendered = _yOffset_01 - 1 + GMFirstPictureIndex[56];
                                        }
                                    }
                                }
                            } else {
                                currentBuildingType = DAT_BuildingsState.buildings[tileBuildingID].buildingType;
                                scratchUnk
                                    = DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray[(short)currentBuildingType];
                                if (scratchUnk == 3) {
                                    idUnk = 0;
                                    if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                            & Map::LogicHelpers::MD_BUILDING_MAIN_TILE)
                                        != 0) {
                                        idUnk = 1;
                                    }
                                    if (currentBuildingType == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                        DAT_GmImageAddressToBeRendered = _yOffset_01 + 24 + idUnk;
                                    } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                        DAT_GmImageAddressToBeRendered = _yOffset_01 + 26 + idUnk;
                                    } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                        DAT_GmImageAddressToBeRendered = _yOffset_01 + 28 + idUnk;
                                    } else {
                                        DAT_GmImageAddressToBeRendered = _yOffset_01 + 30 + idUnk;
                                    }
                                } else if (scratchUnk >= 0) {
                                    DAT_GmImageAddressToBeRendered
                                        = (idUnk & 3) + _yOffset_01 + ((tileBuildingID & 1) + scratchUnk * 2) * 4;
                                }
                            }
                        }
                    }
                    DAT_RenderMap_ImageID = (uint)DAT_TileMapState.ConstructionGFXLayer[layerTileIndex];
                    terrainDrawnUnk = FALSE;
                    wallDrawnUnk = FALSE;
                    if (DAT_RenderMap_ImageID != 0) {
                        if (DAT_TileMapState.buildingPlacementFail == FALSE
                            || (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                   & Map::LogicHelpers::MD_PREVIEW_IGNORES_PLACEMENT_FAIL)
                                != 0) {
                            DAT_GmImageAddressToBeRendered = DAT_RenderMap_ImageID;
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0 && !_flatView) {
                                DAT_RenderMap_YOffset = DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState
                                        .DefaultHeightLayer[layerTileIndex]];
                            }
                        } else {
                            terrainDrawnUnk = TRUE;
                            wallDrawnUnk = TRUE;
                        }
                    } else {
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                            && DAT_TileMapState.showMoatOverlay != 0
                            && (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                                || (_yOffset_01 = DAT_TileMapState.returnOwnedMoatAtTile(layerTileIndex),
                                    DAT_GameState.mapAndTime.playerTeams[DAT_TileMapState.moats[_yOffset_01].owner]
                                        == DAT_GameState.mapAndTime
                                            .playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]))) {
                            DAT_RenderMap_ImageID = 57;
                            terrainDrawnUnk = TRUE;
                            wallDrawnUnk = TRUE;
                        }
                    }
                    unitID = (int)(short)DAT_TileMapState.UnitLayer[layerTileIndex];
                    if (unitID != 0 && unitID == DAT_UnitsState.lastSelectedUnitID
                        && DAT_MenuModalComposition1.activeModalDialogID
                            == OpenSHC::UI::Enums::MMT_DEBUG_DATA_UNIT_DATA) {
                        DAT_GmImageAddressToBeRendered
                            = ((byte)DAT_UnitsState.units[unitID].moveDelay & 0x3f) + GMFirstPictureIndex[38];
                    }
                    if ((DAT_00ed3148 & Map::LogicHelpers::L_PLAIN2_AND_PITCH) != 0
                        && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_RUBBLE_EDGE) == 0
                        && !_flatView) {
                        DAT_RenderMap_YOffset
                            = DAT_TileMapState
                                  .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex] + 4];
                    }
                    if (tileBuildingID != 0) {
                        pixelColour = *this->viewportState.ptrColor;
                        *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                    }
                    if (DAT_RenderMap_RowsLeft != 255 && innerColumn
                        && (OpenSHC::Rendering::RenderTerrainTilesCenterPiece(), terrainDrawnUnk)) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_FLOATS,
                            DAT_RenderMap_ImageID, DAT_RenderMap_DrawSomeX,
                            (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY, 24);
                    }
                    if (DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0 && tileBuildingID == 0
                        && innerColumn && !terrainDrawnUnk) {
                        _yOffset_01 = (int)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset;
                        /*
                          renders preview of selected object
                         */

                        DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                            (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].horizontalOffsetImage
                                + DAT_RenderMap_DrawSomeX,
                            (int)(((INT_00ed3154 - DAT_RenderMap_YOffset) - _yOffset_01) + DAT_RenderMap_DrawSomeY),
                            (int)((char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].buildingWidth),
                            _yOffset_01 + 7,
                            (ushort*)((int)(

                                (DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered] + 512
                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                    }
                    if (waveFrameUnk != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_WHITECAPS, waveFrameUnk,
                            (DAT_RenderMap_DrawSomeX
                                - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[173].originX)
                                + 15,
                            (DAT_RenderMap_DrawSomeY
                                - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[173].originY)
                                + 7);
                    }
                    if (tileBuildingID != 0) {
                        if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                            this->viewportState.mouseRayUnitID = 0;
                            this->viewportState.mouseRayBuildingID = tileBuildingID;
                        } else {
                            *this->viewportState.ptrColor = pixelColour;
                        }
                    }
                    if ((DAT_00ed3148 & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_CRENEL)) == 0
                        && tileBuildingID == 0) {
                        miscDisplay = DAT_TileMapState.MiscDisplayLayer[layerTileIndex];
                        if ((miscDisplay & Map::LogicHelpers::MD_SEA_EDGES) != 0
                            && (DAT_RenderMap_ImageID == 0
                                || (((DAT_00ed3148 & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                                    && (DAT_TileMapState.showMoatOverlay != 0))))
                            && (DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0
                            && !_flatView) {
                            idUnk = (uint)DAT_TileMapState.WallGFXLayer[layerTileIndex];
                            DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.AlphaGFXLayer[layerTileIndex];
                            scratchUnk = idUnk - DAT_TileMapState.heightBasedScreenYOffset[idUnk];
                            _yOffset_01 = DAT_RenderMap_DrawSomeX;
                            if ((miscDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                scratchUnk = (scratchUnk - idUnk) + INT_00ed3154 + 7;
                            } else {
                                if ((miscDisplay & Map::LogicHelpers::MD_SEA_UNNAMED_0x80) != 0) {
                                    int const cliffImage = GMFirstPictureIndex[54] + DAT_GmImageAddressToBeRendered - 1;
                                    _yOffset_01 = (int)DAT_GMImageHeaders.imh[cliffImage].height;
                                    /*
                                      renders wall connections
                                     */

                                    DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                                        DAT_RenderMap_DrawSomeX,
                                        (int)(((scratchUnk - idUnk) - _yOffset_01) + INT_00ed3154 + 98
                                            + DAT_RenderMap_DrawSomeY),
                                        DAT_GMImageHeaders.imh[cliffImage].width, _yOffset_01 - scratchUnk,
                                        (ushort*)((int)(

                                            (DAT_GMImageOffsets[cliffImage]
                                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                    goto readFloatingLayer;
                                }
                                if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                    scratchUnk = (scratchUnk - idUnk) + INT_00ed3154;
                                    _yOffset_01 = DAT_RenderMap_DrawSomeX + 16;
                                } else {
                                    if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) == 0)
                                        goto readFloatingLayer;
                                    scratchUnk = (scratchUnk - idUnk) + INT_00ed3154 - 1;
                                }
                            }
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_GmImageAddressToBeRendered, _yOffset_01,
                                (int)(scratchUnk + DAT_RenderMap_DrawSomeY));
                        }
                    }
                // two paths share the floating-layer read, as in the original
                readFloatingLayer:
                    _yOffset_01 = DAT_RenderMap_YOffset;
                    idUnk = (uint)DAT_TileMapState.FloatingLayer[layerTileIndex];
                    if (idUnk != 0) {
                        if ((DAT_TileMapState.isViewFullyRaised != 0) && (!_flatView)) {
                            if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                scratchUnk = DAT_BuildingsState.getBuildingHeightForBuildingID(tileBuildingID);
                                _yOffset_01 += scratchUnk;
                            } else {
                                if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                    if (tileBuildingID != 0) {
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                            _yOffset_01 = DAT_RenderMap_YOffset + 6;
                                        } else {
                                            _yOffset_01 = DAT_RenderMap_YOffset + 20;
                                        }
                                    } else {
                                        _yOffset_01 = DAT_RenderMap_YOffset + 4;
                                    }
                                }
                            }
                        }
                        do {
                            indexUnk = this->floatersArray[idUnk].variation;
                            if ((indexUnk & 2) != 0) {
                                if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                        & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                    != 0) {
                                    this->scheduleUnitForBatchedRendering(0,
                                        this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                        (this->floatersArray[idUnk].originY - _yOffset_01) + DAT_RenderMap_DrawSomeY,
                                        (undefined4)(this->floatersArray[idUnk].imageID), (undefined4)((int)(indexUnk)),
                                        (undefined4)((int)(this->floatersArray[idUnk].gmID)), 0);
                                } else {
                                    if ((indexUnk & 4) != 0) {
                                        DAT_RenderedUnitOwner
                                            = (indexUnk & 0x10) != 0 ? 0 : DAT_GameSynchronyState.currentPlayerSlotID;
                                        DAT_CurrentlyRenderedSpriteID = this->floatersArray[idUnk].gmID;
                                        indexUnk = this->floatersArray[idUnk].variation;
                                    }
                                    if ((indexUnk & 0x20) != 0) {
                                        scratchUnk = this->floatersArray[idUnk].imageID;
                                        floaterGmID = (GmID)this->floatersArray[idUnk].gmID;
                                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask((GmID)floaterGmID, scratchUnk,
                                            this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                            (int)((this->floatersArray[idUnk].originY - _yOffset_01)
                                                + DAT_RenderMap_DrawSomeY),
                                            floaterGmID, ((int)indexUnk >> 0x10) + scratchUnk, 0);
                                    } else {
                                        if ((indexUnk & 0xffff0000) != 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                (GmID)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                                (int)((this->floatersArray[idUnk].originY - _yOffset_01)
                                                    + DAT_RenderMap_DrawSomeY),
                                                (int)indexUnk >> 0x10);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGM((eGM)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                                (int)((this->floatersArray[idUnk].originY - _yOffset_01)
                                                    + DAT_RenderMap_DrawSomeY));
                                        }
                                    }
                                }
                            }
                            idUnk = this->floatersArray[idUnk].nextFloaterID;
                        } while (idUnk != 0);
                    }
                    _yOffset_01 = 0;
                    if (entityID != 0) {
                        while ((scratchUnk = DAT_RenderMap_YOffset, _yOffset_01 = _yOffset_01 + 1,
                            _yOffset_01 < 10 && (DAT_EntityState.entityArray[entityID].logicalState != 0))) {
                            if (DAT_EntityState.entityArray[entityID].graphicType2 != 0
                                && ((currentEntityType = DAT_EntityState.entityArray[entityID].entityType,
                                        currentEntityType == OpenSHC::Map::Entities::ET_CROW
                                            || (currentEntityType == OpenSHC::Map::Entities::ET_SEAGULL))
                                    || (currentEntityType == OpenSHC::Map::Entities::ET_COW_FLYING))
                                && DAT_EntityState.entityArray[entityID].imageID != 0) {
                                DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                                DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_EntityState.entityArray[entityID].gmID;
                                if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                    != 0) {
                                    tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                    imageIndexUnk = DAT_BuildingsState.getBuildingHeightForBuildingID(tileBuildingID);
                                    scratchUnk += imageIndexUnk;
                                } else {
                                    if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                            & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                        != 0) {
                                        tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                        if (tileBuildingID != 0) {
                                            scratchUnk = DAT_RenderMap_YOffset + 20;
                                        } else {
                                            scratchUnk = DAT_RenderMap_YOffset + 4;
                                        }
                                    }
                                }
                                this->scheduleUnitForBatchedRendering(4294967295,
                                    (DAT_EntityState.entityArray[entityID].x1
                                        - DAT_EntityState.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX,
                                    ((DAT_EntityState.entityArray[entityID].y1
                                         - DAT_EntityState.entityArray[entityID].originY)
                                        - scratchUnk)
                                        + DAT_RenderMap_DrawSomeY,
                                    (undefined4)(DAT_EntityState.entityArray[entityID].imageID), 20, 0, 0);
                            }
                            scratchUnk = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                            if (entityID == scratchUnk || DAT_GameSynchronyState.syncStatus != 0
                                || (entityID = scratchUnk, scratchUnk == 0))
                                break;
                        }
                    }
                    entityID = (uint)DAT_TileMapState.EntityLayer[layerTileIndex];
                    if (tileBuildingID != 0
                        && DAT_BuildingsState.buildings[tileBuildingID].buildingType
                            == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                        && !_flatView && DAT_TileMapState.isViewFullyRaised != 0
                        && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_BUILDING_TILES)
                            == Map::LogicHelpers::MD_BUILDING_MAIN_TILE) {
                        this->renderBuildingStatusIconsAndCracks(tileBuildingID, DAT_RenderMap_DrawSomeX,
                            INT_00ed3154 + DAT_RenderMap_DrawSomeY, layerTileIndex);
                    }
                    /*
                      ------ BEGIN RENDER UNITS ------
                     */

                    if ((unitID != 0)
                        && (DAT_UnitsState.triggerDesyncIfTileUnitLinkageInvalid(layerTileIndex), 0 < unitID)) {
                        while (_yOffset_01 = DAT_RenderMap_DrawSomeX,
                            DAT_UnitsState.units[unitID].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE) {
                            DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_UnitsState.units[unitID].spriteID;
                            waveFrameUnk = 0;
                            if ((DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                && (DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]
                                    != DAT_GameState.mapAndTime
                                        .playerTeams[DAT_GameSynchronyState.currentPlayerSlotID])) {
                                assassinDistance = DAT_UnitsState.units[unitID].assassinNearestEnemyMicroDistance;
                                if (assassinDistance <= 160
                                    || (currentUnitState = DAT_UnitsState.units[unitID].state.generic,
                                        currentUnitState == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                                            || (currentUnitState
                                                == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL))) {
                                    if (120 < assassinDistance
                                        && (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                                            || (DAT_UnitsState.units[unitID].idleCounterUnk <= 2400))) {
                                        waveFrameUnk = 16;
                                    }
                                    goto checkUnitOwnerColour;
                                }
                                if ((DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY)
                                    && (2400 < DAT_UnitsState.units[unitID].idleCounterUnk))
                                    goto checkUnitOwnerColour;
                            } else {
                            // two unit checks jump into this else branch, as in the original
                            checkUnitOwnerColour:
                                if (DAT_UnitsState.units[unitID].field_0x5a != 0) {
                                    DAT_RenderedUnitOwner = 9;
                                } else {
                                    DAT_RenderedUnitOwner = DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex;
                                }
                                imageIndexUnk = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                frameUnk = DAT_UnitsState.units[unitID].gfxNumber;
                                imageIndex = frameUnk - 1 + imageIndexUnk;
                                yOffsetUnk = DAT_RenderMap_YOffset;
                                if (DAT_TileMapState.isViewFullyRaised != 0) {
                                    if (_flatView) {
                                        yOffsetUnk = ((int)(char)DAT_UnitsState.units[unitID].negativeHeight
                                                         - DAT_UnitsState.units[unitID].buildingHeight)
                                            + DAT_RenderMap_YOffset;
                                    } else {
                                        yOffsetUnk = (uint)(byte)DAT_UnitsState.units[unitID].loweredViewHeightOffset
                                            + DAT_UnitsState.units[unitID].terrainOrClimbHeight;
                                    }
                                }
                                unitDrawX = DAT_UnitsState.units[unitID].orientationRelatedPositionX;
                                shortValueUnk = DAT_UnitsState.units[unitID].orientationRelatedPositionY;
                                DAT_UnitsState.units[unitID].ropeDrawX = unitDrawX - 6 + DAT_RenderMap_DrawSomeX;
                                unitDrawX = ((short)DAT_UnitsState.units[unitID].climbDrawXOffset
                                                - DAT_UnitsState.units[unitID].spriteOriginX)
                                    + (short)_yOffset_01 + unitDrawX;
                                byteValueUnk = DAT_UnitsState.units[unitID].negativeHeight;
                                DAT_UnitsState.units[unitID].ropeDrawY
                                    = (shortValueUnk - yOffsetUnk) - 12 + DAT_RenderMap_DrawSomeY;
                                heightUnk = (short)DAT_UnitsState.units[unitID].spriteOriginY;
                                drawWidthUnk = DAT_UnitsState.units[unitID].offsetGraphicsHeight;
                                unitBuildingHeight = DAT_UnitsState.units[unitID].buildingHeight;
                                DAT_UnitsState.units[unitID].drawX = unitDrawX;
                                shortValueUnk = (((drawWidthUnk - unitBuildingHeight) - (short)yOffsetUnk) - heightUnk)
                                    + (short)DAT_RenderMap_DrawSomeY + (short)(char)byteValueUnk + shortValueUnk;
                                drawWidthUnk = DAT_GMImageHeaders.imh[imageIndex].width;
                                DAT_UnitsState.units[unitID].drawY = shortValueUnk;
                                DAT_UnitsState.units[unitID].drawWidth = drawWidthUnk;
                                if (byteValueUnk != 0) {
                                    heightUnk = (heightUnk - (char)byteValueUnk) + 8;
                                } else {
                                    heightUnk = DAT_GMImageHeaders.imh[imageIndex].height;
                                }
                                unitVanish = DAT_UnitsState.units[unitID].vanish;
                                DAT_UnitsState.units[unitID].drawHeight1 = heightUnk;
                                if (unitVanish != 0) {
                                    if (unitVanish != 1) {
                                        if (waveFrameUnk != 0) {
                                            DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(unitDrawX,
                                                shortValueUnk, drawWidthUnk, DAT_UnitsState.units[unitID].drawHeight1,
                                                (byte*)((int)((DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                waveFrameUnk);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderUnitAnimation(unitDrawX, shortValueUnk,
                                                drawWidthUnk, DAT_UnitsState.units[unitID].drawHeight1,
                                                (byte*)((int)((DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                        }
                                        unitVanish = DAT_UnitsState.units[unitID].vanish;
                                        if (1 < unitVanish) {
                                            DAT_UnitsState.units[unitID].vanish = unitVanish - 1;
                                        }
                                    }
                                } else {

                                    unitField64 = DAT_UnitsState.units[unitID].renderBatchMode;
                                    if (unitField64 == 1) {
                                        this->scheduleUnitForBatchedRendering(unitID, (undefined4)(unitDrawX),
                                            (undefined4)(shortValueUnk), (undefined4)(drawWidthUnk),
                                            (undefined4)(DAT_UnitsState.units[unitID].drawHeight1),
                                            (undefined4)((int)(DAT_GMImageOffsets[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData)),
                                            1);
                                    } else if (unitField64 == 2) {
                                        this->scheduleUnitForBatchedRendering(unitID, (undefined4)(unitDrawX),
                                            (undefined4)(shortValueUnk), (undefined4)(drawWidthUnk),
                                            (undefined4)(DAT_UnitsState.units[unitID].drawHeight1),
                                            (undefined4)((int)(DAT_GMImageOffsets[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData)),
                                            0);
                                    } else if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                            != 0
                                        && DAT_UnitsState.units[unitID].renderBatchMode != -1) {
                                        this->scheduleUnitForBatchedRendering(unitID, (undefined4)(unitDrawX),
                                            (undefined4)(shortValueUnk), (undefined4)(drawWidthUnk),
                                            (undefined4)(DAT_UnitsState.units[unitID].drawHeight1),
                                            (undefined4)((int)(DAT_GMImageOffsets[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData)),
                                            0);
                                    } else if ((DAT_00ed3148 & Map::LogicHelpers::L_BUILDING) != 0) {
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                                != OpenSHC::Map::Buildings::BT_TOWER2
                                            || (heightUnk
                                                = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected,
                                                heightUnk != 2 && (heightUnk != 6))) {
                                            this->scheduleUnitForBatchedRendering(unitID, (undefined4)(unitDrawX),
                                                (undefined4)(shortValueUnk), (undefined4)(drawWidthUnk),
                                                (undefined4)(DAT_UnitsState.units[unitID].drawHeight1),
                                                (undefined4)((int)(DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData)),
                                                1);
                                        } else {
                                            if ((DAT_UnitsState.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                                && (imageA = DAT_UnitsState.units[unitID].imageID2, imageA != 0)) {
                                                imageA = imageA - 1 + imageIndexUnk;
                                                if (DAT_UnitsState.units[unitID].gfxYOffset < 0) {
                                                    savedHeightUnk = 0;
                                                } else {
                                                    savedHeightUnk = DAT_UnitsState.units[unitID].gfxYOffset;
                                                }
                                                frameUnk = (32 - waveFrameUnk) / 3;
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(unitDrawX,
                                                    DAT_UnitsState.units[unitID].gfxYOffset + shortValueUnk,
                                                    drawWidthUnk,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - savedHeightUnk,
                                                    (byte*)((int)((DAT_GMImageOffsets[imageA]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                    (16 - frameUnk) * 2);
                                                drawYOffsetA
                                                    = DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID;
                                                if (drawYOffsetA != 0) {
                                                    int const trailImage
                                                        = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID] - 1
                                                        + drawYOffsetA;
                                                    if (DAT_UnitsState.units[unitID].gfxYOffset < 0) {
                                                        offA = 0;
                                                    } else {
                                                        offA = DAT_UnitsState.units[unitID].gfxYOffset;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        DAT_UnitsState.units[unitID].gfxYOffset
                                                            + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offA,
                                                        (byte*)((int)((DAT_GMImageOffsets[trailImage]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                        32 - frameUnk);
                                                }
                                            }
                                            pixelColour = *this->viewportState.ptrColor;
                                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                                            field86A = DAT_UnitsState.units[unitID].gfxYOffset;
                                            if (waveFrameUnk != 0) {
                                                if (field86A < 0) {
                                                    offB = 0;
                                                } else {
                                                    offB = field86A;
                                                }
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    field86A + DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - offB,
                                                    (byte*)((int)((DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                    waveFrameUnk);
                                            } else {
                                                if (field86A < 0) {
                                                    offC = 0;
                                                } else {
                                                    offC = field86A;
                                                }
                                                DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    field86A + DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - offC,
                                                    (byte*)((int)((DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                            }
                                            graphicSizeA = DAT_UnitsState.units[unitID].graphicSize;
                                            if (graphicSizeA != 4 && graphicSizeA >= 2) {
                                                DAT_CurrentlyRenderedSpriteID
                                                    = (GmIDInt)DAT_UnitsState.units[unitID].overlaySpriteID;
                                                DAT_RenderedUnitOwner
                                                    = (uint)DAT_UnitsState.units[unitID].displayColorPlayerID;
                                                imageB = DAT_UnitsState.units[unitID].overlayImageID;
                                                if (0 < imageB) {
                                                    field88A = DAT_UnitsState.units[unitID].overlayImageYOffset;
                                                    if (field88A < 0) {
                                                        offF = 0;
                                                    } else {
                                                        offF = field88A;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        field88A + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offF,
                                                        (byte*)((int)((
                                                            DAT_GMImageOffsets
                                                                [GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID]
                                                                    + imageB - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                                }
                                            }
                                            if (DAT_UnitsState.units[unitID].graphicSize >= 3) {
                                                imageC = DAT_UnitsState.units[unitID].imageID2;
                                                if (0 < imageC) {
                                                    drawYOffsetB
                                                        = DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID;
                                                    if (drawYOffsetB < 0) {
                                                        offG = 0;
                                                    } else {
                                                        offG = drawYOffsetB;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        drawYOffsetB + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offG,
                                                        (byte*)((int)((
                                                            DAT_GMImageOffsets
                                                                [GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID]
                                                                    + imageC - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                                }
                                                if (DAT_GameSynchronyState.currentGameMode
                                                    != OpenSHC::Game::GM_SOLITARY) {
                                                    currentUnitType = DAT_UnitsState.units[unitID].unitType;
                                                    if ((currentUnitType == OpenSHC::Map::Units::UT_S_TOWER)
                                                        && (DAT_UnitsState.units[unitID].dying == 0)) {
                                                        flagX = DAT_UnitsState.units[unitID].drawX;
                                                        flagY = DAT_UnitsState.units[unitID].drawY;
                                                        switch (DAT_UnitsState.units[unitID]
                                                                .facingDirectionMapOrientationCorrected) {
                                                        case 0:
                                                            flagX += 34;
                                                            break;
                                                        case 1:
                                                            flagX += 47;
                                                            flagY -= 12;
                                                            break;
                                                        case 2:
                                                            flagX += 75;
                                                            flagY -= 19;
                                                            break;
                                                        case 3:
                                                            flagX += 101;
                                                            flagY -= 10;
                                                            break;
                                                        case 4:
                                                            flagX += 112;
                                                            flagY += 2;
                                                            break;
                                                        case 5:
                                                            flagX += 100;
                                                            flagY += 20;
                                                            break;
                                                        case 6:
                                                            flagX += 70;
                                                            flagY += 19;
                                                            break;
                                                        case 7:
                                                            flagX += 44;
                                                            flagY += 23;
                                                        }
                                                    } else {
                                                        if ((currentUnitType != OpenSHC::Map::Units::UT_S_BATTERINGRAM)
                                                            || (DAT_UnitsState.units[unitID].dying != 0))
                                                            goto checkMagentaKey;
                                                        flagX = DAT_UnitsState.units[unitID].drawX;
                                                        flagY = DAT_UnitsState.units[unitID].drawY;
                                                        switch (DAT_UnitsState.units[unitID]
                                                                .facingDirectionMapOrientationCorrected) {
                                                        case 0:
                                                        case 1:
                                                            flagX += 44;
                                                            flagY -= 20;
                                                            break;
                                                        case 2:
                                                            flagX += 49;
                                                            flagY -= 17;
                                                            break;
                                                        case 3:
                                                            flagX += 41;
                                                            flagY -= 15;
                                                            break;
                                                        case 4:
                                                            flagX += 34;
                                                            flagY -= 17;
                                                            break;
                                                        case 5:
                                                        case 6:
                                                            flagX += 32;
                                                            flagY -= 20;
                                                            break;
                                                        case 7:
                                                            flagX += 40;
                                                            flagY -= 23;
                                                        }
                                                    }
                                                    DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[unitID].owner;
                                                    DAT_CurrentlyRenderedSpriteID
                                                        = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                                                    int const animationTick
                                                        = (DAT_UnitsState.units[unitID].fixedRng
                                                              + DAT_GameState.mapAndTime.totalGameTicks)
                                                        % 64;
                                                    DAT_TextureRenderCoreObject.renderGM(
                                                        OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, animationTick / 2 + 1,
                                                        flagX, flagY);
                                                }
                                            }
                                        // the sprite path above joins the colour-key test, as in the original
                                        checkMagentaKey:
                                            if (*this->viewportState.ptrColor == (ushort)COL_MAGENTA.shortValue) {
                                                *this->viewportState.ptrColor = pixelColour;
                                            } else {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            }
                                        }
                                    } else {
                                        if ((DAT_UnitsState.units[unitID].unitType
                                                == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                            && (imageD = DAT_UnitsState.units[unitID].imageID2, imageD != 0)) {
                                            imageD = imageD - 1 + imageIndexUnk;
                                            if (DAT_UnitsState.units[unitID].gfxYOffset < 0) {
                                                alphaUnk = 0;
                                            } else {
                                                alphaUnk = (uint)DAT_UnitsState.units[unitID].gfxYOffset;
                                            }
                                            frameUnk = (32 - waveFrameUnk) / 3;
                                            DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(unitDrawX,
                                                DAT_UnitsState.units[unitID].gfxYOffset + shortValueUnk, drawWidthUnk,
                                                (int)(DAT_UnitsState.units[unitID].drawHeight1 - alphaUnk),
                                                (byte*)((int)((DAT_GMImageOffsets[imageD]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                (16 - frameUnk) * 2);
                                            drawYOffsetC = DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID;
                                            if (drawYOffsetC != 0) {
                                                int const trailImage
                                                    = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID] - 1
                                                    + drawYOffsetC;
                                                if (DAT_UnitsState.units[unitID].gfxYOffset < 0) {
                                                    offD = 0;
                                                } else {
                                                    offD = DAT_UnitsState.units[unitID].gfxYOffset;
                                                }
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].gfxYOffset
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - offD,
                                                    (byte*)((int)((DAT_GMImageOffsets[trailImage]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                    32 - frameUnk);
                                            }
                                        }
                                        pixelColour = *this->viewportState.ptrColor;
                                        *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                                        byteValueUnk = DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown;
                                        if (byteValueUnk != 0) {
                                            DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                (byte*)((int)((DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                                (int)((char)byteValueUnk));
                                            if (*this->viewportState.ptrColor == (ushort)COL_MAGENTA.shortValue) {
                                                *this->viewportState.ptrColor = pixelColour;
                                            } else {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            }
                                        } else {
                                            if (DAT_UnitsState.units[unitID].graphicSize == 4) {
                                                this->renderAssassinClimbingOverlay(unitID);
                                            }
                                            field86B = DAT_UnitsState.units[unitID].gfxYOffset;
                                            if (field86B < 0) {
                                                offE = 0;
                                            } else {
                                                offE = field86B;
                                            }
                                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                DAT_UnitsState.units[unitID].drawX,
                                                field86B + DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1 - offE,
                                                (byte*)((int)((DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                            graphicSizeB = DAT_UnitsState.units[unitID].graphicSize;
                                            if (graphicSizeB != 4 && graphicSizeB >= 2) {
                                                DAT_CurrentlyRenderedSpriteID
                                                    = (GmIDInt)DAT_UnitsState.units[unitID].overlaySpriteID;
                                                DAT_RenderedUnitOwner
                                                    = (uint)DAT_UnitsState.units[unitID].displayColorPlayerID;
                                                imageE = DAT_UnitsState.units[unitID].overlayImageID;
                                                if (0 < imageE) {
                                                    field88B = DAT_UnitsState.units[unitID].overlayImageYOffset;
                                                    if (field88B < 0) {
                                                        offH = 0;
                                                    } else {
                                                        offH = field88B;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        field88B + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offH,
                                                        (byte*)((int)((
                                                            DAT_GMImageOffsets
                                                                [GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID]
                                                                    + imageE - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                                }
                                            }
                                            if (DAT_UnitsState.units[unitID].graphicSize >= 3) {
                                                imageF = DAT_UnitsState.units[unitID].imageID2;
                                                if (0 < imageF) {
                                                    drawYOffsetD
                                                        = DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID;
                                                    if (drawYOffsetD < 0) {
                                                        offI = 0;
                                                    } else {
                                                        offI = drawYOffsetD;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        drawYOffsetD + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offI,
                                                        (byte*)((int)((
                                                            DAT_GMImageOffsets
                                                                [GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID]
                                                                    + imageF - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                                                }
                                                if (DAT_GameSynchronyState.currentGameMode
                                                    != OpenSHC::Game::GM_SOLITARY) {
                                                    currentUnitType = DAT_UnitsState.units[unitID].unitType;
                                                    if ((currentUnitType == OpenSHC::Map::Units::UT_S_TOWER)
                                                        && (DAT_UnitsState.units[unitID].dying == 0)) {
                                                        flagXB = DAT_UnitsState.units[unitID].drawX;
                                                        flagYB = DAT_UnitsState.units[unitID].drawY;
                                                        switch (DAT_UnitsState.units[unitID]
                                                                .facingDirectionMapOrientationCorrected) {
                                                        case 0:
                                                            flagXB += 34;
                                                            break;
                                                        case 1:
                                                            flagXB += 47;
                                                            flagYB -= 12;
                                                            break;
                                                        case 2:
                                                            flagXB += 75;
                                                            flagYB -= 19;
                                                            break;
                                                        case 3:
                                                            flagXB += 101;
                                                            flagYB -= 10;
                                                            break;
                                                        case 4:
                                                            flagXB += 112;
                                                            flagYB += 2;
                                                            break;
                                                        case 5:
                                                            flagXB += 100;
                                                            flagYB += 20;
                                                            break;
                                                        case 6:
                                                            flagXB += 70;
                                                            flagYB += 19;
                                                            break;
                                                        case 7:
                                                            flagXB += 44;
                                                            flagYB += 23;
                                                        }
                                                    } else {
                                                        if ((currentUnitType != OpenSHC::Map::Units::UT_S_BATTERINGRAM)
                                                            || (DAT_UnitsState.units[unitID].dying != 0))
                                                            goto checkMagentaKeyAgain;
                                                        flagXB = DAT_UnitsState.units[unitID].drawX;
                                                        flagYB = DAT_UnitsState.units[unitID].drawY;
                                                        switch (DAT_UnitsState.units[unitID]
                                                                .facingDirectionMapOrientationCorrected) {
                                                        case 0:
                                                        case 1:
                                                            flagXB += 44;
                                                            flagYB -= 20;
                                                            break;
                                                        case 2:
                                                            flagXB += 49;
                                                            flagYB -= 17;
                                                            break;
                                                        case 3:
                                                            flagXB += 41;
                                                            flagYB -= 15;
                                                            break;
                                                        case 4:
                                                            flagXB += 34;
                                                            flagYB -= 17;
                                                            break;
                                                        case 5:
                                                        case 6:
                                                            flagXB += 32;
                                                            flagYB -= 20;
                                                            break;
                                                        case 7:
                                                            flagXB += 40;
                                                            flagYB -= 23;
                                                        }
                                                    }
                                                    DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[unitID].owner;
                                                    DAT_CurrentlyRenderedSpriteID
                                                        = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                                                    int const animationTick
                                                        = (DAT_UnitsState.units[unitID].fixedRng
                                                              + DAT_GameState.mapAndTime.totalGameTicks)
                                                        % 64;
                                                    DAT_TextureRenderCoreObject.renderGM(
                                                        OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, animationTick / 2 + 1,
                                                        flagXB, flagYB);
                                                }
                                            }
                                        // the second sprite path joins this colour-key test, as in the original
                                        checkMagentaKeyAgain:
                                            if (*this->viewportState.ptrColor == (ushort)COL_MAGENTA.shortValue) {
                                                *this->viewportState.ptrColor = pixelColour;
                                            } else {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            }
                                        }
                                        if (DAT_UnitsState.units[unitID].isSelected != 0
                                            && DAT_UnitsState.units[unitID].usingTeleport == 0
                                            && DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown == 0) {
                                            selectX = (DAT_UnitsState.units[unitID].drawWidth - 22) / 2;
                                            if (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                                                if (DAT_UnitsState.units[unitID].maxHealthRatingLord == 0) {
                                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState.units[unitID].healthbar + 17,
                                                        DAT_UnitsState.units[unitID].drawX + selectX,
                                                        DAT_UnitsState.units[unitID].hitboxYOffset - 6
                                                            + DAT_UnitsState.units[unitID].drawY);
                                                } else {
                                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState.units[unitID].healthbar + 228
                                                            + DAT_UnitsState.units[unitID].maxHealthRatingLord * 11,
                                                        DAT_UnitsState.units[unitID].drawX + selectX,
                                                        DAT_UnitsState.units[unitID].hitboxYOffset - 8
                                                            + DAT_UnitsState.units[unitID].drawY);
                                                }
                                            } else {
                                                int const fear
                                                    = DAT_GameState.playerDataArray[DAT_UnitsState.units[unitID].owner]
                                                          .fearFactorLevel;
                                                if (fear != 0) {
                                                    int fearImage;
                                                    if (fear > 0) {
                                                        fearImage = fear * 11 + 118;
                                                    } else {
                                                        fearImage = 173 - fear * 11;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState.units[unitID].healthbar + fearImage,
                                                        DAT_UnitsState.units[unitID].drawX + selectX,
                                                        DAT_UnitsState.units[unitID].hitboxYOffset - 8
                                                            + DAT_UnitsState.units[unitID].drawY);
                                                } else {
                                                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState.units[unitID].healthbar + 17,
                                                        DAT_UnitsState.units[unitID].drawX + selectX,
                                                        DAT_UnitsState.units[unitID].hitboxYOffset - 6
                                                            + DAT_UnitsState.units[unitID].drawY);
                                                }
                                            }
                                            if (DAT_UnitsState.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_A_ASSASSIN
                                                && DAT_GameState.mapAndTime
                                                        .playerTeams[DAT_UnitsState.units[unitID].owner]
                                                    == DAT_GameState.mapAndTime
                                                        .playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                                                && (DAT_UnitsState.units[unitID].assassinNearestEnemyMicroDistance
                                                        <= 160
                                                    || ((currentUnitState = DAT_UnitsState.units[unitID].state.generic,
                                                        currentUnitState == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                                                            || (currentUnitState
                                                                == OpenSHC::Map::Units::States::
                                                                    US_MELEE_ATTACK_WALL))))) {
                                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 447,
                                                    DAT_UnitsState.units[unitID].drawX + 2 + selectX,
                                                    DAT_UnitsState.units[unitID].hitboxYOffset - 27
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    16);
                                            }
                                        }
                                        if ((unitID != 0)
                                            && (field6e = DAT_UnitsState.units[unitID].cursorDirectionOverlay,
                                                field6e != 0)) {
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, field6e + 212,
                                                DAT_UnitsState.units[unitID].drawX,
                                                DAT_UnitsState.units[unitID].hitboxYOffset - 54
                                                    + DAT_UnitsState.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, field6e + 220, 0);
                                            DAT_UnitsState.units[unitID].cursorDirectionOverlay = 0;
                                        }
                                        switch (DAT_UnitsState.units[unitID].cursorOverlayType) {
                                        case 1:
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                DAT_TileMapState.cursorOverlayAnimationFrame + 32,
                                                DAT_UnitsState.units[unitID].spriteOriginX - 53
                                                    + DAT_UnitsState.units[unitID].drawX,
                                                DAT_UnitsState.units[unitID].hitboxYOffset - 70
                                                    + DAT_UnitsState.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                DAT_TileMapState.cursorOverlayAnimationFrame + 48, 0);
                                            DAT_UnitsState.units[unitID].cursorOverlayType = 0;
                                            break;
                                        case 2: {
                                            int const frame = DAT_TileMapState.cursorOverlayAnimationFrame;
                                            int offsetX = 0;
                                            int offsetY = 0;
                                            switch (DAT_UnitsState.units[unitID].unitType) {
                                            case OpenSHC::Map::Units::UT_S_CATAPULT:
                                                // Match-driven: two tests that fall away (three identical arms); extra
                                                // uses at register colouring
                                                if (layerTileIndex > 12345678) {
                                                    offsetX = 41;
                                                } else if (layerTileIndex > 87654321) {
                                                    offsetX = 41;
                                                } else {
                                                    offsetX = 41;
                                                }
                                                offsetY = 58;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                                            case OpenSHC::Map::Units::UT_S_TOWER:
                                                offsetX = 79;
                                                offsetY = 56;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                                                offsetX = 36;
                                                offsetY = 61;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_SHIELD:
                                                offsetX = -3;
                                                offsetY = 60;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_MANGONEL:
                                                offsetX = 43;
                                                offsetY = 35;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_BALLISTA:
                                            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                                offsetY = 36;
                                                offsetX = 19;
                                                break;
                                            }
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 116,
                                                DAT_UnitsState.units[unitID].drawX + offsetX,
                                                (DAT_UnitsState.units[unitID].hitboxYOffset - offsetY)
                                                    + DAT_UnitsState.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 132, 0);
                                            DAT_UnitsState.units[unitID].cursorOverlayType = 0;
                                            break;
                                        }
                                        case 3: {
                                            int const frame = DAT_TileMapState.cursorOverlayAnimationFrame;
                                            int offsetX = 0;
                                            int offsetY = 0;
                                            switch (DAT_UnitsState.units[unitID].unitType) {
                                            case OpenSHC::Map::Units::UT_S_CATAPULT:
                                                offsetX = 41;
                                                offsetY = 58;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                                            case OpenSHC::Map::Units::UT_S_TOWER:
                                                offsetX = 79;
                                                offsetY = 56;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                                                offsetX = 36;
                                                offsetY = 61;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_SHIELD:
                                                offsetX = -3;
                                                offsetY = 60;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_MANGONEL:
                                                offsetX = 43;
                                                offsetY = 35;
                                                break;
                                            case OpenSHC::Map::Units::UT_S_BALLISTA:
                                            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                                offsetY = 36;
                                                offsetX = 19;
                                                break;
                                            }
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 148,
                                                DAT_UnitsState.units[unitID].drawX + offsetX,
                                                (DAT_UnitsState.units[unitID].hitboxYOffset - offsetY)
                                                    + DAT_UnitsState.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 164, 0);
                                            DAT_UnitsState.units[unitID].cursorOverlayType = 0;
                                            break;
                                        }
                                        }
                                    }
                                }
                            }
                            unitID = (int)(short)DAT_UnitsState.units[unitID].nextUnitOnTheSameTile;
                            if ((DAT_GameSynchronyState.syncStatus != 0) || (unitID <= 0))
                                break;
                        }
                    }
                    /*
                      ------ END RENDER UNITS ------
                     */

                    entityStep = 0;
                    _yOffset_01 = DAT_RenderMap_YOffset;
                    if (entityID != 0) {
                        do {
                            entityStep++;
                            if ((entityStep >= 10) || (DAT_EntityState.entityArray[entityID].logicalState == 0))
                                break;
                            if (DAT_EntityState.entityArray[entityID].graphicType2 != 0) {
                                DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_EntityState.entityArray[entityID].gmID;
                                if ((DAT_CurrentlyRenderedSpriteID == OpenSHC::IO::Graphics::GID_BODY_FIRE)
                                    || (DAT_CurrentlyRenderedSpriteID == OpenSHC::IO::Graphics::GID_BODY_FIRE_2)) {
                                    entitiesDrawn++;
                                    if ((DAT_EntityState.entityArray[entityID].fireIntensity == 0)
                                        && (entitiesDrawn >= 80)) {
                                        if (entitiesDrawn < 200) {
                                            if ((char)((byte)DAT_EntityState.entityArray[entityID].rng_1 & 1) > 0)
                                                break;
                                        } else {
                                            if ((char)((byte)DAT_EntityState.entityArray[entityID].rng_1 & 3) > 0)
                                                break;
                                        }
                                    }
                                    DAT_SFXState.notifyAmbientSoundEvent(5);
                                    _yOffset_01 = DAT_RenderMap_YOffset;
                                }
                                DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                                terrainDrawnUnk = FALSE;
                                scratchUnk = DAT_EntityState.entityArray[entityID].height;

                                BOOLEnum skipEntity = FALSE;
                                switch (DAT_CurrentlyRenderedSpriteID) {
                                case OpenSHC::IO::Graphics::GID_ANIM_FLAGS:
                                case OpenSHC::IO::Graphics::GID_ANIM_CRUSADER_FLAG:
                                    if (_flatView) {
                                        skipEntity = TRUE;
                                        break;
                                    }
                                case OpenSHC::IO::Graphics::GID_BODY_INFO:
                                    terrainDrawnUnk = TRUE;
                                case OpenSHC::IO::Graphics::GID_BODY_FIRE:
                                case OpenSHC::IO::Graphics::GID_BODY_DISEASE:
                                case OpenSHC::IO::Graphics::GID_BLAST_3:
                                case OpenSHC::IO::Graphics::GID_BODY_FIRE_2:
                                    if (DAT_TileMapState.isViewFullyRaised == 0 || _flatView) {
                                        scratchUnk = _yOffset_01;
                                    }
                                    break;
                                case OpenSHC::IO::Graphics::GID_BODY_BRAZIER:
                                    imageIndexUnk = scratchUnk + 4
                                        + (_yOffset_01 - (uint)DAT_TileMapState.HeightLayer[layerTileIndex]);
                                    if (DAT_TileMapState.isViewFullyRaised != 0) {
                                        scratchUnk = _yOffset_01;
                                        if ((!_flatView)
                                            && (scratchUnk = imageIndexUnk,
                                                DAT_TileMapState.BuildingLayer[layerTileIndex] != 0)) {
                                            scratchUnk = imageIndexUnk - 10;
                                        }
                                    } else {
                                        scratchUnk = _yOffset_01;
                                        if (DAT_TileMapState.BuildingLayer[layerTileIndex] != 0) {
                                            scratchUnk = _yOffset_01 + 20;
                                        }
                                    }
                                    terrainDrawnUnk = TRUE;
                                    break;
                                case OpenSHC::IO::Graphics::GID_ANIM_HEADS:
                                    scratchUnk
                                        += 7 + (_yOffset_01 - (uint)DAT_TileMapState.HeightLayer[layerTileIndex]);
                                    idUnk = DAT_TileMapState.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_CRENEL_MERLON;
                                    if (idUnk != 0) {
                                        scratchUnk += 18;
                                    }
                                    if (DAT_TileMapState.isViewFullyRaised == 0) {
                                        scratchUnk = _yOffset_01 + 20;
                                        if (DAT_TileMapState.BuildingLayer[layerTileIndex] == 0) {
                                            scratchUnk = _yOffset_01;
                                        }
                                        if (idUnk != 0) {
                                            scratchUnk += 18;
                                        }
                                    } else if (_flatView) {
                                        skipEntity = TRUE;
                                    }
                                    terrainDrawnUnk = TRUE;
                                    break;
                                case OpenSHC::IO::Graphics::GID_BODY_MISSILE_COW:
                                    if (DAT_EntityState.entityArray[entityID].impactCountdown_OR_burnCounter != 0
                                        && (DAT_TileMapState.isViewFullyRaised == 0 || (_flatView))) {
                                        scratchUnk = _yOffset_01;
                                    }
                                    break;
                                }
                                if (!skipEntity) {
                                    if (terrainDrawnUnk) {
                                        if ((DAT_EntityState.entityArray[entityID].overlayGmPictureIndex != 0)
                                            && (DAT_TextureRenderCoreObject.isZoom2 != 0)) {
                                            entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                                            continue;
                                        }
                                        blendA = DAT_EntityState.entityArray[entityID].blendStrength;
                                        if (blendA < 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                (GmID)DAT_CurrentlyRenderedSpriteID,
                                                DAT_EntityState.entityArray[entityID].graphicType2,
                                                (DAT_EntityState.entityArray[entityID].x1
                                                    - DAT_EntityState.entityArray[entityID].originX)
                                                    + DAT_RenderMap_DrawSomeX,
                                                (int)(((DAT_EntityState.entityArray[entityID].y1
                                                           - DAT_EntityState.entityArray[entityID].originY)
                                                          - scratchUnk)
                                                    + DAT_RenderMap_DrawSomeY),
                                                (GmID)(DAT_CurrentlyRenderedSpriteID),
                                                DAT_EntityState.entityArray[entityID].imageID, -1 - blendA);
                                            _yOffset_01 = DAT_RenderMap_YOffset;
                                        } else {
                                            _yOffset_01 = DAT_EntityState.entityArray[entityID].originY;
                                            if (blendA != 0) {
                                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                    (GmID)DAT_CurrentlyRenderedSpriteID,
                                                    DAT_EntityState.entityArray[entityID].graphicType2,
                                                    (DAT_EntityState.entityArray[entityID].x1
                                                        - DAT_EntityState.entityArray[entityID].originX)
                                                        + DAT_RenderMap_DrawSomeX,
                                                    (int)((
                                                        int)(((DAT_EntityState.entityArray[entityID].y1 - _yOffset_01)
                                                                 - scratchUnk)
                                                        + DAT_RenderMap_DrawSomeY)),
                                                    blendA);
                                                _yOffset_01 = DAT_RenderMap_YOffset;
                                            } else {
                                                DAT_TextureRenderCoreObject.renderGM((eGM)DAT_CurrentlyRenderedSpriteID,
                                                    DAT_EntityState.entityArray[entityID].graphicType2,
                                                    (DAT_EntityState.entityArray[entityID].x1
                                                        - DAT_EntityState.entityArray[entityID].originX)
                                                        + DAT_RenderMap_DrawSomeX,
                                                    (int)((
                                                        int)(((DAT_EntityState.entityArray[entityID].y1 - _yOffset_01)
                                                                 - scratchUnk)
                                                        + DAT_RenderMap_DrawSomeY)));
                                                _yOffset_01 = DAT_RenderMap_YOffset;
                                            }
                                        }
                                    } else {
                                        this->scheduleUnitForBatchedRendering(4294967295,
                                            (DAT_EntityState.entityArray[entityID].x1
                                                - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX,
                                            ((DAT_EntityState.entityArray[entityID].y1
                                                 - DAT_EntityState.entityArray[entityID].originY)
                                                - scratchUnk)
                                                + DAT_RenderMap_DrawSomeY,
                                            (undefined4)(DAT_EntityState.entityArray[entityID].graphicType2),
                                            (undefined4)(DAT_EntityState.entityArray[entityID].blendStrength),
                                            (undefined4)(DAT_EntityState.entityArray[entityID].imageID), 0);
                                        _yOffset_01 = DAT_RenderMap_YOffset;
                                    }
                                }
                            }
                            scratchUnk = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                            if ((entityID == scratchUnk)
                                || (entityID = scratchUnk, DAT_GameSynchronyState.syncStatus != 0))
                                break;

                        } while (entityID != 0);
                    }
                    entityID = (uint)(byte)DAT_TileMapState.EntityLayerLT25[layerTileIndex];
                    _yOffset_01 = 0;
                    if (entityID != 0) {
                        do {
                            _yOffset_01++;
                            if (_yOffset_01 >= 10)
                                break;
                            if (DAT_EntityState.entityArray[entityID].tile != layerTileIndex) {
                                DAT_TileMapState.EntityLayerLT25[layerTileIndex] = '\0';
                                break;
                            }
                            if (DAT_EntityState.entityArray[entityID].logicalState == 0)
                                break;
                            scratchUnk = DAT_EntityState.entityArray[entityID].graphicType2;
                            if (scratchUnk != 0) {
                                DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_EntityState.entityArray[entityID].gmID;
                                DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                                imageIndexUnk = DAT_EntityState.entityArray[entityID].height;
                                if ((DAT_EntityState.entityArray[entityID].overlayGmPictureIndex != 0)
                                    && (DAT_TextureRenderCoreObject.isZoom2 != 0)) {
                                    entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                                    continue;
                                }
                                blendB = DAT_EntityState.entityArray[entityID].blendStrength;
                                if (blendB < 0) {
                                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                        (GmID)DAT_CurrentlyRenderedSpriteID, scratchUnk,
                                        (DAT_EntityState.entityArray[entityID].x1
                                            - DAT_EntityState.entityArray[entityID].originX)
                                            + DAT_RenderMap_DrawSomeX,
                                        (int)(((DAT_EntityState.entityArray[entityID].y1
                                                   - DAT_EntityState.entityArray[entityID].originY)
                                                  - imageIndexUnk)
                                            + DAT_RenderMap_DrawSomeY),
                                        (GmID)(DAT_CurrentlyRenderedSpriteID),
                                        DAT_EntityState.entityArray[entityID].imageID, -1 - blendB);
                                } else {
                                    frameUnk = DAT_EntityState.entityArray[entityID].originY;
                                    if (blendB != 0) {
                                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                                            (GmID)DAT_CurrentlyRenderedSpriteID, scratchUnk,
                                            (int)((int)((DAT_EntityState.entityArray[entityID].x1
                                                            - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX)),
                                            (int)((int)(((DAT_EntityState.entityArray[entityID].y1 - frameUnk)
                                                            - imageIndexUnk)
                                                + DAT_RenderMap_DrawSomeY)),
                                            blendB);
                                    } else {
                                        DAT_TextureRenderCoreObject.renderGM((eGM)DAT_CurrentlyRenderedSpriteID,
                                            scratchUnk,
                                            (int)((int)((DAT_EntityState.entityArray[entityID].x1
                                                            - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX)),
                                            (int)((int)(((DAT_EntityState.entityArray[entityID].y1 - frameUnk)
                                                            - imageIndexUnk)
                                                + DAT_RenderMap_DrawSomeY)));
                                    }
                                }
                                overlayPicture = DAT_EntityState.entityArray[entityID].overlayGmPictureIndex;
                                if (overlayPicture != 0) {
                                    shortValueUnk = DAT_EntityState.entityArray[entityID].blendStrength;
                                    currentEntityType = DAT_EntityState.entityArray[entityID].entityType;
                                    frameUnk = (DAT_EntityState.entityArray[entityID].x1
                                                   - DAT_EntityState.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX;
                                    imageIndexUnk = ((DAT_EntityState.entityArray[entityID].y1
                                                         - DAT_EntityState.entityArray[entityID].originY)
                                                        - imageIndexUnk)
                                        + DAT_RenderMap_DrawSomeY;
                                    DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                                    scratchUnk = shortValueUnk;
                                    alphaUnk = 0;
                                    if ((currentEntityType == (OpenSHC::Map::Entities::EntityType)42)
                                        || (currentEntityType == (OpenSHC::Map::Entities::EntityType)43)) {
                                        DAT_EntityState.entityArray[entityID].blendStrength = shortValueUnk - 2;
                                        DAT_TextManagerObject.renderPlusSignForNumbers = 1;
                                        if (currentEntityType == (OpenSHC::Map::Entities::EntityType)43) {
                                            alphaUnk = 255;
                                        }
                                    }
                                    if (scratchUnk < 0) {
                                        scratchUnk = 0;
                                    }
                                    DAT_CurrentlyRenderedSpriteID
                                        = (GmIDInt)(short)DAT_EntityState.entityArray[entityID].overlayGmID;
                                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                                        (GmID)DAT_CurrentlyRenderedSpriteID, overlayPicture,
                                        (short)DAT_EntityState.entityArray[entityID].overlayOffsetX + frameUnk,
                                        (short)DAT_EntityState.entityArray[entityID].overlayOffsetY + imageIndexUnk,
                                        scratchUnk);
                                    DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                        DAT_EntityState.entityArray[entityID].displayValue,
                                        (short)DAT_EntityState.entityArray[entityID].displayValueOffsetX + frameUnk,
                                        (short)DAT_EntityState.entityArray[entityID].displayValueOffsetY
                                            + imageIndexUnk,
                                        OpenSHC::Text::TTA_LEFT, alphaUnk, 18, FALSE, scratchUnk);
                                    DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                                    DAT_TextManagerObject.renderPlusSignForNumbers = 0;
                                }
                            }
                            idUnk = (uint)DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                            if ((entityID == idUnk) || (entityID = idUnk, DAT_GameSynchronyState.syncStatus != 0))
                                break;
                        } while (entityID != 0);
                    }
                    if ((valueUnk != 0) && (valueUnk < 2000)) {
                        DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_LandscapeState.trees[valueUnk].treeGmID;
                        scratchUnk = DAT_LandscapeState.trees[valueUnk].spriteFrame;
                        imageIndexUnk = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                        _yOffset_01 = imageIndexUnk - 1 + scratchUnk;
                        if (0 < DAT_CurrentlyRenderedSpriteID && _yOffset_01 != 0 && scratchUnk != 0) {
                            DAT_RenderedUnitOwner = DAT_LandscapeState.trees[valueUnk].appleTreeColorVariation;
                            DAT_TextureRenderCoreObject.ownerIsPaletteIndex = 1;
                            /*
                              renders trees
                             */

                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                (DAT_RenderMap_DrawSomeX - DAT_LandscapeState.trees[valueUnk].gmOriginX) + 14,
                                ((DAT_RenderMap_DrawSomeY - DAT_LandscapeState.trees[valueUnk].gmOriginY)
                                    - DAT_RenderMap_YOffset)
                                    + 6,
                                DAT_GMImageHeaders.imh[_yOffset_01].width, DAT_GMImageHeaders.imh[_yOffset_01].height,
                                (byte*)((int)((DAT_GMImageOffsets[_yOffset_01]
                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                            DAT_TextureRenderCoreObject.ownerIsPaletteIndex = 0;
                            if ((DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR)
                                && (DAT_LandscapeState.trees[valueUnk].hasCrow != 0)) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_CROW,
                                    this->animationFrame36 % 12 + 73, DAT_RenderMap_DrawSomeX - 30,
                                    (DAT_RenderMap_DrawSomeY - DAT_RenderMap_YOffset) - 220);
                            }
                        }
                        DAT_SFXState.notifyAmbientSoundEvent(4);
                        DAT_SFXState.notifyAmbientSoundEvent(8);
                    }
                    if (DAT_RenderMap_RowsLeft != 0 && DAT_RenderMap_RowsLeft < 255 && innerColumn) {
                        idUnk = (uint)(short)DAT_TileMapState.MiscDisplayLayer[layerTileIndex];
                        DAT_RenderMap_WhatToDraw = idUnk & 3;
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                            DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.WallGFXLayer[layerTileIndex];
                            DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                            if (tileBuildingID != 0) {
                                DAT_RenderMap_SecondBlitImageIndex
                                    = (uint)DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                            }
                        // the pillar lookup joins the blit here, as in the original
                        blitPillar:
                            OpenSHC::Rendering::BlitMapImageWithVerticalClip();
                        } else {
                            DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_RIVER) != 0) {
                                if (DAT_GmImageAddressToBeRendered == 32) {
                                    DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[9] + 31;
                                } else {
                                    layerTileIndex = DAT_GmImageAddressToBeRendered + this->animationFrame16;
                                    if (layerTileIndex >= 51) {
                                        layerTileIndex -= 16;
                                    }
                                    DAT_GmImageAddressToBeRendered = layerTileIndex - 1 + GMFirstPictureIndex[9];
                                    if (32 < DAT_RenderMap_RowsLeft
                                        && (DAT_RenderMap_DrawSomeY - DAT_RenderMap_RowsLeft) < drawLimitUnk - 160) {
                                        DAT_SFXState.notifyAmbientSoundEvent(6);
                                    }
                                }
                                DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                                if ((idUnk & 0x800) == 0)
                                    goto blitPillar;
                                OpenSHC::Rendering::BlitMapImageWithVerticalClipAndYOffset();
                            } else {
                                DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                                if ((idUnk & 0x800) != 0) {
                                    OpenSHC::Rendering::BlitMapImageWithVerticalClipAndYOffset();
                                } else {
                                    OpenSHC::Rendering::BlitMapImageWithVerticalClip();
                                }
                                if (wallDrawnUnk) {
                                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_FLOATS,
                                        DAT_RenderMap_ImageID + 8, DAT_RenderMap_DrawSomeX,
                                        (INT_00ed3154 - DAT_RenderMap_YOffset) + 9 + DAT_RenderMap_DrawSomeY, 24);
                                }
                            }
                        }
                    }
                }
                DAT_RenderMap_DrawSomeX += 32;
            }
            if (_vpWidthPlus1 == _viewportHeight) {
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
                layerTileIndex = _viewportHeight;
            } else {
                layerTileIndex = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
            }
            for (columnUnk = _zoomOffset; columnUnk < layerTileIndex; columnUnk = columnUnk + 1) {
                _yOffset_01 = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                DAT_00ed3148 = DAT_TileMapState.LogicLayer[_yOffset_01];
                if ((DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0) {
                    if ((columnUnk < 2) || (innerColumn = TRUE, !(columnUnk < layerTileIndex - 2))) {
                        innerColumn = FALSE;
                    }
                    idUnk = (uint)DAT_TileMapState.FloatingLayer[_yOffset_01];
                    DAT_RenderMap_ImageID = (uint)DAT_TileMapState.ConstructionGFXLayer[_yOffset_01];
                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.GfxLayer[_yOffset_01];
                    if (DAT_RenderMap_ImageID != 0) {
                        DAT_GmImageAddressToBeRendered = DAT_RenderMap_ImageID;
                    }
                    DAT_RenderMap_YOffset
                        = DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[_yOffset_01]];
                    miscDisplayTile = DAT_TileMapState.MiscDisplayLayer + _yOffset_01;
                    indexUnk = (uint)DAT_TileMapState.BuildingLayer[_yOffset_01];
                    INT_00ed3154 = (*miscDisplayTile & 0x20) != 0 ? 90 : 0;
                    if (_flatView) {
                        if (indexUnk != 0) {
                            currentBuildingType = DAT_BuildingsState.buildings[indexUnk].buildingType;
                            valueUnk = DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray[(short)currentBuildingType];
                            if (valueUnk == 3) {
                                isMainTileUnk = 0;
                                if ((*miscDisplayTile & 4) != 0) {
                                    isMainTileUnk = 1;
                                }
                                if (currentBuildingType == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 24 + GMFirstPictureIndex[157];
                                } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 26 + GMFirstPictureIndex[157];
                                } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 28 + GMFirstPictureIndex[157];
                                } else {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 30 + GMFirstPictureIndex[157];
                                }
                            } else if (valueUnk >= 0) {
                                DAT_GmImageAddressToBeRendered = (INT_00ed314c & 3) + GMFirstPictureIndex[157]
                                    + ((indexUnk & 1) + valueUnk * 2) * 4;
                            }
                        } else {
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                                if ((DAT_00ed3148 & Map::LogicHelpers::L_STAIRS) != 0) {
                                    DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                    if ((DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 134U)
                                        || (DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 136U)) {
                                        DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[157] + 42;
                                    } else {
                                        DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[157] + 40;
                                    }
                                } else {
                                    if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0) {
                                        DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                        DAT_GmImageAddressToBeRendered
                                            = (INT_00ed314c & 3) + 36 + GMFirstPictureIndex[157];
                                    }
                                }
                            } else {
                                if ((DAT_00ed3148 & Map::LogicHelpers::L_ROCKY) != 0) {
                                    valueUnk = DAT_TileMapState.OrganismLayer[_yOffset_01];
                                    if (valueUnk >= 2000) {
                                        valueUnk -= 2000;
                                        if (DAT_LandscapeState.rocks[valueUnk].size > 1) {
                                            scratchUnk = DAT_LandscapeState.getRandomRockImageOffset(
                                                ((byte)DAT_TileMapState.RandomLayer[_yOffset_01] & 3) + 1);
                                            DAT_GmImageAddressToBeRendered = scratchUnk - 1
                                                + GMFirstPictureIndex[DAT_LandscapeState.rocks[valueUnk].rockGmID];
                                        }
                                    }
                                }
                            }
                        }
                        DAT_RenderMap_YOffset = 8;
                    }
                    if (indexUnk != 0) {
                        if (row < boundUnk - 42 && innerColumn && 4 < columnUnk) {
                            DAT_BuildingsState.buildings[indexUnk].visibleTileCount++;
                        }
                        pixelColour = *this->viewportState.ptrColor;
                        *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                        if ((DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0) && (innerColumn)) {
                            valueUnk = (int)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset;
                            /*
                              renders building sprite ontop of tilemap
                             */

                            DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                                (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].horizontalOffsetImage
                                    + DAT_RenderMap_DrawSomeX,
                                ((INT_00ed3154 - DAT_RenderMap_YOffset) - valueUnk) + DAT_RenderMap_DrawSomeY,
                                (int)((char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].buildingWidth),
                                valueUnk + 7,
                                (ushort*)((int)(

                                    (DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered] + 512
                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))));
                        }
                        if ((!_flatView)
                            || (DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray
                                    [(short)DAT_BuildingsState.buildings[indexUnk].buildingType]
                                < 0)) {
                            if (DAT_BuildingsState.buildings[indexUnk].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                                && DAT_TileMapState.isViewFullyRaised != 0
                                && _yOffset_01
                                    == this->translationMatrix[(short)DAT_BuildingsState.buildings[indexUnk].y + 2]
                                            .addXgetTile
                                        + 2 + (int)(short)DAT_BuildingsState.buildings[indexUnk].x) {
                                this->renderBuildingAnimation(indexUnk, DAT_RenderMap_DrawSomeX + 16,
                                    INT_00ed3154 + 24 + DAT_RenderMap_DrawSomeY, (undefined4)((int)(_yOffset_01)), 1);
                            }
                            miscDisplay = *miscDisplayTile;
                            if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_TILES) != 0) {
                                if (DAT_BuildingsState.buildings[indexUnk].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE) {
                                    if (DAT_TileMapState.isViewFullyRaised != 0) {
                                        if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_TILES)
                                            == Map::LogicHelpers::MD_BUILDING_TILES) {
                                            this->renderBuildingAnimation(indexUnk, DAT_RenderMap_DrawSomeX + 16,
                                                INT_00ed3154 + 40 + DAT_RenderMap_DrawSomeY,
                                                (undefined4)((int)(_yOffset_01)), 0);
                                        } else if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_OVERLAY_TILE) != 0) {
                                            this->renderGmOverlayBuilding(indexUnk, DAT_RenderMap_DrawSomeX,
                                                (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY,
                                                _yOffset_01);
                                        }
                                    }
                                } else {
                                    valueUnk = (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY;
                                    if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_OVERLAY_TILE) != 0) {
                                        this->renderGmOverlayBuilding(
                                            indexUnk, DAT_RenderMap_DrawSomeX, valueUnk, _yOffset_01);
                                    } else {
                                        this->renderBuildingStatusIconsAndCracks(
                                            indexUnk, DAT_RenderMap_DrawSomeX, valueUnk, _yOffset_01);
                                    }
                                }
                            }
                        }
                        if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                            this->viewportState.mouseRayBuildingID = indexUnk;
                            this->viewportState.mouseRayUnitID = 0;
                        } else {
                            *this->viewportState.ptrColor = pixelColour;
                        }
                    }
                    if ((DAT_00ed3148 & Map::LogicHelpers::L_PLAIN2_AND_PITCH) != 0
                        && (*miscDisplayTile & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState.cursorOverlayAnimationFrame, DAT_RenderMap_DrawSomeX - 35,
                            (INT_00ed3154 - DAT_RenderMap_YOffset) - 74 + DAT_RenderMap_DrawSomeY,
                            OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 16,
                            0);
                        *miscDisplayTile &= ~Map::LogicHelpers::MD_RUBBLE_INNER;
                    }
                    valueUnk = DAT_RenderMap_YOffset;
                    if (idUnk != 0) {
                        if ((DAT_TileMapState.isViewFullyRaised != 0) && (!_flatView)) {
                            if ((DAT_TileMapState.LogicLayer[_yOffset_01] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                scratchUnk = DAT_BuildingsState.getBuildingHeightForBuildingID(
                                    DAT_TileMapState.BuildingLayer[_yOffset_01]);
                                valueUnk += scratchUnk;
                            } else {
                                if ((DAT_TileMapState.LogicLayer[_yOffset_01] & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    if (DAT_TileMapState.BuildingLayer[_yOffset_01] == 0) {
                                        valueUnk = DAT_RenderMap_YOffset + 4;
                                    } else if (DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[_yOffset_01]]
                                                   .buildingType
                                        == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                        valueUnk = DAT_RenderMap_YOffset + 6;
                                    } else {
                                        valueUnk = DAT_RenderMap_YOffset + 20;
                                    }
                                }
                            }
                        }
                        do {
                            indexUnk = this->floatersArray[idUnk].variation;
                            if ((indexUnk & 1) != 0) {
                                scratchUnk = valueUnk;
                                if ((indexUnk & 8) != 0 && DAT_TileMapState.isViewFullyRaised != 0 && !_flatView
                                    && (scratchUnk = DAT_TileMapState.getTotalHeightAt(_yOffset_01, 0),
                                        scratchUnk < 0)) {
                                    scratchUnk = -1 - scratchUnk;
                                }
                                if ((*miscDisplayTile & 0x10) != 0) {
                                    this->scheduleUnitForBatchedRendering(0,
                                        this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                        (this->floatersArray[idUnk].originY - scratchUnk) + DAT_RenderMap_DrawSomeY,
                                        (undefined4)(this->floatersArray[idUnk].imageID),
                                        (undefined4)(this->floatersArray[idUnk].variation),
                                        (undefined4)((int)(this->floatersArray[idUnk].gmID)), 0);
                                } else {
                                    indexUnk = this->floatersArray[idUnk].variation;
                                    if ((indexUnk & 4) != 0) {
                                        DAT_RenderedUnitOwner
                                            = (indexUnk & 0x10) != 0 ? 0 : DAT_GameSynchronyState.currentPlayerSlotID;
                                        DAT_CurrentlyRenderedSpriteID = this->floatersArray[idUnk].gmID;
                                        indexUnk = this->floatersArray[idUnk].variation;
                                    }
                                    if ((indexUnk & 0x20) != 0) {
                                        imageIndexUnk = this->floatersArray[idUnk].imageID;
                                        floaterGmID = (GmID)this->floatersArray[idUnk].gmID;
                                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask((GmID)floaterGmID,
                                            imageIndexUnk, this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                            (int)((this->floatersArray[idUnk].originY - scratchUnk)
                                                + DAT_RenderMap_DrawSomeY),
                                            floaterGmID, ((int)indexUnk >> 0x10) + imageIndexUnk, 0);
                                    } else {
                                        if ((indexUnk & 0xffff0000) != 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                (GmID)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                                (int)((this->floatersArray[idUnk].originY - scratchUnk)
                                                    + DAT_RenderMap_DrawSomeY),
                                                (int)indexUnk >> 0x10);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGM((eGM)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX,
                                                (int)((this->floatersArray[idUnk].originY - scratchUnk)
                                                    + DAT_RenderMap_DrawSomeY));
                                        }
                                    }
                                }
                            }
                            idUnk = this->floatersArray[idUnk].nextFloaterID;
                        } while (idUnk != 0);
                    }
                    DAT_TileMapState.ConstructionGFXLayer[_yOffset_01] = 0;
                    *miscDisplayTile &= ~Map::LogicHelpers::MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                DAT_RenderMap_DrawSomeX += 32;
            }
            if (layerTileIndex == _viewportHeight) {
                _vpWidthPlus1_1 = _viewportHeight;
                alphaUnk = 200;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
            } else {
                _vpWidthPlus1_1 = _viewportHeight + 1;
                alphaUnk = 201;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
            }
            if ((!_flatView) && (zoomColumnUnk = _zoomOffset, _zoomOffset < _vpWidthPlus1_1)) {
                screenTileRow = this->screenPointToTileNumber + _zoomOffset + rowStartTileUnk;
                do {
                    columnUnk = *screenTileRow;
                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.AlphaGFXLayer[columnUnk];
                    if (DAT_GmImageAddressToBeRendered != 0
                        && (DAT_TileMapState.MiscDisplayLayer[columnUnk] & Map::LogicHelpers::MD_SEA_EDGES) == 0) {
                        if ((zoomColumnUnk < 2) || (zoomColumnUnk >= _vpWidthPlus1_1 - 2)) {
                            innerColumn = FALSE;
                        } else {
                            innerColumn = TRUE;
                        }
                        DAT_00ed3148 = DAT_TileMapState.LogicLayer[columnUnk];
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_BUILDING) != 0) {
                            drawPosField = &DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[columnUnk]]
                                                .tickRelatedVisuallyActiveIndicator;
                            if (*drawPosField > 0 && *drawPosField < 5 && innerColumn) {
                                DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[columnUnk];
                                DAT_RenderMap_YOffset
                                    = DAT_TileMapState
                                          .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[columnUnk]];
                                OpenSHC::Rendering::ApplyBlending((*drawPosField << 5) / 5);
                                if (DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0) {
                                    columnUnk = (int)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset;
                                    DAT_TextureRenderCoreObject.renderInterfaceOrBuildingOccupationArea(
                                        (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered]
                                                .horizontalOffsetImage
                                            + DAT_RenderMap_DrawSomeX,
                                        (DAT_RenderMap_DrawSomeY - DAT_RenderMap_YOffset) - columnUnk,
                                        (int)((char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered]
                                                .buildingWidth),
                                        columnUnk + 7,
                                        (ushort*)((int)(

                                            (DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered] + 512
                                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData))),
                                        (int)((*drawPosField << 5) / 5));
                                }
                            }
                        }
                    }
                    screenTileRow++;
                    DAT_RenderMap_DrawSomeX += 32;
                    zoomColumnUnk++;
                } while (zoomColumnUnk < _vpWidthPlus1_1);
            }
            rowStartTileUnk += alphaUnk;
            DAT_RenderMap_DrawSomeY += 8;
        }
        this->renderUnits();
        this->renderUnits();
        this->renderUnits();
        this->renderUnits();
        this->renderUnits();
        if ((DAT_TileMapState.mapSize == 160)
            && (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768)) {
            if (this->viewportState.isZoomedOut != 0) {
                if ((DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER)
                    || (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                    DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    DAT_PencilRenderCore.drawBlendedBlackBox(0, 716, 4056, 716, 26);
                    DAT_PencilRenderCore.drawBlendedBlackBox(0, 717, 4056, 717, 20);
                    DAT_PencilRenderCore.drawBlendedBlackBox(0, 718, 4056, 718, 14);
                    DAT_PencilRenderCore.drawBlendedBlackBox(0, 719, 4056, 719, 8);
                    DAT_PencilRenderCore.drawColorBox(0, 720, 4056, 2033, (ushort)(COL_BLACK.shortValue));
                    DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                }
                goto zoomedOutCheck;
            }
        // the zoomed-in branch joins the mouse tile lookup, as in the original
        mouseTile:
            columnUnk = this->viewportState.currentCameraOffsetX + DAT_MouseState.screenSpaceX;
            boundUnk = this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY;
            _viewportHeight = boundUnk;
            viewportWidth = columnUnk;
        } else {
        // the earlier branch enters this else, as in the original
        zoomedOutCheck:
            if (this->viewportState.isZoomedOut == 0)
                goto mouseTile;
            boundUnk = this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY;
            columnUnk = this->viewportState.currentCameraOffsetX + DAT_MouseState.screenSpaceX;
            _viewportHeight = this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY * 2;
            viewportWidth = this->viewportState.currentCameraOffsetX + 160 + DAT_MouseState.screenSpaceX * 2;
        }
        if (this->viewportState.isMouseInViewport != 0) {
            // one switch over the cursor overlay, as in the original (1000 and 1001 share the closing bracket)
            switch (DAT_MouseState.commandCursorOverlay) {
            case 1:
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CURSORS, 81,
                    viewportWidth - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[107].originX,
                    (_viewportHeight - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[107].originY) + 45);
                goto clearFloaters;
            case 3:
                DAT_TextureRenderCoreObject.renderGMWithBlending((GmID)DAT_TileMapState.cursorOverlayGmID,
                    (int)(DAT_TileMapState.cursorOverlayImageBase + 16 + DAT_TileMapState.cursorOverlayAnimationFrame),
                    viewportWidth
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originX,
                    _viewportHeight
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originY,
                    21);
            case 2:
                DAT_TextureRenderCoreObject.renderGM((eGM)DAT_TileMapState.cursorOverlayGmID,
                    (int)(DAT_TileMapState.cursorOverlayImageBase + DAT_TileMapState.cursorOverlayAnimationFrame),
                    viewportWidth
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originX,
                    _viewportHeight
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originY);
                goto clearFloaters;
            case 4:
                DAT_TextureRenderCoreObject.renderGM((eGM)DAT_TileMapState.cursorOverlayGmID,
                    (int)(DAT_TileMapState.cursorOverlayImageBase), viewportWidth - 8, _viewportHeight - 8);
                goto clearFloaters;
            case 5:
                boundUnk = (int)DAT_TileMapState.flagAnimationFrame % (int)DAT_TileMapState.flagAnimationDivisor
                    + DAT_TileMapState.cursorOverlayImageBase;
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask((GmID)DAT_TileMapState.cursorOverlayGmID, boundUnk,
                    viewportWidth
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originX,
                    _viewportHeight
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originY,
                    (GmID)((int)(DAT_TileMapState.cursorOverlayGmID)), DAT_TileMapState.flagAnimationDivisor + boundUnk,
                    0);
                goto clearFloaters;
            case 1000:
                DAT_TextureRenderCoreObject.isZoom2 = 0;
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 123, columnUnk + 28, boundUnk + 4);
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_TextManagerObject.renderInGameTextWithShadow("(", columnUnk + 60, boundUnk + 7,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_TextManagerObject.renderNumberWithShadow(
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[4]
                            - DAT_TileMapState.wallPlacementCost,
                        columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18,
                        TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderNumberWithShadow(
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[4]
                            - DAT_TileMapState.wallPlacementCost,
                        columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18,
                        TRUE, 0);
                }
                break;
            case 1001:
                DAT_TextureRenderCoreObject.isZoom2 = 0;
                DAT_TextureRenderCoreObject.renderGM(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 126, columnUnk + 28, boundUnk + 4);
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_TextManagerObject.renderInGameTextWithShadow("(", columnUnk + 60, boundUnk + 7,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                _numberToDisplay
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].currentResources[2]
                    - DAT_TileMapState.wallPlacementCost;
                DAT_TextManagerObject.renderNumberWithShadow(_numberToDisplay, columnUnk + 60, boundUnk + 7,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                break;
            default:
                goto clearFloaters;
            }
            DAT_TextManagerObject.renderInGameTextWithShadow(")", columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT,
                Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        }
    // the cursor cases share the floater clear-up, as in the original
    clearFloaters:
        DAT_MouseState.commandCursorOverlay = -1;
        this->clearAllFloatingLayerElements();
        DAT_TextureRenderCoreObject.resetMapSurfaceHeightRange();
        DAT_TextureRenderCoreObject.isZoom2 = 0;
        DAT_TileMapState.showMoatOverlay = 0;
    }

}
}
