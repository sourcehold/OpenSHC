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
        short activeIndicator;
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
        if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
            drawLimitUnk = 768;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
            drawLimitUnk = 1024;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
            drawLimitUnk = 1200;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
            drawLimitUnk = 720;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
            drawLimitUnk = 900;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
            drawLimitUnk = 1080;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
            drawLimitUnk = 1200;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
            drawLimitUnk = 1440;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
            drawLimitUnk = 1600;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
            drawLimitUnk = 768;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
            drawLimitUnk = 1050;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
            drawLimitUnk = 900;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
            drawLimitUnk = 768;
        } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
            drawLimitUnk = 600;
        }
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::updateWaterAnimationFrames, this)();
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::assignRandomTiles, this)();
        _viewportHeight = this->viewportState.viewportHeight;
        if ((DAT_TileMapState::instance.flatViewToggleValue1 != 0)
            && (DAT_TileMapState::instance.flatViewToggleValue2 != 0)) {
            _flatView = TRUE;
        }
        if (this->viewportState.isZoomedOutUnk != 0) {
            boundUnk = 4;
            _zoomOffset = 4;
        }
        _vpWidthPlus1_1 = this->viewportState.viewportHeight + 1;
        this->viewportState.unknownScreenXRelated = boundUnk * 32 + 70;
        boundUnk = this->viewportState.viewportWidth + 42;
        DAT_RenderMap_DrawSomeY::instance = 8;
        if (DAT_TileMapState::instance.mapOrientation == 0) {
        // another orientation shares this offset, as in the original
        orientationZeroOffset:
            _visualTileOffset = 8;
        } else if (DAT_TileMapState::instance.mapOrientation == 6) {
            _visualTileOffset = 80408;
        } else if (DAT_TileMapState::instance.mapOrientation == 4) {
            _visualTileOffset = 160808;
        } else {
            _visualTileOffset = 241208;
            if (DAT_TileMapState::instance.mapOrientation != 2)
                goto orientationZeroOffset;
        }
        if (this->viewportState.field_0x94 != 0) {
            if (this->viewportState.isZoomedOutUnk == 0) {
                columnUnk = 64;
                renderPass = 8;
            } else {
                columnUnk = 128;
                renderPass = 16;
            }
            DAT_RenderMap_DrawSomeY::instance = columnUnk + 8;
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
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::resetBatchedRender, this)();
        _tile = this->screenPointToTileNumber[_yOffset_01 * 401 + layerTileIndex];
        tileIndex = this->tileTranslationMatrix_YComponent[_tile];
        _tile -= this->translationMatrix[tileIndex].addXgetTile;
        offsetX = this->viewportState.someXOffset;
        offsetY = this->viewportState.someYOffset;
        if (DAT_TileMapState::instance.mapOrientation == 6) {
            valueUnk = offsetX;
            scratchUnk = -offsetY;
        } else if (DAT_TileMapState::instance.mapOrientation == 4) {
            valueUnk = -offsetY;
            scratchUnk = -offsetX;
        } else {
            valueUnk = offsetY;
            scratchUnk = offsetX;
            if (DAT_TileMapState::instance.mapOrientation == 2) {
                valueUnk = -offsetX;
                scratchUnk = offsetY;
            }
        }
        this->viewportState.tileCenterX = valueUnk + _tile;
        this->viewportState.tileCenterY = scratchUnk + tileIndex;
        DAT_TextureRenderCoreObject::instance.isZoom2 = this->viewportState.isZoomedOutUnk;
        if (this->viewportState.isZoomedOutUnk == 0) {
            layerTileIndex = DAT_WindowAndDirectDraw::instance.resolutionY + 24;
        } else {
            layerTileIndex = DAT_WindowAndDirectDraw::instance.resolutionY * 2 + 32;
        }
        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::setMapSurfaceHeightRange,
            DAT_TextureRenderCoreObject::ptr)(columnUnk, layerTileIndex);
        this->viewportState.ptrColor = (DAT_WindowAndDirectDraw::instance.surfacePointer_mapGame
            + this->viewportState.currentCameraOffsetX + DAT_MouseState::instance.screenSpaceX
            + (this->viewportState.currentCameraOffsetY + DAT_MouseState::instance.screenSpaceY) * 4056);
        this->viewportState.mouseRayBuildingID = 0;
        this->viewportState.mouseRayUnitID = 0;
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        columnUnk = 1;
        if (1 < DAT_UnitsState::instance.maxUnitCount) {
            drawPosField = &DAT_UnitsState::instance.units[1].drawX;
            do {
                if (drawPosField[60] != OpenSHC::Map::Units::ULS_INVISIBLE) {
                    *drawPosField = 0;
                    drawPosField[1] = 0;
                    drawPosField[2] = 0;
                    drawPosField[3] = 0;
                }
                columnUnk++;
                drawPosField += 584;
            } while (columnUnk < DAT_UnitsState::instance.maxUnitCount);
        }
        columnUnk = 1;
        if (1 < DAT_BuildingsState::instance.maxBuildingsCount) {
            drawPosField = &DAT_BuildingsState::instance.buildings[1].surfaceAreaUnk;
            do {
                *drawPosField = 0;
                columnUnk++;
                drawPosField += 406;
            } while (columnUnk < DAT_BuildingsState::instance.maxBuildingsCount);
        }
        for (; renderPass < boundUnk
            && (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderUnits, this)(),
                renderPass < boundUnk - 42
                    || ((DAT_TileMapState::instance
                                .LogicLayer[this->screenPointToTileNumber[_zoomOffset + rowStartTileUnk + 8]]
                            & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                        == 0));) {
            _vpWidthPlus1 = _viewportHeight + 1;
            DAT_RenderMap_DrawSomeX::instance = this->viewportState.unknownScreenXRelated;
            columnUnk = _zoomOffset;
            if (_vpWidthPlus1_1 == _vpWidthPlus1) {
                DAT_RenderMap_DrawSomeX::instance = this->viewportState.unknownScreenXRelated + 16;
                _vpWidthPlus1 = _viewportHeight;
            }
            for (; columnUnk < _vpWidthPlus1; columnUnk = columnUnk + 1) {
                layerTileIndex = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                DAT_00ed3148::instance = DAT_TileMapState::instance.LogicLayer[layerTileIndex];
                if ((DAT_00ed3148::instance & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) != 0) {
                    DAT_GmImageAddressToBeRendered::instance = GMFirstPictureIndex::instance[38] + 320;
                    DAT_RenderMap_YOffset::instance = 0;
                    MACRO_CALL(OpenSHC::UI::Drawing_Func::RenderTerrainTilesCenterPiece)();
                } else {
                    /*
                      draw every tile
                     */

                    DAT_GmImageAddressToBeRendered::instance
                        = (uint)DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                    if ((columnUnk < 2) || (innerColumn = TRUE, !(columnUnk < _vpWidthPlus1 - 2))) {
                        innerColumn = FALSE;
                    }
                    if (this->DAT_MapEditorDisplayLayer != 0) {
                        if (this->DAT_MapEditorDisplayLayer == 1) {
                            _displayLayerLogicalValue
                                = (uint)(short)DAT_TileMapState::instance.PathConnectionLayer[layerTileIndex];
                        } else if (this->DAT_MapEditorDisplayLayer == 2) {
                            _displayLayerLogicalValue
                                = (uint)(char)DAT_TileMapState::instance.PathLinkageLayer[layerTileIndex];
                        }
                        if (_displayLayerLogicalValue != 0) {
                            if (this->DAT_MapEditorDisplayLayer == 2) {
                                _displayLayerLogicalValue = 255 - (_displayLayerLogicalValue & 0xff);
                                if (DAT_TileMapState::instance.mapOrientation == 2) {
                                    _displayLayerLogicalValue = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        DAT_DirectionAlgorithmState::ptr)((byte)_displayLayerLogicalValue, 6);
                                } else if (DAT_TileMapState::instance.mapOrientation == 4) {
                                    _displayLayerLogicalValue = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        DAT_DirectionAlgorithmState::ptr)((byte)_displayLayerLogicalValue, 4);
                                } else if (DAT_TileMapState::instance.mapOrientation == 6) {
                                    _displayLayerLogicalValue = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Navigation::DirectionAlgorithmState_Func::rotateByteLeft,
                                        DAT_DirectionAlgorithmState::ptr)((byte)_displayLayerLogicalValue, 2);
                                }
                                if ((int)_displayLayerLogicalValue >= 256) {
                                    _displayLayerLogicalValue -= 256;
                                }
                                DAT_GmImageAddressToBeRendered::instance
                                    = GMFirstPictureIndex::instance[38] + 64 + _displayLayerLogicalValue;
                            } else {
                                _displayLayerLogicalValue &= 0x3f;
                                DAT_GmImageAddressToBeRendered::instance
                                    = GMFirstPictureIndex::instance[38] + _displayLayerLogicalValue;
                            }
                        }
                    }
                    _yOffset_01 = GMFirstPictureIndex::instance[157];
                    entityID = (uint)DAT_TileMapState::instance.EntityLayer[layerTileIndex];
                    valueUnk = DAT_TileMapState::instance.OrganismLayer[layerTileIndex];
                    waveFrameUnk = 0;
                    INT_00ed3154::instance = 0;
                    if ((DAT_00ed3148::instance
                            & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE
                                | Map::LogicHelpers::L_RIVER | Map::LogicHelpers::L_MARSH | Map::LogicHelpers::L_OIL))
                        != 0) {
                        if ((DAT_00ed3148::instance & Map::LogicHelpers::L_SEA) != 0) {
                            idUnk = (uint)(short)DAT_TileMapState::instance.RandomLayer[layerTileIndex];
                            INT_00ed315c::instance = idUnk & 0x7f;
                            INT_00ed314c::instance = idUnk & 0xf;
                            DAT_RenderMap_YOffset::instance = 0;
                            DAT_RenderMap_RowsLeft::instance = 8;
                            if ((DAT_TileMapState::instance.Logic2Layer[layerTileIndex]
                                    & Map::LogicHelpers::L2_PLATEAU_HIGH)
                                != 0) {
                                INT_00ed3154::instance = (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                                             & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c::instance = this->animationFrame16 + INT_00ed314c::instance;
                                if (INT_00ed314c::instance >= 16) {
                                    INT_00ed314c::instance -= 16;
                                }
                                DAT_GmImageAddressToBeRendered::instance
                                    = DAT_TileMapState::instance.GfxLayer[layerTileIndex] + INT_00ed314c::instance;
                            } else {
                                miscDisplay = DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex];
                                if ((char)miscDisplay < '\0') {
                                    DAT_GmImageAddressToBeRendered::instance
                                        = (uint)DAT_TileMapState::instance.GfxLayer[layerTileIndex]
                                        + DAT_MapRenderDefinedData::instance
                                              .field_0x4dc[(this->animationFrame36 + INT_00ed314c::instance / 2) % 12];
                                } else if ((miscDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                    int const gfx = DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                                    if (gfx == GMFirstPictureIndex::instance[166] + 1500) {
                                        int const waveFrame = (this->animationFrame36 + INT_00ed315c::instance) % 32;
                                        if (waveFrame < 18) {
                                            DAT_GmImageAddressToBeRendered::instance = gfx + waveFrame % 6;
                                        } else {
                                            DAT_GmImageAddressToBeRendered::instance
                                                = DAT_MapRenderDefinedData::instance.field_0x4dc[waveFrame % 12] + 1488
                                                + GMFirstPictureIndex::instance[166];
                                        }
                                    } else if (gfx == GMFirstPictureIndex::instance[166] + 1506) {
                                        int const waveFrame = (this->animationFrame36 + INT_00ed315c::instance) % 32;
                                        if (waveFrame < 18) {
                                            DAT_GmImageAddressToBeRendered::instance = gfx + waveFrame % 12;
                                        } else {
                                            DAT_GmImageAddressToBeRendered::instance
                                                = DAT_MapRenderDefinedData::instance.field_0x4dc[waveFrame % 12] + 1488
                                                + GMFirstPictureIndex::instance[166];
                                        }
                                    } else if (gfx == GMFirstPictureIndex::instance[166] + 1518) {
                                        int const waveFrame = (this->animationFrame36 + INT_00ed315c::instance) % 32;
                                        if (waveFrame < 18) {
                                            DAT_GmImageAddressToBeRendered::instance = gfx + waveFrame % 18;
                                        } else {
                                            DAT_GmImageAddressToBeRendered::instance
                                                = DAT_MapRenderDefinedData::instance.field_0x4dc[waveFrame % 12] + 1488
                                                + GMFirstPictureIndex::instance[166];
                                        }
                                    }
                                } else {
                                    if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                        DAT_GmImageAddressToBeRendered::instance
                                            = (uint)DAT_TileMapState::instance.GfxLayer[layerTileIndex]
                                            + DAT_MapRenderDefinedData::instance.field_0x6a4[this->animationFrame32]
                                                * 34;
                                    } else {
                                        if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) == 0) {
                                            INT_00ed314c::instance = idUnk & 7;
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
                            MACRO_CALL_MEMBER(
                                OpenSHC::Audio::SFX::SFXState_Func::notifyAmbientSoundEvent, DAT_SFXState::ptr)(2);
                            _yOffset_01 = GMFirstPictureIndex::instance[157];
                        } else if ((DAT_00ed3148::instance & Map::LogicHelpers::L_RIVER) != 0) {
                            DAT_RenderMap_RowsLeft::instance
                                = (uint)DAT_TileMapState::instance.ShowHiLayer[layerTileIndex];
                            DAT_RenderMap_YOffset::instance
                                = DAT_TileMapState::instance
                                      .heightBasedScreenYOffset[DAT_TileMapState::instance.HeightLayer[layerTileIndex]];
                            byte const logic2 = DAT_TileMapState::instance.Logic2Layer[layerTileIndex];
                            if ((logic2 & 200) != 0) {
                                INT_00ed3154::instance = (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                                             & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c::instance
                                    = DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] + this->animationFrame16;
                                DAT_GmImageAddressToBeRendered::instance
                                    = INT_00ed314c::instance % 16 + DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                            } else if ((logic2 & 7) != 0) {
                                INT_00ed3154::instance = (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                                             & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c::instance = DAT_TileMapState::instance.WallGFXLayer[layerTileIndex]
                                    + this->animationFrame16 / 2;
                                DAT_GmImageAddressToBeRendered::instance
                                    = INT_00ed314c::instance % 8 + DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                            } else if ((logic2 & 0x10) != 0) {
                                INT_00ed3154::instance = (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                                             & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c::instance
                                    = DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] + this->animationFrame16;
                                DAT_GmImageAddressToBeRendered::instance
                                    = INT_00ed314c::instance % 16 + DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                            } else if ((logic2 & 0x20) != 0) {
                                INT_00ed3154::instance = (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                                             & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                        != 0
                                    ? 90
                                    : 0;
                                INT_00ed314c::instance = (DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] >> 10)
                                    + this->animationFrame16 / 2;
                                DAT_GmImageAddressToBeRendered::instance
                                    = INT_00ed314c::instance % 8 + DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                            }
                            MACRO_CALL_MEMBER(
                                OpenSHC::Audio::SFX::SFXState_Func::notifyAmbientSoundEvent, DAT_SFXState::ptr)(7);
                            _yOffset_01 = GMFirstPictureIndex::instance[157];
                        } else if (DAT_00ed3148::instance
                            == (Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE | Map::LogicHelpers::L_MARSH
                                | Map::LogicHelpers::L_OIL)) {
                            DAT_RenderMap_YOffset::instance
                                = DAT_TileMapState::instance
                                      .heightBasedScreenYOffset[DAT_TileMapState::instance.HeightLayer[layerTileIndex]];
                            DAT_RenderMap_RowsLeft::instance
                                = (uint)DAT_TileMapState::instance.ShowHiLayer[layerTileIndex];
                            byteValueUnk = (byte)DAT_TileMapState::instance.RandomLayer[layerTileIndex];
                            lowBitsUnk = byteValueUnk & 7;
                            if (this->slowAnimationTicked != 0) {
                                DAT_TileMapState::instance.WallGFXLayer[layerTileIndex]++;
                            }
                            INT_00ed314c::instance = (uint)DAT_TileMapState::instance.WallGFXLayer[layerTileIndex];
                            if ((byteValueUnk & 7) != 0) {
                                if (lowBitsUnk == 1) {
                                    if (INT_00ed314c::instance >= 511) {
                                        DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c::instance = 0;
                                    }
                                    byteValueUnk
                                        = DAT_MapRenderDefinedData::instance.field_0x924[INT_00ed314c::instance];
                                } else {
                                    if ((lowBitsUnk != 4) && (lowBitsUnk != 5)) {
                                        if (INT_00ed314c::instance >= 127) {
                                            DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] = 0;
                                            INT_00ed314c::instance = 0;
                                        }
                                        DAT_GmImageAddressToBeRendered::instance
                                            = (int)(char)
                                                  DAT_MapRenderDefinedData::instance.field_0xb24[INT_00ed314c::instance]
                                            + (uint)DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                                        goto readBuildingLayer;
                                    }
                                    if (INT_00ed314c::instance >= 255) {
                                        DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c::instance = 0;
                                    }
                                    byteValueUnk
                                        = DAT_MapRenderDefinedData::instance.field_0xb24[INT_00ed314c::instance];
                                }
                                DAT_GmImageAddressToBeRendered::instance = (int)(char)byteValueUnk
                                    + (uint)DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                            } else {
                                if (511 < INT_00ed314c::instance) {
                                    DAT_TileMapState::instance.WallGFXLayer[layerTileIndex] = 0;
                                    INT_00ed314c::instance = 0;
                                }
                                DAT_GmImageAddressToBeRendered::instance
                                    = (int)(char)DAT_MapRenderDefinedData::instance.field_0x724[INT_00ed314c::instance]
                                    + (uint)DAT_TileMapState::instance.GfxLayer[layerTileIndex];
                            }
                        } else {
                            idUnk = (uint)DAT_TileMapState::instance.HeightLayer[layerTileIndex];
                            if ((DAT_00ed3148::instance & Map::LogicHelpers::L_CRENEL) != 0
                                && (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                       & Map::LogicHelpers::MD_SEA_EDGES)
                                    != 0) {
                                idUnk -= 8;
                            }
                            DAT_RenderMap_YOffset::instance
                                = DAT_TileMapState::instance.heightBasedScreenYOffset[idUnk];
                            if ((DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                    & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                    == 0
                                || DAT_TileMapState::instance.disableElevationRendering != 0) {
                                INT_00ed3154::instance = 0;
                            } else {
                                INT_00ed3154::instance = 90;
                            }
                            DAT_RenderMap_RowsLeft::instance
                                = (uint)DAT_TileMapState::instance.ShowHiLayer[layerTileIndex];
                        }
                    } else {
                        idUnk = (uint)DAT_TileMapState::instance.HeightLayer[layerTileIndex];
                        if ((DAT_00ed3148::instance & Map::LogicHelpers::L_CRENEL) != 0
                            && (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                   & Map::LogicHelpers::MD_SEA_EDGES)
                                != 0) {
                            idUnk -= 8;
                        }
                        DAT_RenderMap_YOffset::instance = DAT_TileMapState::instance.heightBasedScreenYOffset[idUnk];
                        if ((DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                == 0
                            || DAT_TileMapState::instance.disableElevationRendering != 0) {
                            INT_00ed3154::instance = 0;
                        } else {
                            INT_00ed3154::instance = 90;
                        }
                        DAT_RenderMap_RowsLeft::instance = (uint)DAT_TileMapState::instance.ShowHiLayer[layerTileIndex];
                    }
                // the hidden-tile path skips to the building read, as in the original
                readBuildingLayer:
                    tileBuildingID = (uint)DAT_TileMapState::instance.BuildingLayer[layerTileIndex];
                    if (_flatView) {
                        DAT_RenderMap_YOffset::instance = 8;
                        if (this->DAT_MapEditorDisplayLayer != 0) {
                            DAT_RenderMap_RowsLeft::instance = 0;
                            INT_00ed3154::instance = 0;
                        } else {
                            idUnk = (uint)(short)DAT_TileMapState::instance.RandomLayer[layerTileIndex];
                            INT_00ed314c::instance = idUnk & 0xf;
                            DAT_RenderMap_RowsLeft::instance = 0;
                            INT_00ed3154::instance = 0;
                            if (tileBuildingID == 0 || (DAT_00ed3148::instance & Map::LogicHelpers::L_MOAT) != 0) {
                                if ((DAT_00ed3148::instance & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                                    if ((DAT_00ed3148::instance & Map::LogicHelpers::L_STAIRS) != 0) {
                                        DAT_00ed3148::instance &= Map::LogicHelpers::L_SEA;
                                        if ((DAT_GmImageAddressToBeRendered::instance
                                                == GMFirstPictureIndex::instance[12] + 134U)
                                            || (DAT_GmImageAddressToBeRendered::instance
                                                == GMFirstPictureIndex::instance[12] + 136U)) {
                                            DAT_GmImageAddressToBeRendered::instance = _yOffset_01 + 42;
                                        } else {
                                            DAT_GmImageAddressToBeRendered::instance = _yOffset_01 + 40;
                                        }
                                    } else {
                                        if ((DAT_00ed3148::instance & Map::LogicHelpers::L_CRENEL) != 0) {
                                            DAT_00ed3148::instance &= Map::LogicHelpers::L_SEA;
                                            if (DAT_TileMapState::instance.DamageLayer[layerTileIndex] != 0) {
                                                DAT_GmImageAddressToBeRendered::instance
                                                    = (idUnk & 1) + 44 + _yOffset_01;
                                            } else {
                                                DAT_GmImageAddressToBeRendered::instance
                                                    = (idUnk & 3) + 36 + _yOffset_01;
                                            }
                                        } else {
                                            if (DAT_TileMapState::instance.DamageLayer[layerTileIndex] != 0) {
                                                DAT_00ed3148::instance &= Map::LogicHelpers::L_SEA;
                                                DAT_GmImageAddressToBeRendered::instance
                                                    = (idUnk & 1) + 44 + _yOffset_01;
                                            }
                                        }
                                    }
                                } else {
                                    if ((DAT_00ed3148::instance & Map::LogicHelpers::L_ROCKY) != 0) {
                                        _yOffset_01 = DAT_TileMapState::instance.OrganismLayer[layerTileIndex];
                                        if (_yOffset_01 >= 2000) {
                                            _yOffset_01 -= 2000;
                                            if (DAT_LandscapeState::instance.rocks[_yOffset_01].size > 1) {
                                                scratchUnk = MACRO_CALL_MEMBER(
                                                    OpenSHC::Map::LandscapeState_Func::getRandomRockImageOffset,
                                                    DAT_LandscapeState::ptr)((idUnk & 3) + 1);
                                                DAT_GmImageAddressToBeRendered::instance = scratchUnk - 1
                                                    + GMFirstPictureIndex::instance
                                                        [DAT_LandscapeState::instance.rocks[_yOffset_01].unknownGMID];
                                            }
                                        } else {
                                            _yOffset_01 = MACRO_CALL_MEMBER(
                                                OpenSHC::Map::LandscapeState_Func::getRandomRockImageOffset,
                                                DAT_LandscapeState::ptr)((idUnk & 3) + 1);
                                            DAT_GmImageAddressToBeRendered::instance
                                                = _yOffset_01 - 1 + GMFirstPictureIndex::instance[56];
                                        }
                                    }
                                }
                            } else {
                                currentBuildingType
                                    = DAT_BuildingsState::instance.buildings[tileBuildingID].buildingType;
                                scratchUnk = DAT_MapRenderDefinedData::instance
                                                 .BuildingRenderSomeTypeArray[(short)currentBuildingType];
                                if (scratchUnk == 3) {
                                    idUnk = 0;
                                    if ((DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                            & Map::LogicHelpers::MD_BUILDING_MAIN_TILE)
                                        != 0) {
                                        idUnk = 1;
                                    }
                                    if (currentBuildingType == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                        DAT_GmImageAddressToBeRendered::instance = _yOffset_01 + 24 + idUnk;
                                    } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                        DAT_GmImageAddressToBeRendered::instance = _yOffset_01 + 26 + idUnk;
                                    } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                        DAT_GmImageAddressToBeRendered::instance = _yOffset_01 + 28 + idUnk;
                                    } else {
                                        DAT_GmImageAddressToBeRendered::instance = _yOffset_01 + 30 + idUnk;
                                    }
                                } else if (scratchUnk >= 0) {
                                    DAT_GmImageAddressToBeRendered::instance
                                        = (idUnk & 3) + _yOffset_01 + ((tileBuildingID & 1) + scratchUnk * 2) * 4;
                                }
                            }
                        }
                    }
                    DAT_RenderMap_ImageID::instance
                        = (uint)DAT_TileMapState::instance.ConstructionGFXLayer[layerTileIndex];
                    terrainDrawnUnk = FALSE;
                    wallDrawnUnk = FALSE;
                    if (DAT_RenderMap_ImageID::instance != 0) {
                        if (DAT_TileMapState::instance.buildingPlacementFail == FALSE
                            || (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                   & Map::LogicHelpers::MD_PREVIEW_IGNORES_PLACEMENT_FAIL)
                                != 0) {
                            DAT_GmImageAddressToBeRendered::instance = DAT_RenderMap_ImageID::instance;
                            if ((DAT_00ed3148::instance & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0 && !_flatView) {
                                DAT_RenderMap_YOffset::instance
                                    = DAT_TileMapState::instance.heightBasedScreenYOffset[DAT_TileMapState::instance
                                            .DefaultHeightLayer[layerTileIndex]];
                            }
                        } else {
                            terrainDrawnUnk = TRUE;
                            wallDrawnUnk = TRUE;
                        }
                    } else {
                        if ((DAT_00ed3148::instance & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                            && DAT_TileMapState::instance.field_0x5549b8 != 0
                            && (DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_SOLITARY
                                || (_yOffset_01
                                    = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::returnOwnedMoatAtTile,
                                        DAT_TileMapState::ptr)(layerTileIndex),
                                    DAT_GameState::instance.mapAndTime
                                            .playerTeams[DAT_TileMapState::instance.moats[_yOffset_01].owner]
                                        == DAT_GameState::instance.mapAndTime
                                            .playerTeams[DAT_GameSynchronyState::instance.currentPlayerSlotID]))) {
                            DAT_RenderMap_ImageID::instance = 57;
                            terrainDrawnUnk = TRUE;
                            wallDrawnUnk = TRUE;
                        }
                    }
                    unitID = (int)(short)DAT_TileMapState::instance.UnitLayer[layerTileIndex];
                    if (unitID != 0 && unitID == DAT_UnitsState::instance.lastSelectedUnitID
                        && DAT_MenuModalComposition1::instance.activeModalDialogID
                            == OpenSHC::UI::Enums::MMT_DEBUG_DATA_UNIT_DATA) {
                        DAT_GmImageAddressToBeRendered::instance
                            = ((byte)DAT_UnitsState::instance.units[unitID].moveDelay & 0x3f)
                            + GMFirstPictureIndex::instance[38];
                    }
                    if ((DAT_00ed3148::instance & Map::LogicHelpers::L_PLAIN2_AND_PITCH) != 0
                        && (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                               & Map::LogicHelpers::MD_RUBBLE_EDGEUnk)
                            == 0
                        && !_flatView) {
                        DAT_RenderMap_YOffset::instance
                            = DAT_TileMapState::instance
                                  .heightBasedScreenYOffset[DAT_TileMapState::instance.HeightLayer[layerTileIndex] + 4];
                    }
                    if (tileBuildingID != 0) {
                        pixelColour = *this->viewportState.ptrColor;
                        *this->viewportState.ptrColor = COL_MAGENTA::instance.shortValue;
                    }
                    if (DAT_RenderMap_RowsLeft::instance != 255 && innerColumn
                        && (MACRO_CALL(OpenSHC::UI::Drawing_Func::RenderTerrainTilesCenterPiece)(), terrainDrawnUnk)) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS,
                            DAT_RenderMap_ImageID::instance, DAT_RenderMap_DrawSomeX::instance,
                            (INT_00ed3154::instance - DAT_RenderMap_YOffset::instance)
                                + DAT_RenderMap_DrawSomeY::instance,
                            24);
                    }
                    if (DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance].direction != 0
                        && tileBuildingID == 0 && innerColumn && !terrainDrawnUnk) {
                        _yOffset_01 = (int)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                          .tileOffset;
                        /*
                          renders preview of selected object
                         */

                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderFunctionResponsibleForManyGameObjects,
                            DAT_TextureRenderCoreObject::ptr)(
                            (char)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                    .horizontalOffsetImage
                                + DAT_RenderMap_DrawSomeX::instance,
                            (int)(((INT_00ed3154::instance - DAT_RenderMap_YOffset::instance) - _yOffset_01)
                                + DAT_RenderMap_DrawSomeY::instance),
                            (int)((char)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                    .buildingWidth),
                            _yOffset_01 + 7,
                            (ushort*)((int)(

                                (DAT_GMImageOffsets::instance[DAT_GmImageAddressToBeRendered::instance] + 512
                                    + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData))));
                    }
                    if (waveFrameUnk != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_ANIM_WHITECAPS, waveFrameUnk,
                            (DAT_RenderMap_DrawSomeX::instance
                                - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[173].originX)
                                + 15,
                            (DAT_RenderMap_DrawSomeY::instance
                                - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[173].originY)
                                + 7);
                    }
                    if (tileBuildingID != 0) {
                        if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA::instance.shortValue) {
                            this->viewportState.mouseRayUnitID = 0;
                            this->viewportState.mouseRayBuildingID = tileBuildingID;
                        } else {
                            *this->viewportState.ptrColor = pixelColour;
                        }
                    }
                    if ((DAT_00ed3148::instance & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_CRENEL)) == 0
                        && tileBuildingID == 0) {
                        miscDisplay = DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex];
                        if ((miscDisplay & Map::LogicHelpers::MD_SEA_EDGES) != 0
                            && (DAT_RenderMap_ImageID::instance == 0
                                || (((DAT_00ed3148::instance & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                                    && (DAT_TileMapState::instance.field_0x5549b8 != 0))))
                            && (DAT_00ed3148::instance
                                   & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                                == 0
                            && !_flatView) {
                            idUnk = (uint)DAT_TileMapState::instance.WallGFXLayer[layerTileIndex];
                            DAT_GmImageAddressToBeRendered::instance
                                = (uint)DAT_TileMapState::instance.AlphaGFXLayer[layerTileIndex];
                            scratchUnk = idUnk - DAT_TileMapState::instance.heightBasedScreenYOffset[idUnk];
                            _yOffset_01 = DAT_RenderMap_DrawSomeX::instance;
                            if ((miscDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                scratchUnk = (scratchUnk - idUnk) + INT_00ed3154::instance + 7;
                            } else {
                                if ((char)miscDisplay < '\0') {
                                    _yOffset_01 = (int)DAT_GMImageHeaders::instance
                                                      .imh[DAT_GmImageAddressToBeRendered::instance
                                                          + GMFirstPictureIndex::instance[54] - 1]
                                                      .height;
                                    /*
                                      renders wall connections
                                     */

                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                          renderFunctionResponsibleForManyGameObjects,
                                        DAT_TextureRenderCoreObject::ptr)(DAT_RenderMap_DrawSomeX::instance,
                                        (int)(((scratchUnk - idUnk) - _yOffset_01) + INT_00ed3154::instance + 98
                                            + DAT_RenderMap_DrawSomeY::instance),
                                        DAT_GMImageHeaders::instance
                                            .imh[DAT_GmImageAddressToBeRendered::instance
                                                + GMFirstPictureIndex::instance[54] - 1]
                                            .width,
                                        _yOffset_01 - scratchUnk,
                                        (ushort*)((int)(

                                            (DAT_GMImageOffsets::instance[GMFirstPictureIndex::instance[54] - 1
                                                 + DAT_GmImageAddressToBeRendered::instance]
                                                + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData))));
                                    goto readFloatingLayer;
                                }
                                if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                    scratchUnk = (scratchUnk - idUnk) + INT_00ed3154::instance;
                                    _yOffset_01 = DAT_RenderMap_DrawSomeX::instance + 16;
                                } else {
                                    if ((miscDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) == 0)
                                        goto readFloatingLayer;
                                    scratchUnk = (scratchUnk - idUnk) + INT_00ed3154::instance - 1;
                                }
                            }
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_GmImageAddressToBeRendered::instance, _yOffset_01,
                                (int)(scratchUnk + DAT_RenderMap_DrawSomeY::instance));
                        }
                    }
                // two paths share the floating-layer read, as in the original
                readFloatingLayer:
                    _yOffset_01 = DAT_RenderMap_YOffset::instance;
                    idUnk = (uint)DAT_TileMapState::instance.FloatingLayer[layerTileIndex];
                    if (idUnk != 0) {
                        if ((DAT_TileMapState::instance.refreshRelatedOne != 0) && (!_flatView)) {
                            if ((DAT_TileMapState::instance.LogicLayer[layerTileIndex]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                tileBuildingID = (uint)DAT_TileMapState::instance.BuildingLayer[layerTileIndex];
                                scratchUnk = MACRO_CALL_MEMBER(
                                    OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                                    DAT_BuildingsState::ptr)(tileBuildingID);
                                _yOffset_01 += scratchUnk;
                            } else {
                                if ((DAT_TileMapState::instance.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    tileBuildingID = (uint)DAT_TileMapState::instance.BuildingLayer[layerTileIndex];
                                    if (tileBuildingID != 0) {
                                        if (DAT_BuildingsState::instance.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                            _yOffset_01 = DAT_RenderMap_YOffset::instance + 6;
                                        } else {
                                            _yOffset_01 = DAT_RenderMap_YOffset::instance + 20;
                                        }
                                    } else {
                                        _yOffset_01 = DAT_RenderMap_YOffset::instance + 4;
                                    }
                                }
                            }
                        }
                        do {
                            indexUnk = this->floatersArray[idUnk].variation;
                            if ((indexUnk & 2) != 0) {
                                if ((DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                        & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                    != 0) {
                                    MACRO_CALL_MEMBER(
                                        OpenSHC::Rendering::ViewportRenderState_Func::scheduleUnitForBatchedRendering,
                                        this)(0, this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                        (this->floatersArray[idUnk].originY - _yOffset_01)
                                            + DAT_RenderMap_DrawSomeY::instance,
                                        (undefined4)(this->floatersArray[idUnk].imageID), (undefined4)((int)(indexUnk)),
                                        (undefined4)((int)(this->floatersArray[idUnk].gmID)), 0);
                                } else {
                                    if ((indexUnk & 4) != 0) {
                                        DAT_RenderedUnitOwner::instance = (indexUnk & 0x10) != 0
                                            ? 0
                                            : DAT_GameSynchronyState::instance.currentPlayerSlotID;
                                        DAT_CurrentlyRenderedSpriteID::instance = this->floatersArray[idUnk].gmID;
                                        indexUnk = this->floatersArray[idUnk].variation;
                                    }
                                    if ((indexUnk & 0x20) != 0) {
                                        scratchUnk = this->floatersArray[idUnk].imageID;
                                        floaterGmID = (GmID)this->floatersArray[idUnk].gmID;
                                        MACRO_CALL_MEMBER(
                                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                            DAT_TextureRenderCoreObject::ptr)((GmID)floaterGmID, scratchUnk,
                                            this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                            (int)((this->floatersArray[idUnk].originY - _yOffset_01)
                                                + DAT_RenderMap_DrawSomeY::instance),
                                            floaterGmID, ((int)indexUnk >> 0x10) + scratchUnk, 0);
                                    } else {
                                        if ((indexUnk & 0xffff0000) != 0) {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                                DAT_TextureRenderCoreObject::ptr)((GmID)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                                (int)((this->floatersArray[idUnk].originY - _yOffset_01)
                                                    + DAT_RenderMap_DrawSomeY::instance),
                                                (int)indexUnk >> 0x10);
                                        } else {
                                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                DAT_TextureRenderCoreObject::ptr)((eGM)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                                (int)((this->floatersArray[idUnk].originY - _yOffset_01)
                                                    + DAT_RenderMap_DrawSomeY::instance));
                                        }
                                    }
                                }
                            }
                            idUnk = this->floatersArray[idUnk].nextFloaterID;
                        } while (idUnk != 0);
                    }
                    _yOffset_01 = 0;
                    if (entityID != 0) {
                        for (;
                            (scratchUnk = DAT_RenderMap_YOffset::instance, _yOffset_01 = _yOffset_01 + 1,
                            _yOffset_01 < 10 && (DAT_EntityState::instance.entityArray[entityID].logicalState != 0));) {
                            if (DAT_EntityState::instance.entityArray[entityID].graphicType2 != 0
                                && ((currentEntityType = DAT_EntityState::instance.entityArray[entityID].entityType,
                                        currentEntityType == OpenSHC::Map::Entities::EntityTypeInt__ET_CROW
                                            || (currentEntityType == OpenSHC::Map::Entities::ET_SEAGULLUnk))
                                    || (currentEntityType == OpenSHC::Map::Entities::ET_COW_FLYING))
                                && DAT_EntityState::instance.entityArray[entityID].imageID != 0) {
                                DAT_RenderedUnitOwner::instance
                                    = DAT_EntityState::instance.entityArray[entityID].colorUnk;
                                DAT_CurrentlyRenderedSpriteID::instance
                                    = (GmIDInt)DAT_EntityState::instance.entityArray[entityID].gmID;
                                if ((DAT_TileMapState::instance.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                    != 0) {
                                    tileBuildingID = (uint)DAT_TileMapState::instance.BuildingLayer[layerTileIndex];
                                    imageIndexUnk = MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                                        DAT_BuildingsState::ptr)(tileBuildingID);
                                    scratchUnk += imageIndexUnk;
                                } else {
                                    if ((DAT_TileMapState::instance.LogicLayer[layerTileIndex]
                                            & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                        != 0) {
                                        tileBuildingID = (uint)DAT_TileMapState::instance.BuildingLayer[layerTileIndex];
                                        if (tileBuildingID != 0) {
                                            scratchUnk = DAT_RenderMap_YOffset::instance + 20;
                                        } else {
                                            scratchUnk = DAT_RenderMap_YOffset::instance + 4;
                                        }
                                    }
                                }
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Rendering::ViewportRenderState_Func::scheduleUnitForBatchedRendering,
                                    this)(4294967295,
                                    (DAT_EntityState::instance.entityArray[entityID].x1
                                        - DAT_EntityState::instance.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX::instance,
                                    ((DAT_EntityState::instance.entityArray[entityID].y1
                                         - DAT_EntityState::instance.entityArray[entityID].originY)
                                        - scratchUnk)
                                        + DAT_RenderMap_DrawSomeY::instance,
                                    (undefined4)(DAT_EntityState::instance.entityArray[entityID].imageID), 20, 0, 0);
                            }
                            scratchUnk = DAT_EntityState::instance.entityArray[entityID].nextEntityOnThisTileByID;
                            if (entityID == scratchUnk || DAT_GameSynchronyState::instance.syncStatus != 0
                                || (entityID = scratchUnk, scratchUnk == 0))
                                break;
                        }
                    }
                    entityID = (uint)DAT_TileMapState::instance.EntityLayer[layerTileIndex];
                    if (tileBuildingID != 0
                        && DAT_BuildingsState::instance.buildings[tileBuildingID].buildingType
                            == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                        && !_flatView && DAT_TileMapState::instance.refreshRelatedOne != 0
                        && (DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                               & Map::LogicHelpers::MD_BUILDING_TILES)
                            == Map::LogicHelpers::MD_BUILDING_MAIN_TILE) {
                        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderGmOverlayBuilding2, this)(
                            tileBuildingID, DAT_RenderMap_DrawSomeX::instance,
                            INT_00ed3154::instance + DAT_RenderMap_DrawSomeY::instance, layerTileIndex);
                    }
                    /*
                      ------ BEGIN RENDER UNITS ------
                     */

                    if ((unitID != 0)
                        && (MACRO_CALL_MEMBER(
                                OpenSHC::Map::Units::UnitsState_Func::triggerDesyncIfTileUnitLinkageInvalid,
                                DAT_UnitsState::ptr)(layerTileIndex),
                            0 < unitID)) {
                        for (; _yOffset_01 = DAT_RenderMap_DrawSomeX::instance,
                               DAT_UnitsState::instance.units[unitID].logicalState
                                != OpenSHC::Map::Units::ULS_INVISIBLE;) {
                            DAT_CurrentlyRenderedSpriteID::instance
                                = (GmIDInt)DAT_UnitsState::instance.units[unitID].spriteID;
                            waveFrameUnk = 0;
                            if ((DAT_UnitsState::instance.units[unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                && (DAT_GameState::instance.mapAndTime
                                        .playerTeams[DAT_UnitsState::instance.units[unitID].owner]
                                    != DAT_GameState::instance.mapAndTime
                                        .playerTeams[DAT_GameSynchronyState::instance.currentPlayerSlotID])) {
                                assassinDistance
                                    = DAT_UnitsState::instance.units[unitID].assassinsMicroDistanceToEnemyUnk;
                                if (assassinDistance <= 160
                                    || (currentUnitState = DAT_UnitsState::instance.units[unitID].state.generic,
                                        currentUnitState == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                                            || (currentUnitState
                                                == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL))) {
                                    if (120 < assassinDistance
                                        && (DAT_GameSynchronyState::instance.currentGameMode
                                                != OpenSHC::Game::GM_SOLITARY
                                            || (DAT_UnitsState::instance.units[unitID].idleCounterUnk <= 2400))) {
                                        waveFrameUnk = 16;
                                    }
                                    goto checkUnitOwnerColour;
                                }
                                if ((DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_SOLITARY)
                                    && (2400 < DAT_UnitsState::instance.units[unitID].idleCounterUnk))
                                    goto checkUnitOwnerColour;
                            } else {
                            // two unit checks jump into this else branch, as in the original
                            checkUnitOwnerColour:
                                if (DAT_UnitsState::instance.units[unitID].field_0x5a != 0) {
                                    DAT_RenderedUnitOwner::instance = 9;
                                } else {
                                    DAT_RenderedUnitOwner::instance
                                        = DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex;
                                }
                                imageIndexUnk = GMFirstPictureIndex::instance[DAT_CurrentlyRenderedSpriteID::instance];
                                frameUnk = DAT_UnitsState::instance.units[unitID].gfxNumber;
                                imageIndex = frameUnk - 1 + imageIndexUnk;
                                yOffsetUnk = DAT_RenderMap_YOffset::instance;
                                if (DAT_TileMapState::instance.refreshRelatedOne != 0) {
                                    if (_flatView) {
                                        yOffsetUnk = ((int)(char)DAT_UnitsState::instance.units[unitID].negativeHeight
                                                         - DAT_UnitsState::instance.units[unitID].buildingHeight)
                                            + DAT_RenderMap_YOffset::instance;
                                    } else {
                                        yOffsetUnk = (uint)(byte)DAT_UnitsState::instance.units[unitID].field_0x83
                                            + DAT_UnitsState::instance.units[unitID].terrainOrClimbHeight;
                                    }
                                }
                                unitDrawX = DAT_UnitsState::instance.units[unitID].orientationRelatedPositionX;
                                shortValueUnk = DAT_UnitsState::instance.units[unitID].orientationRelatedPositionY;
                                DAT_UnitsState::instance.units[unitID].field_0x41c
                                    = unitDrawX - 6 + DAT_RenderMap_DrawSomeX::instance;
                                unitDrawX = ((short)DAT_UnitsState::instance.units[unitID].field_0x5c
                                                - DAT_UnitsState::instance.units[unitID].field_0x2a)
                                    + (short)_yOffset_01 + unitDrawX;
                                byteValueUnk = DAT_UnitsState::instance.units[unitID].negativeHeight;
                                DAT_UnitsState::instance.units[unitID].field_0x420
                                    = (shortValueUnk - yOffsetUnk) - 12 + DAT_RenderMap_DrawSomeY::instance;
                                heightUnk = (short)DAT_UnitsState::instance.units[unitID].unknownV;
                                drawWidthUnk = DAT_UnitsState::instance.units[unitID].field_0x84;
                                unitBuildingHeight = DAT_UnitsState::instance.units[unitID].buildingHeight;
                                DAT_UnitsState::instance.units[unitID].drawX = unitDrawX;
                                shortValueUnk = (((drawWidthUnk - unitBuildingHeight) - (short)yOffsetUnk) - heightUnk)
                                    + (short)DAT_RenderMap_DrawSomeY::instance + (short)(char)byteValueUnk
                                    + shortValueUnk;
                                drawWidthUnk = DAT_GMImageHeaders::instance.imh[imageIndex].width;
                                DAT_UnitsState::instance.units[unitID].drawY = shortValueUnk;
                                DAT_UnitsState::instance.units[unitID].drawWidth = drawWidthUnk;
                                if (byteValueUnk != 0) {
                                    heightUnk = (heightUnk - (char)byteValueUnk) + 8;
                                } else {
                                    heightUnk = DAT_GMImageHeaders::instance.imh[imageIndex].height;
                                }
                                unitVanish = DAT_UnitsState::instance.units[unitID].vanish;
                                DAT_UnitsState::instance.units[unitID].drawHeight1 = heightUnk;
                                if (unitVanish != 0) {
                                    if (unitVanish != 1) {
                                        if (waveFrameUnk != 0) {
                                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                  renderUnitAnimationWithBlendingUnk,
                                                DAT_TextureRenderCoreObject::ptr)(unitDrawX, shortValueUnk,
                                                drawWidthUnk, DAT_UnitsState::instance.units[unitID].drawHeight1,
                                                (byte*)((int)((DAT_GMImageOffsets::instance[imageIndex]
                                                    + (int)
                                                        DAT_TextureRenderCoreObject::instance.gmProcessedImageData))),
                                                waveFrameUnk);
                                        } else {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderUnitAnimationUnk,
                                                DAT_TextureRenderCoreObject::ptr)(unitDrawX, shortValueUnk,
                                                drawWidthUnk, DAT_UnitsState::instance.units[unitID].drawHeight1,
                                                (byte*)((int)((DAT_GMImageOffsets::instance[imageIndex]
                                                    + (int)
                                                        DAT_TextureRenderCoreObject::instance.gmProcessedImageData))));
                                        }
                                        unitVanish = DAT_UnitsState::instance.units[unitID].vanish;
                                        if (1 < unitVanish) {
                                            DAT_UnitsState::instance.units[unitID].vanish = unitVanish - 1;
                                        }
                                    }
                                } else {

                                    unitField64 = DAT_UnitsState::instance.units[unitID].field_0x64;
                                    if (unitField64 == 1) {
                                        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::
                                                              scheduleUnitForBatchedRendering,
                                            this)(unitID, (undefined4)(unitDrawX), (undefined4)(shortValueUnk),
                                            (undefined4)(drawWidthUnk),
                                            (undefined4)(DAT_UnitsState::instance.units[unitID].drawHeight1),
                                            (undefined4)((int)(DAT_GMImageOffsets::instance[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData)),
                                            1);
                                    } else if (unitField64 == 2) {
                                        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::
                                                              scheduleUnitForBatchedRendering,
                                            this)(unitID, (undefined4)(unitDrawX), (undefined4)(shortValueUnk),
                                            (undefined4)(drawWidthUnk),
                                            (undefined4)(DAT_UnitsState::instance.units[unitID].drawHeight1),
                                            (undefined4)((int)(DAT_GMImageOffsets::instance[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData)),
                                            0);
                                    } else if ((DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex]
                                                   & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                            != 0
                                        && DAT_UnitsState::instance.units[unitID].field_0x64 != -1) {
                                        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::
                                                              scheduleUnitForBatchedRendering,
                                            this)(unitID, (undefined4)(unitDrawX), (undefined4)(shortValueUnk),
                                            (undefined4)(drawWidthUnk),
                                            (undefined4)(DAT_UnitsState::instance.units[unitID].drawHeight1),
                                            (undefined4)((int)(DAT_GMImageOffsets::instance[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData)),
                                            0);
                                    } else if ((DAT_00ed3148::instance & Map::LogicHelpers::L_BUILDING) != 0) {
                                        if (DAT_BuildingsState::instance.buildings[tileBuildingID].buildingType
                                                != OpenSHC::Map::Buildings::BT_TOWER2
                                            || (heightUnk = DAT_UnitsState::instance.units[unitID]
                                                    .facingDirectionMapOrientationCorrected,
                                                heightUnk != 2 && (heightUnk != 6))) {
                                            MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::
                                                                  scheduleUnitForBatchedRendering,
                                                this)(unitID, (undefined4)(unitDrawX), (undefined4)(shortValueUnk),
                                                (undefined4)(drawWidthUnk),
                                                (undefined4)(DAT_UnitsState::instance.units[unitID].drawHeight1),
                                                (undefined4)((int)(DAT_GMImageOffsets::instance[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData)),
                                                1);
                                        } else {
                                            if ((DAT_UnitsState::instance.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                                && (imageA = DAT_UnitsState::instance.units[unitID].imageID2,
                                                    imageA != 0)) {
                                                heightUnk = DAT_UnitsState::instance.units[unitID].field_0x86;
                                                if (heightUnk < 0) {
                                                    savedHeightUnk = 0;
                                                } else {
                                                    savedHeightUnk = heightUnk;
                                                }
                                                frameUnk = (32 - waveFrameUnk) / 3;
                                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                      renderUnitAnimationWithBlendingUnk,
                                                    DAT_TextureRenderCoreObject::ptr)(unitDrawX,
                                                    DAT_UnitsState::instance.units[unitID].field_0x86 + shortValueUnk,
                                                    drawWidthUnk,
                                                    DAT_UnitsState::instance.units[unitID].drawHeight1 - savedHeightUnk,
                                                    (byte*)((
                                                        int)((DAT_GMImageOffsets::instance[imageA - 1 + imageIndexUnk]
                                                        + (int)DAT_TextureRenderCoreObject::instance
                                                            .gmProcessedImageData))),
                                                    (16 - frameUnk) * 2);
                                                drawYOffsetA = DAT_UnitsState::instance.units[unitID].drawYOffset;
                                                if (drawYOffsetA != 0) {
                                                    shortValueUnk = DAT_UnitsState::instance.units[unitID].field_0x86;
                                                    if (shortValueUnk < 0) {
                                                        offA = 0;
                                                    } else {
                                                        offA = shortValueUnk;
                                                    }
                                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                          renderUnitAnimationWithBlendingUnk,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        DAT_UnitsState::instance.units[unitID].drawX,
                                                        shortValueUnk + DAT_UnitsState::instance.units[unitID].drawY,
                                                        DAT_UnitsState::instance.units[unitID].drawWidth,
                                                        DAT_UnitsState::instance.units[unitID].drawHeight1 - offA,
                                                        (byte*)((
                                                            int)((DAT_GMImageOffsets::instance
                                                                      [GMFirstPictureIndex::instance
                                                                              [DAT_CurrentlyRenderedSpriteID::instance]
                                                                          - 1 + drawYOffsetA]
                                                            + (int)DAT_TextureRenderCoreObject::instance
                                                                .gmProcessedImageData))),
                                                        32 - frameUnk);
                                                }
                                            }
                                            pixelColour = *this->viewportState.ptrColor;
                                            *this->viewportState.ptrColor = COL_MAGENTA::instance.shortValue;
                                            field86A = DAT_UnitsState::instance.units[unitID].field_0x86;
                                            if (waveFrameUnk != 0) {
                                                if (field86A < 0) {
                                                    offB = 0;
                                                } else {
                                                    offB = field86A;
                                                }
                                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                      renderUnitAnimationWithBlendingUnk,
                                                    DAT_TextureRenderCoreObject::ptr)(
                                                    DAT_UnitsState::instance.units[unitID].drawX,
                                                    field86A + DAT_UnitsState::instance.units[unitID].drawY,
                                                    DAT_UnitsState::instance.units[unitID].drawWidth,
                                                    DAT_UnitsState::instance.units[unitID].drawHeight1 - offB,
                                                    (byte*)((int)((DAT_GMImageOffsets::instance[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject::instance
                                                            .gmProcessedImageData))),
                                                    waveFrameUnk);
                                            } else {
                                                if (field86A < 0) {
                                                    offC = 0;
                                                } else {
                                                    offC = field86A;
                                                }
                                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                      renderUnitAnimationUnk,
                                                    DAT_TextureRenderCoreObject::ptr)(
                                                    DAT_UnitsState::instance.units[unitID].drawX,
                                                    field86A + DAT_UnitsState::instance.units[unitID].drawY,
                                                    DAT_UnitsState::instance.units[unitID].drawWidth,
                                                    DAT_UnitsState::instance.units[unitID].drawHeight1 - offC,
                                                    (byte*)((int)((DAT_GMImageOffsets::instance[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject::instance
                                                            .gmProcessedImageData))));
                                            }
                                            graphicSizeA = DAT_UnitsState::instance.units[unitID].graphicSize;
                                            if (graphicSizeA != 4 && graphicSizeA >= 2) {
                                                DAT_CurrentlyRenderedSpriteID::instance
                                                    = (GmIDInt)DAT_UnitsState::instance.units[unitID].gmIDUnk;
                                                DAT_RenderedUnitOwner::instance
                                                    = (uint)DAT_UnitsState::instance.units[unitID].displayColorPlayerID;
                                                imageB = DAT_UnitsState::instance.units[unitID].imageIDUnk;
                                                if (0 < imageB) {
                                                    field88A = DAT_UnitsState::instance.units[unitID].field_0x88;
                                                    if (field88A < 0) {
                                                        offF = 0;
                                                    } else {
                                                        offF = field88A;
                                                    }
                                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                          renderUnitAnimationUnk,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        DAT_UnitsState::instance.units[unitID].drawX,
                                                        field88A + DAT_UnitsState::instance.units[unitID].drawY,
                                                        DAT_UnitsState::instance.units[unitID].drawWidth,
                                                        DAT_UnitsState::instance.units[unitID].drawHeight1 - offF,
                                                        (byte*)((
                                                            int)((DAT_GMImageOffsets::instance
                                                                      [GMFirstPictureIndex::instance
                                                                              [DAT_CurrentlyRenderedSpriteID::instance]
                                                                          + imageB - 1]
                                                            + (int)DAT_TextureRenderCoreObject::instance
                                                                .gmProcessedImageData))));
                                                }
                                            }
                                            if (DAT_UnitsState::instance.units[unitID].graphicSize >= 3) {
                                                imageC = DAT_UnitsState::instance.units[unitID].imageID2;
                                                if (0 < imageC) {
                                                    drawYOffsetB = DAT_UnitsState::instance.units[unitID].drawYOffset;
                                                    if (drawYOffsetB < 0) {
                                                        offG = 0;
                                                    } else {
                                                        offG = drawYOffsetB;
                                                    }
                                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                          renderUnitAnimationUnk,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        DAT_UnitsState::instance.units[unitID].drawX,
                                                        drawYOffsetB + DAT_UnitsState::instance.units[unitID].drawY,
                                                        DAT_UnitsState::instance.units[unitID].drawWidth,
                                                        DAT_UnitsState::instance.units[unitID].drawHeight1 - offG,
                                                        (byte*)((
                                                            int)((DAT_GMImageOffsets::instance
                                                                      [GMFirstPictureIndex::instance
                                                                              [DAT_CurrentlyRenderedSpriteID::instance]
                                                                          + imageC - 1]
                                                            + (int)DAT_TextureRenderCoreObject::instance
                                                                .gmProcessedImageData))));
                                                }
                                                if (DAT_GameSynchronyState::instance.currentGameMode
                                                    != OpenSHC::Game::GM_SOLITARY) {
                                                    currentUnitType = DAT_UnitsState::instance.units[unitID].unitType;
                                                    if ((currentUnitType == OpenSHC::Map::Units::UT_S_TOWER)
                                                        && (DAT_UnitsState::instance.units[unitID].dying == 0)) {
                                                        flagX = DAT_UnitsState::instance.units[unitID].drawX;
                                                        flagY = DAT_UnitsState::instance.units[unitID].drawY;
                                                        switch (DAT_UnitsState::instance.units[unitID]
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
                                                            || (DAT_UnitsState::instance.units[unitID].dying != 0))
                                                            goto checkMagentaKey;
                                                        flagX = DAT_UnitsState::instance.units[unitID].drawX;
                                                        flagY = DAT_UnitsState::instance.units[unitID].drawY;
                                                        switch (DAT_UnitsState::instance.units[unitID]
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
                                                    DAT_RenderedUnitOwner::instance
                                                        = (uint)DAT_UnitsState::instance.units[unitID].owner;
                                                    DAT_CurrentlyRenderedSpriteID::instance
                                                        = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                                                    int const animationTick
                                                        = (DAT_UnitsState::instance.units[unitID].fixedRng
                                                              + DAT_GameState::instance.mapAndTime.totalGameTicksUnk)
                                                        % 64;
                                                    MACRO_CALL_MEMBER(
                                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, animationTick / 2 + 1,
                                                        flagX, flagY);
                                                }
                                            }
                                        // the sprite path above joins the colour-key test, as in the original
                                        checkMagentaKey:
                                            if (*this->viewportState.ptrColor
                                                == (ushort)COL_MAGENTA::instance.shortValue) {
                                                *this->viewportState.ptrColor = pixelColour;
                                            } else {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            }
                                        }
                                    } else {
                                        if ((DAT_UnitsState::instance.units[unitID].unitType
                                                == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                            && (imageD = DAT_UnitsState::instance.units[unitID].imageID2,
                                                imageD != 0)) {
                                            heightUnk = DAT_UnitsState::instance.units[unitID].field_0x86;
                                            if (heightUnk < 0) {
                                                alphaUnk = 0;
                                            } else {
                                                alphaUnk = (uint)heightUnk;
                                            }
                                            frameUnk = (32 - waveFrameUnk) / 3;
                                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                  renderUnitAnimationWithBlendingUnk,
                                                DAT_TextureRenderCoreObject::ptr)(unitDrawX,
                                                DAT_UnitsState::instance.units[unitID].field_0x86 + shortValueUnk,
                                                drawWidthUnk,
                                                (int)(DAT_UnitsState::instance.units[unitID].drawHeight1 - alphaUnk),
                                                (byte*)((int)((DAT_GMImageOffsets::instance[imageD - 1 + imageIndexUnk]
                                                    + (int)
                                                        DAT_TextureRenderCoreObject::instance.gmProcessedImageData))),
                                                (16 - frameUnk) * 2);
                                            drawYOffsetC = DAT_UnitsState::instance.units[unitID].drawYOffset;
                                            if (drawYOffsetC != 0) {
                                                shortValueUnk = DAT_UnitsState::instance.units[unitID].field_0x86;
                                                if (shortValueUnk < 0) {
                                                    offD = 0;
                                                } else {
                                                    offD = shortValueUnk;
                                                }
                                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                      renderUnitAnimationWithBlendingUnk,
                                                    DAT_TextureRenderCoreObject::ptr)(
                                                    DAT_UnitsState::instance.units[unitID].drawX,
                                                    shortValueUnk + DAT_UnitsState::instance.units[unitID].drawY,
                                                    DAT_UnitsState::instance.units[unitID].drawWidth,
                                                    DAT_UnitsState::instance.units[unitID].drawHeight1 - offD,
                                                    (byte*)((int)((DAT_GMImageOffsets::instance
                                                                       [GMFirstPictureIndex::instance
                                                                               [DAT_CurrentlyRenderedSpriteID::instance]
                                                                           - 1 + drawYOffsetC]
                                                        + (int)DAT_TextureRenderCoreObject::instance
                                                            .gmProcessedImageData))),
                                                    32 - frameUnk);
                                            }
                                        }
                                        pixelColour = *this->viewportState.ptrColor;
                                        *this->viewportState.ptrColor = COL_MAGENTA::instance.shortValue;
                                        byteValueUnk
                                            = DAT_UnitsState::instance.units[unitID].disappearFadeAlphaCountdown;
                                        if (byteValueUnk != 0) {
                                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                  renderUnitAnimationWithBlendingUnk,
                                                DAT_TextureRenderCoreObject::ptr)(
                                                DAT_UnitsState::instance.units[unitID].drawX,
                                                DAT_UnitsState::instance.units[unitID].drawY,
                                                DAT_UnitsState::instance.units[unitID].drawWidth,
                                                DAT_UnitsState::instance.units[unitID].drawHeight1,
                                                (byte*)((int)((DAT_GMImageOffsets::instance[imageIndex]
                                                    + (int)
                                                        DAT_TextureRenderCoreObject::instance.gmProcessedImageData))),
                                                (int)((char)byteValueUnk));
                                            if (*this->viewportState.ptrColor
                                                == (ushort)COL_MAGENTA::instance.shortValue) {
                                                *this->viewportState.ptrColor = pixelColour;
                                            } else {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            }
                                        } else {
                                            if (DAT_UnitsState::instance.units[unitID].graphicSize == 4) {
                                                MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::
                                                                      renderAssassinClimbingOverlay,
                                                    this)(unitID);
                                            }
                                            field86B = DAT_UnitsState::instance.units[unitID].field_0x86;
                                            if (field86B < 0) {
                                                offE = 0;
                                            } else {
                                                offE = field86B;
                                            }
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderUnitAnimationUnk,
                                                DAT_TextureRenderCoreObject::ptr)(
                                                DAT_UnitsState::instance.units[unitID].drawX,
                                                field86B + DAT_UnitsState::instance.units[unitID].drawY,
                                                DAT_UnitsState::instance.units[unitID].drawWidth,
                                                DAT_UnitsState::instance.units[unitID].drawHeight1 - offE,
                                                (byte*)((int)((DAT_GMImageOffsets::instance[imageIndex]
                                                    + (int)
                                                        DAT_TextureRenderCoreObject::instance.gmProcessedImageData))));
                                            graphicSizeB = DAT_UnitsState::instance.units[unitID].graphicSize;
                                            if (graphicSizeB != 4 && graphicSizeB >= 2) {
                                                DAT_CurrentlyRenderedSpriteID::instance
                                                    = (GmIDInt)DAT_UnitsState::instance.units[unitID].gmIDUnk;
                                                DAT_RenderedUnitOwner::instance
                                                    = (uint)DAT_UnitsState::instance.units[unitID].displayColorPlayerID;
                                                imageE = DAT_UnitsState::instance.units[unitID].imageIDUnk;
                                                if (0 < imageE) {
                                                    field88B = DAT_UnitsState::instance.units[unitID].field_0x88;
                                                    if (field88B < 0) {
                                                        offH = 0;
                                                    } else {
                                                        offH = field88B;
                                                    }
                                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                          renderUnitAnimationUnk,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        DAT_UnitsState::instance.units[unitID].drawX,
                                                        field88B + DAT_UnitsState::instance.units[unitID].drawY,
                                                        DAT_UnitsState::instance.units[unitID].drawWidth,
                                                        DAT_UnitsState::instance.units[unitID].drawHeight1 - offH,
                                                        (byte*)((
                                                            int)((DAT_GMImageOffsets::instance
                                                                      [GMFirstPictureIndex::instance
                                                                              [DAT_CurrentlyRenderedSpriteID::instance]
                                                                          + imageE - 1]
                                                            + (int)DAT_TextureRenderCoreObject::instance
                                                                .gmProcessedImageData))));
                                                }
                                            }
                                            if (DAT_UnitsState::instance.units[unitID].graphicSize >= 3) {
                                                imageF = DAT_UnitsState::instance.units[unitID].imageID2;
                                                if (0 < imageF) {
                                                    drawYOffsetD = DAT_UnitsState::instance.units[unitID].drawYOffset;
                                                    if (drawYOffsetD < 0) {
                                                        offI = 0;
                                                    } else {
                                                        offI = drawYOffsetD;
                                                    }
                                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                                          renderUnitAnimationUnk,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        DAT_UnitsState::instance.units[unitID].drawX,
                                                        drawYOffsetD + DAT_UnitsState::instance.units[unitID].drawY,
                                                        DAT_UnitsState::instance.units[unitID].drawWidth,
                                                        DAT_UnitsState::instance.units[unitID].drawHeight1 - offI,
                                                        (byte*)((
                                                            int)((DAT_GMImageOffsets::instance
                                                                      [GMFirstPictureIndex::instance
                                                                              [DAT_CurrentlyRenderedSpriteID::instance]
                                                                          + imageF - 1]
                                                            + (int)DAT_TextureRenderCoreObject::instance
                                                                .gmProcessedImageData))));
                                                }
                                                if (DAT_GameSynchronyState::instance.currentGameMode
                                                    != OpenSHC::Game::GM_SOLITARY) {
                                                    currentUnitType = DAT_UnitsState::instance.units[unitID].unitType;
                                                    if ((currentUnitType == OpenSHC::Map::Units::UT_S_TOWER)
                                                        && (DAT_UnitsState::instance.units[unitID].dying == 0)) {
                                                        flagXB = DAT_UnitsState::instance.units[unitID].drawX;
                                                        flagYB = DAT_UnitsState::instance.units[unitID].drawY;
                                                        switch (DAT_UnitsState::instance.units[unitID]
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
                                                            || (DAT_UnitsState::instance.units[unitID].dying != 0))
                                                            goto checkMagentaKeyAgain;
                                                        flagXB = DAT_UnitsState::instance.units[unitID].drawX;
                                                        flagYB = DAT_UnitsState::instance.units[unitID].drawY;
                                                        switch (DAT_UnitsState::instance.units[unitID]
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
                                                    DAT_RenderedUnitOwner::instance
                                                        = (uint)DAT_UnitsState::instance.units[unitID].owner;
                                                    DAT_CurrentlyRenderedSpriteID::instance
                                                        = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                                                    int const animationTick
                                                        = (DAT_UnitsState::instance.units[unitID].fixedRng
                                                              + DAT_GameState::instance.mapAndTime.totalGameTicksUnk)
                                                        % 64;
                                                    MACRO_CALL_MEMBER(
                                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                        DAT_TextureRenderCoreObject::ptr)(
                                                        OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, animationTick / 2 + 1,
                                                        flagXB, flagYB);
                                                }
                                            }
                                        // the second sprite path joins this colour-key test, as in the original
                                        checkMagentaKeyAgain:
                                            if (*this->viewportState.ptrColor
                                                == (ushort)COL_MAGENTA::instance.shortValue) {
                                                *this->viewportState.ptrColor = pixelColour;
                                            } else {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            }
                                        }
                                        if (DAT_UnitsState::instance.units[unitID].isSelected != 0
                                            && DAT_UnitsState::instance.units[unitID].usingTeleport == 0
                                            && DAT_UnitsState::instance.units[unitID].disappearFadeAlphaCountdown
                                                == 0) {
                                            selectX = (DAT_UnitsState::instance.units[unitID].drawWidth - 22) / 2;
                                            if (DAT_UnitsState::instance.units[unitID].unitType
                                                == OpenSHC::Map::Units::UT_LORD) {
                                                if (DAT_UnitsState::instance.units[unitID].maxHealthRatingLord == 0) {
                                                    MACRO_CALL_MEMBER(
                                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState::instance.units[unitID].healthbar + 17,
                                                        DAT_UnitsState::instance.units[unitID].drawX + selectX,
                                                        DAT_UnitsState::instance.units[unitID].someDrawYOffset - 6
                                                            + DAT_UnitsState::instance.units[unitID].drawY);
                                                } else {
                                                    MACRO_CALL_MEMBER(
                                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState::instance.units[unitID].healthbar + 228
                                                            + DAT_UnitsState::instance.units[unitID].maxHealthRatingLord
                                                                * 11,
                                                        DAT_UnitsState::instance.units[unitID].drawX + selectX,
                                                        DAT_UnitsState::instance.units[unitID].someDrawYOffset - 8
                                                            + DAT_UnitsState::instance.units[unitID].drawY);
                                                }
                                            } else {
                                                int const fear
                                                    = DAT_GameState::instance
                                                          .playerDataArray[DAT_UnitsState::instance.units[unitID].owner]
                                                          .fearFactorLevel;
                                                if (fear != 0) {
                                                    int fearImage;
                                                    if (fear > 0) {
                                                        fearImage = fear * 11 + 118;
                                                    } else {
                                                        fearImage = 173 - fear * 11;
                                                    }
                                                    MACRO_CALL_MEMBER(
                                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState::instance.units[unitID].healthbar + fearImage,
                                                        DAT_UnitsState::instance.units[unitID].drawX + selectX,
                                                        DAT_UnitsState::instance.units[unitID].someDrawYOffset - 8
                                                            + DAT_UnitsState::instance.units[unitID].drawY);
                                                } else {
                                                    MACRO_CALL_MEMBER(
                                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_FLOATS,
                                                        DAT_UnitsState::instance.units[unitID].healthbar + 17,
                                                        DAT_UnitsState::instance.units[unitID].drawX + selectX,
                                                        DAT_UnitsState::instance.units[unitID].someDrawYOffset - 6
                                                            + DAT_UnitsState::instance.units[unitID].drawY);
                                                }
                                            }
                                            if (DAT_UnitsState::instance.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_A_ASSASSIN
                                                && DAT_GameState::instance.mapAndTime
                                                        .playerTeams[DAT_UnitsState::instance.units[unitID].owner]
                                                    == DAT_GameState::instance.mapAndTime.playerTeams
                                                        [DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                && (DAT_UnitsState::instance.units[unitID]
                                                            .assassinsMicroDistanceToEnemyUnk
                                                        <= 160
                                                    || ((currentUnitState
                                                        = DAT_UnitsState::instance.units[unitID].state.generic,
                                                        currentUnitState == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                                                            || (currentUnitState
                                                                == OpenSHC::Map::Units::States::
                                                                    US_MELEE_ATTACK_WALL))))) {
                                                MACRO_CALL_MEMBER(
                                                    OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                                    DAT_TextureRenderCoreObject::ptr)(
                                                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 447,
                                                    DAT_UnitsState::instance.units[unitID].drawX + 2 + selectX,
                                                    DAT_UnitsState::instance.units[unitID].someDrawYOffset - 27
                                                        + DAT_UnitsState::instance.units[unitID].drawY,
                                                    16);
                                            }
                                        }
                                        if ((unitID != 0)
                                            && (field6e = DAT_UnitsState::instance.units[unitID].field_0x6e,
                                                field6e != 0)) {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                field6e + 212, DAT_UnitsState::instance.units[unitID].drawX,
                                                DAT_UnitsState::instance.units[unitID].someDrawYOffset - 54
                                                    + DAT_UnitsState::instance.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, field6e + 220, 0);
                                            DAT_UnitsState::instance.units[unitID].field_0x6e = 0;
                                        }
                                        switch (DAT_UnitsState::instance.units[unitID].field_0x6c) {
                                        case 1:
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                DAT_TileMapState::instance.cursorOverlayAnimationFrame + 32,
                                                DAT_UnitsState::instance.units[unitID].field_0x2a - 53
                                                    + DAT_UnitsState::instance.units[unitID].drawX,
                                                DAT_UnitsState::instance.units[unitID].someDrawYOffset - 70
                                                    + DAT_UnitsState::instance.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                DAT_TileMapState::instance.cursorOverlayAnimationFrame + 48, 0);
                                            DAT_UnitsState::instance.units[unitID].field_0x6c = 0;
                                            break;
                                        case 2: {
                                            int const frame = DAT_TileMapState::instance.cursorOverlayAnimationFrame;
                                            int offsetX = 0;
                                            int offsetY = 0;
                                            switch (DAT_UnitsState::instance.units[unitID].unitType) {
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
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                frame + 116, DAT_UnitsState::instance.units[unitID].drawX + offsetX,
                                                (DAT_UnitsState::instance.units[unitID].someDrawYOffset - offsetY)
                                                    + DAT_UnitsState::instance.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 132, 0);
                                            DAT_UnitsState::instance.units[unitID].field_0x6c = 0;
                                            break;
                                        }
                                        case 3: {
                                            int const frame = DAT_TileMapState::instance.cursorOverlayAnimationFrame;
                                            int offsetX = 0;
                                            int offsetY = 0;
                                            switch (DAT_UnitsState::instance.units[unitID].unitType) {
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
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                frame + 148, DAT_UnitsState::instance.units[unitID].drawX + offsetX,
                                                (DAT_UnitsState::instance.units[unitID].someDrawYOffset - offsetY)
                                                    + DAT_UnitsState::instance.units[unitID].drawY,
                                                OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 164, 0);
                                            DAT_UnitsState::instance.units[unitID].field_0x6c = 0;
                                            break;
                                        }
                                        }
                                    }
                                }
                            }
                            unitID = (int)(short)DAT_UnitsState::instance.units[unitID].nextUnitOnTheSameTile;
                            if ((DAT_GameSynchronyState::instance.syncStatus != 0) || (unitID <= 0))
                                break;
                        }
                    }
                    /*
                      ------ END RENDER UNITS ------
                     */

                    entityStep = 0;
                    _yOffset_01 = DAT_RenderMap_YOffset::instance;
                    if (entityID != 0) {
                        do {
                            entityStep++;
                            if ((entityStep >= 10)
                                || (DAT_EntityState::instance.entityArray[entityID].logicalState == 0))
                                break;
                            if (DAT_EntityState::instance.entityArray[entityID].graphicType2 != 0) {
                                DAT_CurrentlyRenderedSpriteID::instance
                                    = (GmIDInt)DAT_EntityState::instance.entityArray[entityID].gmID;
                                if ((DAT_CurrentlyRenderedSpriteID::instance == OpenSHC::IO::Graphics::GID_BODY_FIRE)
                                    || (DAT_CurrentlyRenderedSpriteID::instance
                                        == OpenSHC::IO::Graphics::GID_BODY_FIRE_2)) {
                                    entitiesDrawn++;
                                    if ((DAT_EntityState::instance.entityArray[entityID].fireIntensity == 0)
                                        && (entitiesDrawn >= 80)) {
                                        if (entitiesDrawn < 200) {
                                            byteValueUnk
                                                = (byte)DAT_EntityState::instance.entityArray[entityID].rng_1 & 1;
                                        } else {
                                            byteValueUnk
                                                = (byte)DAT_EntityState::instance.entityArray[entityID].rng_1 & 3;
                                        }
                                        if (byteValueUnk != 0)
                                            break;
                                    }
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::notifyAmbientSoundEvent,
                                        DAT_SFXState::ptr)(5);
                                    _yOffset_01 = DAT_RenderMap_YOffset::instance;
                                }
                                DAT_RenderedUnitOwner::instance
                                    = DAT_EntityState::instance.entityArray[entityID].colorUnk;
                                terrainDrawnUnk = FALSE;
                                scratchUnk = DAT_EntityState::instance.entityArray[entityID].height;

                                BOOLEnum skipEntity = FALSE;
                                switch (DAT_CurrentlyRenderedSpriteID::instance) {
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
                                    if (DAT_TileMapState::instance.refreshRelatedOne == 0 || _flatView) {
                                        scratchUnk = _yOffset_01;
                                    }
                                    break;
                                case OpenSHC::IO::Graphics::GID_BODY_BRAZIER:
                                    imageIndexUnk = scratchUnk + 4
                                        + (_yOffset_01 - (uint)DAT_TileMapState::instance.HeightLayer[layerTileIndex]);
                                    if (DAT_TileMapState::instance.refreshRelatedOne != 0) {
                                        scratchUnk = _yOffset_01;
                                        if ((!_flatView)
                                            && (scratchUnk = imageIndexUnk,
                                                DAT_TileMapState::instance.BuildingLayer[layerTileIndex] != 0)) {
                                            scratchUnk = imageIndexUnk - 10;
                                        }
                                    } else {
                                        scratchUnk = _yOffset_01;
                                        if (DAT_TileMapState::instance.BuildingLayer[layerTileIndex] != 0) {
                                            scratchUnk = _yOffset_01 + 20;
                                        }
                                    }
                                    terrainDrawnUnk = TRUE;
                                    break;
                                case OpenSHC::IO::Graphics::GID_ANIM_HEADS:
                                    scratchUnk += 7
                                        + (_yOffset_01 - (uint)DAT_TileMapState::instance.HeightLayer[layerTileIndex]);
                                    idUnk = DAT_TileMapState::instance.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
                                    if (idUnk != 0) {
                                        scratchUnk += 18;
                                    }
                                    if (DAT_TileMapState::instance.refreshRelatedOne == 0) {
                                        scratchUnk = _yOffset_01 + 20;
                                        if (DAT_TileMapState::instance.BuildingLayer[layerTileIndex] == 0) {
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
                                    if (DAT_EntityState::instance.entityArray[entityID].someCounter_OR_hitGround != 0
                                        && (DAT_TileMapState::instance.refreshRelatedOne == 0 || (_flatView))) {
                                        scratchUnk = _yOffset_01;
                                    }
                                    break;
                                }
                                if (!skipEntity) {
                                    if (terrainDrawnUnk) {
                                        if ((DAT_EntityState::instance.entityArray[entityID].overlayGmPictureIndex != 0)
                                            && (DAT_TextureRenderCoreObject::instance.isZoom2 != 0)) {
                                            entityID = DAT_EntityState::instance.entityArray[entityID]
                                                           .nextEntityOnThisTileByID;
                                            continue;
                                        }
                                        blendA = DAT_EntityState::instance.entityArray[entityID].blendStrength;
                                        if (blendA < 0) {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                                DAT_TextureRenderCoreObject::ptr)(
                                                (GmID)DAT_CurrentlyRenderedSpriteID::instance,
                                                DAT_EntityState::instance.entityArray[entityID].graphicType2,
                                                (DAT_EntityState::instance.entityArray[entityID].x1
                                                    - DAT_EntityState::instance.entityArray[entityID].originX)
                                                    + DAT_RenderMap_DrawSomeX::instance,
                                                (int)(((DAT_EntityState::instance.entityArray[entityID].y1
                                                           - DAT_EntityState::instance.entityArray[entityID].originY)
                                                          - scratchUnk)
                                                    + DAT_RenderMap_DrawSomeY::instance),
                                                (GmID)(DAT_CurrentlyRenderedSpriteID::instance),
                                                DAT_EntityState::instance.entityArray[entityID].imageID, -1 - blendA);
                                            _yOffset_01 = DAT_RenderMap_YOffset::instance;
                                        } else {
                                            _yOffset_01 = DAT_EntityState::instance.entityArray[entityID].originY;
                                            if (blendA != 0) {
                                                MACRO_CALL_MEMBER(
                                                    OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                                    DAT_TextureRenderCoreObject::ptr)(
                                                    (GmID)DAT_CurrentlyRenderedSpriteID::instance,
                                                    DAT_EntityState::instance.entityArray[entityID].graphicType2,
                                                    (DAT_EntityState::instance.entityArray[entityID].x1
                                                        - DAT_EntityState::instance.entityArray[entityID].originX)
                                                        + DAT_RenderMap_DrawSomeX::instance,
                                                    (int)((int)(((DAT_EntityState::instance.entityArray[entityID].y1
                                                                     - _yOffset_01)
                                                                    - scratchUnk)
                                                        + DAT_RenderMap_DrawSomeY::instance)),
                                                    blendA);
                                                _yOffset_01 = DAT_RenderMap_YOffset::instance;
                                            } else {
                                                MACRO_CALL_MEMBER(
                                                    OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                    DAT_TextureRenderCoreObject::ptr)(
                                                    (eGM)DAT_CurrentlyRenderedSpriteID::instance,
                                                    DAT_EntityState::instance.entityArray[entityID].graphicType2,
                                                    (DAT_EntityState::instance.entityArray[entityID].x1
                                                        - DAT_EntityState::instance.entityArray[entityID].originX)
                                                        + DAT_RenderMap_DrawSomeX::instance,
                                                    (int)((int)(((DAT_EntityState::instance.entityArray[entityID].y1
                                                                     - _yOffset_01)
                                                                    - scratchUnk)
                                                        + DAT_RenderMap_DrawSomeY::instance)));
                                                _yOffset_01 = DAT_RenderMap_YOffset::instance;
                                            }
                                        }
                                    } else {
                                        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::
                                                              scheduleUnitForBatchedRendering,
                                            this)(4294967295,
                                            (DAT_EntityState::instance.entityArray[entityID].x1
                                                - DAT_EntityState::instance.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX::instance,
                                            ((DAT_EntityState::instance.entityArray[entityID].y1
                                                 - DAT_EntityState::instance.entityArray[entityID].originY)
                                                - scratchUnk)
                                                + DAT_RenderMap_DrawSomeY::instance,
                                            (undefined4)(DAT_EntityState::instance.entityArray[entityID].graphicType2),
                                            (undefined4)(DAT_EntityState::instance.entityArray[entityID].blendStrength),
                                            (undefined4)(DAT_EntityState::instance.entityArray[entityID].imageID), 0);
                                        _yOffset_01 = DAT_RenderMap_YOffset::instance;
                                    }
                                }
                            }
                            scratchUnk = DAT_EntityState::instance.entityArray[entityID].nextEntityOnThisTileByID;
                            if ((entityID == scratchUnk)
                                || (entityID = scratchUnk, DAT_GameSynchronyState::instance.syncStatus != 0))
                                break;

                        } while (entityID != 0);
                    }
                    entityID = (uint)(byte)DAT_TileMapState::instance.EntityLayerLT25[layerTileIndex];
                    _yOffset_01 = 0;
                    if (entityID != 0) {
                        do {
                            _yOffset_01++;
                            if (_yOffset_01 >= 10)
                                break;
                            if (DAT_EntityState::instance.entityArray[entityID].tile != layerTileIndex) {
                                DAT_TileMapState::instance.EntityLayerLT25[layerTileIndex] = '\0';
                                break;
                            }
                            if (DAT_EntityState::instance.entityArray[entityID].logicalState == 0)
                                break;
                            scratchUnk = DAT_EntityState::instance.entityArray[entityID].graphicType2;
                            if (scratchUnk != 0) {
                                DAT_CurrentlyRenderedSpriteID::instance
                                    = (GmIDInt)DAT_EntityState::instance.entityArray[entityID].gmID;
                                DAT_RenderedUnitOwner::instance
                                    = DAT_EntityState::instance.entityArray[entityID].colorUnk;
                                imageIndexUnk = DAT_EntityState::instance.entityArray[entityID].height;
                                if ((DAT_EntityState::instance.entityArray[entityID].overlayGmPictureIndex != 0)
                                    && (DAT_TextureRenderCoreObject::instance.isZoom2 != 0)) {
                                    entityID = DAT_EntityState::instance.entityArray[entityID].nextEntityOnThisTileByID;
                                    continue;
                                }
                                blendB = DAT_EntityState::instance.entityArray[entityID].blendStrength;
                                if (blendB < 0) {
                                    MACRO_CALL_MEMBER(
                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                        DAT_TextureRenderCoreObject::ptr)((GmID)DAT_CurrentlyRenderedSpriteID::instance,
                                        scratchUnk,
                                        (DAT_EntityState::instance.entityArray[entityID].x1
                                            - DAT_EntityState::instance.entityArray[entityID].originX)
                                            + DAT_RenderMap_DrawSomeX::instance,
                                        (int)(((DAT_EntityState::instance.entityArray[entityID].y1
                                                   - DAT_EntityState::instance.entityArray[entityID].originY)
                                                  - imageIndexUnk)
                                            + DAT_RenderMap_DrawSomeY::instance),
                                        (GmID)(DAT_CurrentlyRenderedSpriteID::instance),
                                        DAT_EntityState::instance.entityArray[entityID].imageID, -1 - blendB);
                                } else {
                                    frameUnk = DAT_EntityState::instance.entityArray[entityID].originY;
                                    if (blendB != 0) {
                                        MACRO_CALL_MEMBER(
                                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                            DAT_TextureRenderCoreObject::ptr)(
                                            (GmID)DAT_CurrentlyRenderedSpriteID::instance, scratchUnk,
                                            (int)((int)((DAT_EntityState::instance.entityArray[entityID].x1
                                                            - DAT_EntityState::instance.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX::instance)),
                                            (int)((int)(((DAT_EntityState::instance.entityArray[entityID].y1 - frameUnk)
                                                            - imageIndexUnk)
                                                + DAT_RenderMap_DrawSomeY::instance)),
                                            blendB);
                                    } else {
                                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                            DAT_TextureRenderCoreObject::ptr)(
                                            (eGM)DAT_CurrentlyRenderedSpriteID::instance, scratchUnk,
                                            (int)((int)((DAT_EntityState::instance.entityArray[entityID].x1
                                                            - DAT_EntityState::instance.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX::instance)),
                                            (int)((int)(((DAT_EntityState::instance.entityArray[entityID].y1 - frameUnk)
                                                            - imageIndexUnk)
                                                + DAT_RenderMap_DrawSomeY::instance)));
                                    }
                                }
                                overlayPicture = DAT_EntityState::instance.entityArray[entityID].overlayGmPictureIndex;
                                if (overlayPicture != 0) {
                                    shortValueUnk = DAT_EntityState::instance.entityArray[entityID].blendStrength;
                                    currentEntityType = DAT_EntityState::instance.entityArray[entityID].entityType;
                                    frameUnk = (DAT_EntityState::instance.entityArray[entityID].x1
                                                   - DAT_EntityState::instance.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX::instance;
                                    imageIndexUnk = ((DAT_EntityState::instance.entityArray[entityID].y1
                                                         - DAT_EntityState::instance.entityArray[entityID].originY)
                                                        - imageIndexUnk)
                                        + DAT_RenderMap_DrawSomeY::instance;
                                    DAT_TextManagerObject::instance.textSurfaceTarget
                                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                                    scratchUnk = shortValueUnk;
                                    alphaUnk = 0;
                                    if ((currentEntityType == (OpenSHC::Map::Entities::EntityType)42)
                                        || (currentEntityType == (OpenSHC::Map::Entities::EntityType)43)) {
                                        DAT_EntityState::instance.entityArray[entityID].blendStrength
                                            = shortValueUnk - 2;
                                        DAT_TextManagerObject::instance.renderPlusSignForNumbers = 1;
                                        if (currentEntityType == (OpenSHC::Map::Entities::EntityType)43) {
                                            alphaUnk = 255;
                                        }
                                    }
                                    if (scratchUnk < 0) {
                                        scratchUnk = 0;
                                    }
                                    DAT_CurrentlyRenderedSpriteID::instance
                                        = (GmIDInt)DAT_EntityState::instance.entityArray[entityID].overlayGmID;
                                    MACRO_CALL_MEMBER(
                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                        DAT_TextureRenderCoreObject::ptr)((GmID)DAT_CurrentlyRenderedSpriteID::instance,
                                        overlayPicture,
                                        DAT_EntityState::instance.entityArray[entityID].overlayOffsetX + frameUnk,
                                        DAT_EntityState::instance.entityArray[entityID].overlayOffsetY + imageIndexUnk,
                                        scratchUnk);
                                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                                        DAT_TextManagerObject::ptr)(
                                        DAT_EntityState::instance.entityArray[entityID].displayValue,
                                        DAT_EntityState::instance.entityArray[entityID].displayValueOffsetX + frameUnk,
                                        DAT_EntityState::instance.entityArray[entityID].displayValueOffsetY
                                            + imageIndexUnk,
                                        OpenSHC::Text::TTA_LEFT, alphaUnk, 18, FALSE, scratchUnk);
                                    DAT_TextManagerObject::instance.textSurfaceTarget
                                        = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                                    DAT_TextManagerObject::instance.renderPlusSignForNumbers = 0;
                                }
                            }
                            idUnk = (uint)DAT_EntityState::instance.entityArray[entityID].nextEntityOnThisTileByID;
                            if ((entityID == idUnk)
                                || (entityID = idUnk, DAT_GameSynchronyState::instance.syncStatus != 0))
                                break;
                        } while (entityID != 0);
                    }
                    if ((valueUnk != 0) && (valueUnk < 2000)) {
                        DAT_CurrentlyRenderedSpriteID::instance
                            = (GmIDInt)DAT_LandscapeState::instance.trees[valueUnk].treeTypeBasedValue1;
                        scratchUnk = DAT_LandscapeState::instance.trees[valueUnk].animationFrameUnk;
                        imageIndexUnk = GMFirstPictureIndex::instance[DAT_CurrentlyRenderedSpriteID::instance];
                        _yOffset_01 = imageIndexUnk - 1 + scratchUnk;
                        if (0 < DAT_CurrentlyRenderedSpriteID::instance && _yOffset_01 != 0 && scratchUnk != 0) {
                            DAT_RenderedUnitOwner::instance
                                = DAT_LandscapeState::instance.trees[valueUnk].appleTreeColorVariation;
                            DAT_TextureRenderCoreObject::instance.mbr_0x10 = 1;
                            /*
                              renders trees
                             */

                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderUnitAnimationUnk,
                                DAT_TextureRenderCoreObject::ptr)(
                                (DAT_RenderMap_DrawSomeX::instance
                                    - DAT_LandscapeState::instance.trees[valueUnk].gmOriginX)
                                    + 14,
                                ((DAT_RenderMap_DrawSomeY::instance
                                     - DAT_LandscapeState::instance.trees[valueUnk].gmOriginY)
                                    - DAT_RenderMap_YOffset::instance)
                                    + 6,
                                DAT_GMImageHeaders::instance.imh[_yOffset_01].width,
                                DAT_GMImageHeaders::instance.imh[_yOffset_01].height,
                                (byte*)((int)((DAT_GMImageOffsets::instance[_yOffset_01]
                                    + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData))));
                            DAT_TextureRenderCoreObject::instance.mbr_0x10 = 0;
                            if ((DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_EDITOR)
                                && (DAT_LandscapeState::instance.trees[valueUnk].hasCrow != 0)) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_BODY_CROW,
                                    this->animationFrame36 % 12 + 73, DAT_RenderMap_DrawSomeX::instance - 30,
                                    (DAT_RenderMap_DrawSomeY::instance - DAT_RenderMap_YOffset::instance) - 220);
                            }
                        }
                        MACRO_CALL_MEMBER(
                            OpenSHC::Audio::SFX::SFXState_Func::notifyAmbientSoundEvent, DAT_SFXState::ptr)(4);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Audio::SFX::SFXState_Func::notifyAmbientSoundEvent, DAT_SFXState::ptr)(8);
                    }
                    if (DAT_RenderMap_RowsLeft::instance != 0 && DAT_RenderMap_RowsLeft::instance < 255
                        && innerColumn) {
                        idUnk = (uint)(short)DAT_TileMapState::instance.MiscDisplayLayer[layerTileIndex];
                        DAT_RenderMap_WhatToDraw::instance = idUnk & 3;
                        if ((DAT_00ed3148::instance & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                            DAT_GmImageAddressToBeRendered::instance
                                = (uint)DAT_TileMapState::instance.WallGFXLayer[layerTileIndex];
                            DAT_RenderMap_SecondBlitImageIndex::instance = DAT_GmImageAddressToBeRendered::instance;
                            if (tileBuildingID != 0) {
                                DAT_RenderMap_SecondBlitImageIndex::instance
                                    = (uint)DAT_TileMapState::instance.PillarGFXLayer[layerTileIndex];
                            }
                        // the pillar lookup joins the blit here, as in the original
                        blitPillar:
                            MACRO_CALL(OpenSHC::Rendering_Func::BlitMapImageWithVerticalClip)();
                        } else {
                            DAT_GmImageAddressToBeRendered::instance
                                = (uint)DAT_TileMapState::instance.PillarGFXLayer[layerTileIndex];
                            if ((DAT_00ed3148::instance & Map::LogicHelpers::L_RIVER) != 0) {
                                if (DAT_GmImageAddressToBeRendered::instance == 32) {
                                    DAT_GmImageAddressToBeRendered::instance = GMFirstPictureIndex::instance[9] + 31;
                                } else {
                                    layerTileIndex = DAT_GmImageAddressToBeRendered::instance + this->animationFrame16;
                                    if (layerTileIndex >= 51) {
                                        layerTileIndex -= 16;
                                    }
                                    DAT_GmImageAddressToBeRendered::instance
                                        = layerTileIndex - 1 + GMFirstPictureIndex::instance[9];
                                    if (32 < DAT_RenderMap_RowsLeft::instance
                                        && (DAT_RenderMap_DrawSomeY::instance - DAT_RenderMap_RowsLeft::instance)
                                            < drawLimitUnk - 160) {
                                        MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::notifyAmbientSoundEvent,
                                            DAT_SFXState::ptr)(6);
                                    }
                                }
                                DAT_RenderMap_SecondBlitImageIndex::instance = DAT_GmImageAddressToBeRendered::instance;
                                if ((idUnk & 0x800) == 0)
                                    goto blitPillar;
                                MACRO_CALL(OpenSHC::Rendering_Func::BlitMapImageWithVerticalClipAndYOffset)();
                            } else {
                                DAT_RenderMap_SecondBlitImageIndex::instance = DAT_GmImageAddressToBeRendered::instance;
                                if ((idUnk & 0x800) != 0) {
                                    MACRO_CALL(OpenSHC::Rendering_Func::BlitMapImageWithVerticalClipAndYOffset)();
                                } else {
                                    MACRO_CALL(OpenSHC::Rendering_Func::BlitMapImageWithVerticalClip)();
                                }
                                if (wallDrawnUnk) {
                                    MACRO_CALL_MEMBER(
                                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS,
                                        DAT_RenderMap_ImageID::instance + 8, DAT_RenderMap_DrawSomeX::instance,
                                        (INT_00ed3154::instance - DAT_RenderMap_YOffset::instance) + 9
                                            + DAT_RenderMap_DrawSomeY::instance,
                                        24);
                                }
                            }
                        }
                    }
                }
                DAT_RenderMap_DrawSomeX::instance += 32;
            }
            columnUnk = _zoomOffset;
            if (_vpWidthPlus1 == _viewportHeight) {
                DAT_RenderMap_DrawSomeX::instance = this->viewportState.unknownScreenXRelated + 16;
                layerTileIndex = _viewportHeight;
            } else {
                layerTileIndex = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX::instance = this->viewportState.unknownScreenXRelated;
            }
            for (; columnUnk < layerTileIndex; columnUnk = columnUnk + 1) {
                _yOffset_01 = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                DAT_00ed3148::instance = DAT_TileMapState::instance.LogicLayer[_yOffset_01];
                if ((DAT_00ed3148::instance & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0) {
                    if ((columnUnk < 2) || (innerColumn = TRUE, !(columnUnk < layerTileIndex - 2))) {
                        innerColumn = FALSE;
                    }
                    idUnk = (uint)DAT_TileMapState::instance.FloatingLayer[_yOffset_01];
                    DAT_RenderMap_ImageID::instance
                        = (uint)DAT_TileMapState::instance.ConstructionGFXLayer[_yOffset_01];
                    DAT_GmImageAddressToBeRendered::instance = (uint)DAT_TileMapState::instance.GfxLayer[_yOffset_01];
                    if (DAT_RenderMap_ImageID::instance != 0) {
                        DAT_GmImageAddressToBeRendered::instance = DAT_RenderMap_ImageID::instance;
                    }
                    DAT_RenderMap_YOffset::instance
                        = DAT_TileMapState::instance
                              .heightBasedScreenYOffset[DAT_TileMapState::instance.HeightLayer[_yOffset_01]];
                    miscDisplayTile = DAT_TileMapState::instance.MiscDisplayLayer + _yOffset_01;
                    indexUnk = (uint)DAT_TileMapState::instance.BuildingLayer[_yOffset_01];
                    INT_00ed3154::instance = (*miscDisplayTile & 0x20) != 0 ? 90 : 0;
                    if (_flatView) {
                        if (indexUnk != 0) {
                            currentBuildingType = DAT_BuildingsState::instance.buildings[indexUnk].buildingType;
                            valueUnk = DAT_MapRenderDefinedData::instance
                                           .BuildingRenderSomeTypeArray[(short)currentBuildingType];
                            if (valueUnk == 3) {
                                isMainTileUnk = (*miscDisplayTile & 4) != 0 ? 1 : 0;
                                if (currentBuildingType == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                    DAT_GmImageAddressToBeRendered::instance
                                        = isMainTileUnk + 24 + GMFirstPictureIndex::instance[157];
                                } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                    DAT_GmImageAddressToBeRendered::instance
                                        = isMainTileUnk + 26 + GMFirstPictureIndex::instance[157];
                                } else if (currentBuildingType == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                    DAT_GmImageAddressToBeRendered::instance
                                        = isMainTileUnk + 28 + GMFirstPictureIndex::instance[157];
                                } else {
                                    DAT_GmImageAddressToBeRendered::instance
                                        = isMainTileUnk + 30 + GMFirstPictureIndex::instance[157];
                                }
                            } else if (valueUnk >= 0) {
                                DAT_GmImageAddressToBeRendered::instance = (INT_00ed314c::instance & 3)
                                    + GMFirstPictureIndex::instance[157] + ((indexUnk & 1) + valueUnk * 2) * 4;
                            }
                        } else {
                            if ((DAT_00ed3148::instance & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                                if ((DAT_00ed3148::instance & Map::LogicHelpers::L_STAIRS) != 0) {
                                    DAT_00ed3148::instance &= Map::LogicHelpers::L_SEA;
                                    if ((DAT_GmImageAddressToBeRendered::instance
                                            == GMFirstPictureIndex::instance[12] + 134U)
                                        || (DAT_GmImageAddressToBeRendered::instance
                                            == GMFirstPictureIndex::instance[12] + 136U)) {
                                        DAT_GmImageAddressToBeRendered::instance
                                            = GMFirstPictureIndex::instance[157] + 42;
                                    } else {
                                        DAT_GmImageAddressToBeRendered::instance
                                            = GMFirstPictureIndex::instance[157] + 40;
                                    }
                                } else {
                                    if ((DAT_00ed3148::instance & Map::LogicHelpers::L_CRENEL) != 0) {
                                        DAT_00ed3148::instance &= Map::LogicHelpers::L_SEA;
                                        DAT_GmImageAddressToBeRendered::instance
                                            = (INT_00ed314c::instance & 3) + 36 + GMFirstPictureIndex::instance[157];
                                    }
                                }
                            } else {
                                if ((char)DAT_00ed3148::instance < '\0') {
                                    valueUnk = DAT_TileMapState::instance.OrganismLayer[_yOffset_01];
                                    if (valueUnk >= 2000) {
                                        valueUnk -= 2000;
                                        if (DAT_LandscapeState::instance.rocks[valueUnk].size > 1) {
                                            scratchUnk = MACRO_CALL_MEMBER(
                                                OpenSHC::Map::LandscapeState_Func::getRandomRockImageOffset,
                                                DAT_LandscapeState::ptr)(
                                                ((byte)DAT_TileMapState::instance.RandomLayer[_yOffset_01] & 3) + 1);
                                            DAT_GmImageAddressToBeRendered::instance = scratchUnk - 1
                                                + GMFirstPictureIndex::instance
                                                    [DAT_LandscapeState::instance.rocks[valueUnk].unknownGMID];
                                        }
                                    }
                                }
                            }
                        }
                        DAT_RenderMap_YOffset::instance = 8;
                    }
                    if (indexUnk != 0) {
                        if (renderPass < boundUnk - 42 && innerColumn && 4 < columnUnk) {
                            DAT_BuildingsState::instance.buildings[indexUnk].surfaceAreaUnk++;
                        }
                        pixelColour = *this->viewportState.ptrColor;
                        *this->viewportState.ptrColor = COL_MAGENTA::instance.shortValue;
                        if ((DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance].direction != 0)
                            && (innerColumn)) {
                            valueUnk = (int)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                           .tileOffset;
                            /*
                              renders building sprite ontop of tilemap
                             */

                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                  renderFunctionResponsibleForManyGameObjects,
                                DAT_TextureRenderCoreObject::ptr)(
                                (char)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                        .horizontalOffsetImage
                                    + DAT_RenderMap_DrawSomeX::instance,
                                ((INT_00ed3154::instance - DAT_RenderMap_YOffset::instance) - valueUnk)
                                    + DAT_RenderMap_DrawSomeY::instance,
                                (int)((char)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                        .buildingWidth),
                                valueUnk + 7,
                                (ushort*)((int)(

                                    (DAT_GMImageOffsets::instance[DAT_GmImageAddressToBeRendered::instance] + 512
                                        + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData))));
                        }
                        if ((!_flatView)
                            || (DAT_MapRenderDefinedData::instance.BuildingRenderSomeTypeArray
                                    [(short)DAT_BuildingsState::instance.buildings[indexUnk].buildingType]
                                < 0)) {
                            if (DAT_BuildingsState::instance.buildings[indexUnk].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                                && DAT_TileMapState::instance.refreshRelatedOne != 0
                                && _yOffset_01
                                    == this->translationMatrix[(short)DAT_BuildingsState::instance.buildings[indexUnk].y
                                               + 2]
                                            .addXgetTile
                                        + 2 + (int)(short)DAT_BuildingsState::instance.buildings[indexUnk].x) {
                                MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderBuildingAnimation,
                                    this)(indexUnk, DAT_RenderMap_DrawSomeX::instance + 16,
                                    INT_00ed3154::instance + 24 + DAT_RenderMap_DrawSomeY::instance,
                                    (undefined4)((int)(_yOffset_01)), 1);
                            }
                            miscDisplay = *miscDisplayTile;
                            if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_TILES) != 0) {
                                if (DAT_BuildingsState::instance.buildings[indexUnk].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE) {
                                    if (DAT_TileMapState::instance.refreshRelatedOne != 0) {
                                        if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_TILES)
                                            == Map::LogicHelpers::MD_BUILDING_TILES) {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::Rendering::ViewportRenderState_Func::renderBuildingAnimation,
                                                this)(indexUnk, DAT_RenderMap_DrawSomeX::instance + 16,
                                                INT_00ed3154::instance + 40 + DAT_RenderMap_DrawSomeY::instance,
                                                (undefined4)((int)(_yOffset_01)), 0);
                                        } else if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_SECOND_TILEUnk) != 0) {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::Rendering::ViewportRenderState_Func::renderGmOverlayBuilding,
                                                this)(indexUnk, DAT_RenderMap_DrawSomeX::instance,
                                                (INT_00ed3154::instance - DAT_RenderMap_YOffset::instance)
                                                    + DAT_RenderMap_DrawSomeY::instance,
                                                _yOffset_01);
                                        }
                                    }
                                } else {
                                    valueUnk = (INT_00ed3154::instance - DAT_RenderMap_YOffset::instance)
                                        + DAT_RenderMap_DrawSomeY::instance;
                                    if ((miscDisplay & Map::LogicHelpers::MD_BUILDING_SECOND_TILEUnk) != 0) {
                                        MACRO_CALL_MEMBER(
                                            OpenSHC::Rendering::ViewportRenderState_Func::renderGmOverlayBuilding,
                                            this)(indexUnk, DAT_RenderMap_DrawSomeX::instance, valueUnk, _yOffset_01);
                                    } else {
                                        MACRO_CALL_MEMBER(
                                            OpenSHC::Rendering::ViewportRenderState_Func::renderGmOverlayBuilding2,
                                            this)(indexUnk, DAT_RenderMap_DrawSomeX::instance, valueUnk, _yOffset_01);
                                    }
                                }
                            }
                        }
                        if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA::instance.shortValue) {
                            this->viewportState.mouseRayBuildingID = indexUnk;
                            this->viewportState.mouseRayUnitID = 0;
                        } else {
                            *this->viewportState.ptrColor = pixelColour;
                        }
                    }
                    if ((DAT_00ed3148::instance & Map::LogicHelpers::L_PLAIN2_AND_PITCH) != 0
                        && (*miscDisplayTile & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState::instance.cursorOverlayAnimationFrame,
                            DAT_RenderMap_DrawSomeX::instance - 35,
                            (INT_00ed3154::instance - DAT_RenderMap_YOffset::instance) - 74
                                + DAT_RenderMap_DrawSomeY::instance,
                            OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState::instance.cursorOverlayAnimationFrame + 16, 0);
                        *miscDisplayTile &= ~Map::LogicHelpers::MD_RUBBLE_INNERUnk;
                    }
                    valueUnk = DAT_RenderMap_YOffset::instance;
                    if (idUnk != 0) {
                        if ((DAT_TileMapState::instance.refreshRelatedOne != 0) && (!_flatView)) {
                            if ((DAT_TileMapState::instance.LogicLayer[_yOffset_01]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                scratchUnk = MACRO_CALL_MEMBER(
                                    OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                                    DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer[_yOffset_01]);
                                valueUnk += scratchUnk;
                            } else {
                                if ((DAT_TileMapState::instance.LogicLayer[_yOffset_01]
                                        & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    if (DAT_TileMapState::instance.BuildingLayer[_yOffset_01] == 0) {
                                        valueUnk = DAT_RenderMap_YOffset::instance + 4;
                                    } else if (DAT_BuildingsState::instance
                                                   .buildings[DAT_TileMapState::instance.BuildingLayer[_yOffset_01]]
                                                   .buildingType
                                        == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                        valueUnk = DAT_RenderMap_YOffset::instance + 6;
                                    } else {
                                        valueUnk = DAT_RenderMap_YOffset::instance + 20;
                                    }
                                }
                            }
                        }
                        do {
                            indexUnk = this->floatersArray[idUnk].variation;
                            if ((indexUnk & 1) != 0) {
                                scratchUnk = valueUnk;
                                if ((indexUnk & 8) != 0 && DAT_TileMapState::instance.refreshRelatedOne != 0
                                    && !_flatView
                                    && (scratchUnk
                                        = MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTotalHeightAt,
                                            DAT_TileMapState::ptr)(_yOffset_01, 0),
                                        scratchUnk < 0)) {
                                    scratchUnk = -1 - scratchUnk;
                                }
                                if ((*miscDisplayTile & 0x10) != 0) {
                                    MACRO_CALL_MEMBER(
                                        OpenSHC::Rendering::ViewportRenderState_Func::scheduleUnitForBatchedRendering,
                                        this)(0, this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                        (this->floatersArray[idUnk].originY - scratchUnk)
                                            + DAT_RenderMap_DrawSomeY::instance,
                                        (undefined4)(this->floatersArray[idUnk].imageID),
                                        (undefined4)(this->floatersArray[idUnk].variation),
                                        (undefined4)((int)(this->floatersArray[idUnk].gmID)), 0);
                                } else {
                                    indexUnk = this->floatersArray[idUnk].variation;
                                    if ((indexUnk & 4) != 0) {
                                        DAT_RenderedUnitOwner::instance = (indexUnk & 0x10) != 0
                                            ? 0
                                            : DAT_GameSynchronyState::instance.currentPlayerSlotID;
                                        DAT_CurrentlyRenderedSpriteID::instance = this->floatersArray[idUnk].gmID;
                                        indexUnk = this->floatersArray[idUnk].variation;
                                    }
                                    if ((indexUnk & 0x20) != 0) {
                                        imageIndexUnk = this->floatersArray[idUnk].imageID;
                                        floaterGmID = (GmID)this->floatersArray[idUnk].gmID;
                                        MACRO_CALL_MEMBER(
                                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                                            DAT_TextureRenderCoreObject::ptr)((GmID)floaterGmID, imageIndexUnk,
                                            this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                            (int)((this->floatersArray[idUnk].originY - scratchUnk)
                                                + DAT_RenderMap_DrawSomeY::instance),
                                            floaterGmID, ((int)indexUnk >> 0x10) + imageIndexUnk, 0);
                                    } else {
                                        if ((indexUnk & 0xffff0000) != 0) {
                                            MACRO_CALL_MEMBER(
                                                OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                                                DAT_TextureRenderCoreObject::ptr)((GmID)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                                (int)((this->floatersArray[idUnk].originY - scratchUnk)
                                                    + DAT_RenderMap_DrawSomeY::instance),
                                                (int)indexUnk >> 0x10);
                                        } else {
                                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                                DAT_TextureRenderCoreObject::ptr)((eGM)this->floatersArray[idUnk].gmID,
                                                this->floatersArray[idUnk].imageID,
                                                this->floatersArray[idUnk].originX + DAT_RenderMap_DrawSomeX::instance,
                                                (int)((this->floatersArray[idUnk].originY - scratchUnk)
                                                    + DAT_RenderMap_DrawSomeY::instance));
                                        }
                                    }
                                }
                            }
                            idUnk = this->floatersArray[idUnk].nextFloaterID;
                        } while (idUnk != 0);
                    }
                    DAT_TileMapState::instance.ConstructionGFXLayer[_yOffset_01] = 0;
                    *miscDisplayTile &= ~Map::LogicHelpers::MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                DAT_RenderMap_DrawSomeX::instance += 32;
            }
            if (layerTileIndex == _viewportHeight) {
                _vpWidthPlus1_1 = _viewportHeight;
                alphaUnk = 200;
                DAT_RenderMap_DrawSomeX::instance = this->viewportState.unknownScreenXRelated + 16;
            } else {
                _vpWidthPlus1_1 = _viewportHeight + 1;
                alphaUnk = 201;
                DAT_RenderMap_DrawSomeX::instance = this->viewportState.unknownScreenXRelated;
            }
            if ((!_flatView) && (zoomColumnUnk = _zoomOffset, _zoomOffset < _vpWidthPlus1_1)) {
                screenTileRow = this->screenPointToTileNumber + _zoomOffset + rowStartTileUnk;
                do {
                    columnUnk = *screenTileRow;
                    DAT_GmImageAddressToBeRendered::instance
                        = (uint)DAT_TileMapState::instance.AlphaGFXLayer[columnUnk];
                    if (DAT_GmImageAddressToBeRendered::instance != 0
                        && (DAT_TileMapState::instance.MiscDisplayLayer[columnUnk] & Map::LogicHelpers::MD_SEA_EDGES)
                            == 0) {
                        if ((zoomColumnUnk < 2) || (zoomColumnUnk >= _vpWidthPlus1_1 - 2)) {
                            innerColumn = FALSE;
                        } else {
                            innerColumn = TRUE;
                        }
                        DAT_00ed3148::instance = DAT_TileMapState::instance.LogicLayer[columnUnk];
                        if ((DAT_00ed3148::instance & Map::LogicHelpers::L_BUILDING) != 0) {
                            drawPosField = &DAT_BuildingsState::instance
                                                .buildings[DAT_TileMapState::instance.BuildingLayer[columnUnk]]
                                                .tickRelatedVisuallyActiveIndicator;
                            activeIndicator = *drawPosField;
                            if (0 < activeIndicator && activeIndicator < 5 && innerColumn) {
                                DAT_RenderMap_RowsLeft::instance
                                    = (uint)DAT_TileMapState::instance.ShowHiLayer[columnUnk];
                                DAT_RenderMap_YOffset::instance
                                    = DAT_TileMapState::instance
                                          .heightBasedScreenYOffset[DAT_TileMapState::instance.HeightLayer[columnUnk]];
                                MACRO_CALL(OpenSHC::Rendering_Func::ApplyBlending)((activeIndicator << 5) / 5);
                                if (DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance].direction
                                    != 0) {
                                    columnUnk = (int)DAT_GMImageHeaders::instance
                                                    .imh[DAT_GmImageAddressToBeRendered::instance]
                                                    .tileOffset;
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::
                                                          renderInterfaceOrBuildingOccupationArea,
                                        DAT_TextureRenderCoreObject::ptr)(
                                        (char)DAT_GMImageHeaders::instance.imh[DAT_GmImageAddressToBeRendered::instance]
                                                .horizontalOffsetImage
                                            + DAT_RenderMap_DrawSomeX::instance,
                                        (DAT_RenderMap_DrawSomeY::instance - DAT_RenderMap_YOffset::instance)
                                            - columnUnk,
                                        (int)((char)DAT_GMImageHeaders::instance
                                                .imh[DAT_GmImageAddressToBeRendered::instance]
                                                .buildingWidth),
                                        columnUnk + 7,
                                        (ushort*)((int)(

                                            (DAT_GMImageOffsets::instance[DAT_GmImageAddressToBeRendered::instance]
                                                + 512
                                                + (int)DAT_TextureRenderCoreObject::instance.gmProcessedImageData))),
                                        (int)((*drawPosField << 5) / 5));
                                }
                            }
                        }
                    }
                    screenTileRow++;
                    DAT_RenderMap_DrawSomeX::instance += 32;
                    zoomColumnUnk++;
                } while (zoomColumnUnk < _vpWidthPlus1_1);
            }
            rowStartTileUnk += alphaUnk;
            DAT_RenderMap_DrawSomeY::instance += 8;
            renderPass++;
        }
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderUnits, this)();
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderUnits, this)();
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderUnits, this)();
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderUnits, this)();
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::renderUnits, this)();
        if ((DAT_TileMapState::instance.mapSize == 160)
            && (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_1024x768)) {
            if (this->viewportState.isZoomedOutUnk != 0) {
                if ((DAT_GameCore::instance.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER)
                    || (DAT_GameCore::instance.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
                    DAT_PencilRenderCore::instance.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(0, 716, 4056, 716, 26);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(0, 717, 4056, 717, 20);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(0, 718, 4056, 718, 14);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(0, 719, 4056, 719, 8);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawColorBox,
                        DAT_PencilRenderCore::ptr)(0, 720, 4056, 2033, (ushort)(COL_BLACK::instance.shortValue));
                    DAT_PencilRenderCore::instance.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                }
                goto zoomedOutCheck;
            }
        // the zoomed-in branch joins the mouse tile lookup, as in the original
        mouseTile:
            columnUnk = this->viewportState.currentCameraOffsetX + DAT_MouseState::instance.screenSpaceX;
            boundUnk = this->viewportState.currentCameraOffsetY + DAT_MouseState::instance.screenSpaceY;
            _viewportHeight = boundUnk;
            viewportWidth = columnUnk;
        } else {
        // the earlier branch enters this else, as in the original
        zoomedOutCheck:
            if (this->viewportState.isZoomedOutUnk == 0)
                goto mouseTile;
            boundUnk = this->viewportState.currentCameraOffsetY + DAT_MouseState::instance.screenSpaceY;
            columnUnk = this->viewportState.currentCameraOffsetX + DAT_MouseState::instance.screenSpaceX;
            _viewportHeight = this->viewportState.currentCameraOffsetY + DAT_MouseState::instance.screenSpaceY * 2;
            viewportWidth = this->viewportState.currentCameraOffsetX + 160 + DAT_MouseState::instance.screenSpaceX * 2;
        }
        if (this->viewportState.field_0x0 != 0) {
            if (DAT_MouseState::instance.field_0x1dc < 1001) {
                if (DAT_MouseState::instance.field_0x1dc != 1000) {
                    switch (DAT_MouseState::instance.field_0x1dc) {
                    case 1:
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_CURSORS, 81,
                            viewportWidth
                                - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[107].originX,
                            (_viewportHeight
                                - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[107].originY)
                                + 45);
                        break;
                    case 3:
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)((GmID)DAT_TileMapState::instance.cursorOverlayGmID,
                            (int)(DAT_TileMapState::instance.cursorOverlayImageBase + 16
                                + DAT_TileMapState::instance.cursorOverlayAnimationFrame),
                            viewportWidth
                                - DAT_TextureRenderCoreObject::instance
                                    .gmFileHeaderColorpaletteArray[DAT_TileMapState::instance.cursorOverlayGmID]
                                    .originX,
                            _viewportHeight
                                - DAT_TextureRenderCoreObject::instance
                                    .gmFileHeaderColorpaletteArray[DAT_TileMapState::instance.cursorOverlayGmID]
                                    .originY,
                            21);
                    case 2:
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((eGM)DAT_TileMapState::instance.cursorOverlayGmID,
                            (int)(DAT_TileMapState::instance.cursorOverlayImageBase
                                + DAT_TileMapState::instance.cursorOverlayAnimationFrame),
                            viewportWidth
                                - DAT_TextureRenderCoreObject::instance
                                    .gmFileHeaderColorpaletteArray[DAT_TileMapState::instance.cursorOverlayGmID]
                                    .originX,
                            _viewportHeight
                                - DAT_TextureRenderCoreObject::instance
                                    .gmFileHeaderColorpaletteArray[DAT_TileMapState::instance.cursorOverlayGmID]
                                    .originY);
                        break;
                    case 4:
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((eGM)DAT_TileMapState::instance.cursorOverlayGmID,
                            (int)(DAT_TileMapState::instance.cursorOverlayImageBase), viewportWidth - 8,
                            _viewportHeight - 8);
                        break;
                    case 5:
                        boundUnk = (int)DAT_TileMapState::instance.flagAnimationFrame
                                % (int)DAT_TileMapState::instance.flagAnimationDivisor
                            + DAT_TileMapState::instance.cursorOverlayImageBase;
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                            DAT_TextureRenderCoreObject::ptr)((GmID)DAT_TileMapState::instance.cursorOverlayGmID,
                            boundUnk,
                            viewportWidth
                                - DAT_TextureRenderCoreObject::instance
                                    .gmFileHeaderColorpaletteArray[DAT_TileMapState::instance.cursorOverlayGmID]
                                    .originX,
                            _viewportHeight
                                - DAT_TextureRenderCoreObject::instance
                                    .gmFileHeaderColorpaletteArray[DAT_TileMapState::instance.cursorOverlayGmID]
                                    .originY,
                            (GmID)((int)(DAT_TileMapState::instance.cursorOverlayGmID)),
                            DAT_TileMapState::instance.flagAnimationDivisor + boundUnk, 0);
                    }
                    goto clearFloaters;
                }
                DAT_TextureRenderCoreObject::instance.isZoom2 = 0;
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 123, columnUnk + 28, boundUnk + 4);
                DAT_TextManagerObject::instance.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderInGameTextWithShadow,
                    DAT_TextManagerObject::ptr)("(", columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumber2, DAT_TextManagerObject::ptr)(
                        DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .startResources[4]
                            - DAT_TileMapState::instance.wallPlacementCost,
                        columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18,
                        TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumber2, DAT_TextManagerObject::ptr)(
                        DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .currentResources[4]
                            - DAT_TileMapState::instance.wallPlacementCost,
                        columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18,
                        TRUE, 0);
                }
            } else {
                if (DAT_MouseState::instance.field_0x1dc != 1001)
                    goto clearFloaters;
                DAT_TextureRenderCoreObject::instance.isZoom2 = 0;
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 126, columnUnk + 28, boundUnk + 4);
                DAT_TextManagerObject::instance.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderInGameTextWithShadow,
                    DAT_TextManagerObject::ptr)("(", columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                _numberToDisplay
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .currentResources[2]
                    - DAT_TileMapState::instance.wallPlacementCost;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumber2, DAT_TextManagerObject::ptr)(
                    _numberToDisplay, columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            }
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                ")", columnUnk + 60, boundUnk + 7, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE,
                0);
            DAT_TextManagerObject::instance.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        }
    // the cursor cases share the floater clear-up, as in the original
    clearFloaters:
        DAT_MouseState::instance.field_0x1dc = -1;
        MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::clearAllFloatingLayerElements, this)();
        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::setMapSurfaceHeightRangeUnk,
            DAT_TextureRenderCoreObject::ptr)();
        DAT_TextureRenderCoreObject::instance.isZoom2 = 0;
        DAT_TileMapState::instance.field_0x5549b8 = 0;
    }

}
}
