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
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/IO/Graphics/GmIDInt.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/EntityTypeShort.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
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
#include "OpenSHC/string-macros.hpp"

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
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"
#include "OpenSHC/Globals/INT_00ed314c.hpp"
#include "OpenSHC/Globals/INT_00ed3154.hpp"
#include "OpenSHC/Globals/INT_00ed315c.hpp"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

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

    // Match-driven: with a constant of this file the operands of the hit point bars' additions keep the original's
    // order (they turn around with the literal itself, and with a pointer of string-literals.hpp). The compiler keeps
    // the unused constant; it goes where _bad_alloc_Message does (pch.h) and moves nothing.
    __declspec(allocate(UNUSED_CONSTANTS_SECTION)) static char const* const braceClose = S_BRACE_CLOSE_005A2778;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E9080
    // FUNCTION: STRONGHOLDCRUSADER 0x004E8CF0
    void ViewportRenderState::renderMap()
    {

        // screenPointToTileNumber has 8 empty entries, then one table per map orientation
#ifdef OPENSHC_EXTREME
        // Crusader Extreme numbers the viewport height before the zoom offset, so it reloads the two in the other order
        // at the head of the row loop (0x004E93F0)
        int _viewportHeight = 0;
#endif
        int rowStartTile = 8;
        int _displayLayerLogicalValue = 0;
        int renderPass = 0;
        int viewHeight = 600;
        BOOLEnum _flatView = FALSE;
        int entitiesDrawn = 0;
        int _zoomOffset = 0;
        int pixelColour = 0;
        int surfaceTop = 0;
        if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
            viewHeight = 768;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
            viewHeight = 1024;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
            viewHeight = 1200;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
            viewHeight = 720;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
            viewHeight = 900;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
            viewHeight = 1080;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
            viewHeight = 1200;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
            viewHeight = 1440;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
            viewHeight = 1600;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
            viewHeight = 768;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
            viewHeight = 1050;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
            viewHeight = 900;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
            viewHeight = 768;
        } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
            viewHeight = 600;
        }
        this->updateWaterAnimationFrames();
        this->assignRandomTiles();
        if ((DAT_TileMapState.flatViewToggleValue1 != 0) && (DAT_TileMapState.flatViewToggleValue2 != 0)) {
            _flatView = TRUE;
        }
        if (this->viewportState.isZoomedOut != 0) {
            _zoomOffset = 4;
        }
#ifdef OPENSHC_EXTREME
        _viewportHeight = this->viewportState.viewportHeight;
#else
        int _viewportHeight = this->viewportState.viewportHeight;
#endif
        this->viewportState.rowStartDrawX = _zoomOffset * 32 + 70;
        int rowCount = this->viewportState.viewportWidth + 42;
        int rowWidth = _viewportHeight + 1;
        DAT_RenderMap_DrawSomeY = 8;
        if (DAT_TileMapState.mapOrientation == Map::Enums::MO_NORTH) {
            rowStartTile = 8;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_WEST) {
            rowStartTile = 80408;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_SOUTH) {
            rowStartTile = 160808;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_EAST) {
            rowStartTile = 241208;
        }
        if (this->viewportState.field_0x94 != 0) {
            if (this->viewportState.isZoomedOut == 0) {
                surfaceTop = 64;
                renderPass = 8;
            } else {
                surfaceTop = 128;
                renderPass = 16;
            }
            DAT_RenderMap_DrawSomeY = surfaceTop + 8;
        }
        uint layerTileIndex;
        // the row starts two columns left of the view; + 2 below is the tile in the view's top left corner
        rowStartTile
            += this->viewportState.viewportX / 32 + (this->viewportState.viewportY + surfaceTop) / 16 * 401 - 2;
        this->resetBatchedRender();
        int _tile = this->screenPointToTileNumber[rowStartTile + 2];
        int tileIndex = this->tileTranslationMatrix_YComponent[_tile];
        int offsetX = this->viewportState.centerTileOffsetX;
        _tile -= this->translationMatrix[tileIndex].addXgetTile;
        int offsetY = this->viewportState.centerTileOffsetY;
        if (DAT_TileMapState.mapOrientation == Map::Enums::MO_WEST) {
            int const swapOffset = -offsetY;
            offsetY = offsetX;
            offsetX = swapOffset;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_SOUTH) {
            offsetY = -offsetY;
            offsetX = -offsetX;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_EAST) {
            int const swapOffset = offsetY;
            offsetX = -offsetX;
            offsetY = offsetX;
            offsetX = swapOffset;
        }
        this->viewportState.tileCenterX = offsetY + _tile;
        this->viewportState.tileCenterY = offsetX + tileIndex;
        DAT_TextureRenderCoreObject.isZoom2 = this->viewportState.isZoomedOut;
        // the original loads the menu view (and the tab for the build menu and the editor's landscaping menu) here
        // and uses it for nothing: both arms of the test are the same and MSVC merges them after register allocation
        int menuView = DAT_GameCore.currentMenuViewType;
        if (menuView == UI::Enums::MVT_BUILD_MENU || menuView == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
            menuView = DAT_GameCore.activeMenuTab.tabType;
        }
        if (menuView == 0) {
            if (this->viewportState.isZoomedOut == 0) {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    surfaceTop, DAT_WindowAndDirectDraw.resolutionY + 24);
            } else {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    surfaceTop, DAT_WindowAndDirectDraw.resolutionY * 2 + 32);
            }
        } else {
            if (this->viewportState.isZoomedOut == 0) {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    surfaceTop, DAT_WindowAndDirectDraw.resolutionY + 24);
            } else {
                DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                    surfaceTop, DAT_WindowAndDirectDraw.resolutionY * 2 + 32);
            }
        }
        this->viewportState.ptrColor = DAT_WindowAndDirectDraw.surfacePointer_mapGame;
        this->viewportState.ptrColor += this->viewportState.currentCameraOffsetX + DAT_MouseState.screenSpaceX;
        this->viewportState.ptrColor += (this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY) * 4056;
        this->viewportState.mouseRayBuildingID = 0;
        this->viewportState.mouseRayUnitID = 0;
        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        for (int unit = 1; unit < DAT_UnitsState.maxUnitCount; ++unit) {
            if (DAT_UnitsState.units[unit].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE) {
                DAT_UnitsState.units[unit].drawX = 0;
                DAT_UnitsState.units[unit].drawY = 0;
                DAT_UnitsState.units[unit].drawWidth = 0;
                DAT_UnitsState.units[unit].drawHeight1 = 0;
            }
        }
        for (int building = 1; building < DAT_BuildingsState.maxBuildingsCount; ++building) {
            DAT_BuildingsState.buildings[building].visibleTileCount = 0;
        }
        for (int row = renderPass; row < rowCount; ++row) {
            this->renderUnits();
            if (!(row < rowCount - 42)
                && (DAT_TileMapState.LogicLayer[this->screenPointToTileNumber[_zoomOffset + rowStartTile + 8]]
                       & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                    != 0) {
                break;
            }
            if (rowWidth == _viewportHeight + 1) {
                rowWidth = _viewportHeight;
                int const rowX = this->viewportState.rowStartDrawX + 16;
                DAT_RenderMap_DrawSomeX = rowX;
            } else {
                rowWidth = _viewportHeight + 1;
                int const rowX = this->viewportState.rowStartDrawX;
                DAT_RenderMap_DrawSomeX = rowX;
            }
            BOOLEnum innerColumn;
            int column;
            for (column = _zoomOffset; column < rowWidth; ++column) {
                layerTileIndex = this->screenPointToTileNumber[column + rowStartTile];
                DAT_00ed3148 = DAT_TileMapState.LogicLayer[layerTileIndex];
                if ((DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) != 0) {
                    DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[38] + 320;
                    DAT_RenderMap_YOffset = 0;
                    OpenSHC::Rendering::RenderTerrainTilesCenterPiece();
                } else {
                    // draw every tile
                    int const tileImage = DAT_TileMapState.GfxLayer[layerTileIndex];
                    DAT_GmImageAddressToBeRendered = tileImage;
                    innerColumn = column >= 2 && column < rowWidth - 2;
                    int const displayLayer = this->DAT_MapEditorDisplayLayer;
                    if (displayLayer != 0) {
                        if (displayLayer == 1) {
                            _displayLayerLogicalValue
                                = (uint)(short)DAT_TileMapState.PathConnectionLayer[layerTileIndex];
                        } else if (displayLayer == 2) {
                            _displayLayerLogicalValue = (uint)(char)DAT_TileMapState.PathLinkageLayer[layerTileIndex];
                        }
                        if (_displayLayerLogicalValue != 0) {
                            if (displayLayer == 2) {
                                _displayLayerLogicalValue = 255 - (_displayLayerLogicalValue & 0xff);
                                if (DAT_TileMapState.mapOrientation == Map::Enums::MO_EAST) {
                                    _displayLayerLogicalValue = DAT_DirectionAlgorithmState.rotateByteLeft(
                                        (byte)_displayLayerLogicalValue, 6);
                                } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_SOUTH) {
                                    _displayLayerLogicalValue = DAT_DirectionAlgorithmState.rotateByteLeft(
                                        (byte)_displayLayerLogicalValue, 4);
                                } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_WEST) {
                                    _displayLayerLogicalValue = DAT_DirectionAlgorithmState.rotateByteLeft(
                                        (byte)_displayLayerLogicalValue, 2);
                                }
                                if ((int)_displayLayerLogicalValue >= 256) {
                                    _displayLayerLogicalValue -= 256;
                                }
                                DAT_GmImageAddressToBeRendered
                                    = GMFirstPictureIndex[38] + 64 + _displayLayerLogicalValue;
                            } else {
                                _displayLayerLogicalValue &= 0x3f;
                                int const layerImage = GMFirstPictureIndex[38] + _displayLayerLogicalValue;
                                DAT_GmImageAddressToBeRendered = layerImage;
                            }
                        }
                    }
                    uint entityID = DAT_TileMapState.EntityLayer[layerTileIndex];
                    int organismID;
                    uint tileBuildingID;
                    int whiteCapImage;
                    // own block: the original reuses the pointer's stack slot further down
                    {
                        short* const organism = &DAT_TileMapState.OrganismLayer[layerTileIndex];
                        // dead address-taking: the original keeps this pointer in a stack slot
                        if (false) {
                            void keepInMemory(short* const*);
                            keepInMemory(&organism);
                        }
                        int heightIndex;
                        organismID = *organism;
                        whiteCapImage = 0;
                        INT_00ed3154 = 0;
                        if ((DAT_00ed3148
                                & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE
                                    | Map::LogicHelpers::L_RIVER | Map::LogicHelpers::L_MARSH
                                    | Map::LogicHelpers::L_OIL))
                            != 0) {
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_SEA) != 0) {
                                int seaRandom = (int)(short)DAT_TileMapState.RandomLayer[layerTileIndex];
                                int const waveStep = seaRandom & 0xf;
                                INT_00ed314c = waveStep;
                                int const waveSpread = seaRandom & 0x7f;
                                INT_00ed315c = waveSpread;
                                // Match-driven: both tests have identical arms, which MSVC merges after register
                                // allocation (no code is left). Read here first, the tile offset gets its compiler
                                // temporary early, so the three pictures below subtract the ground offset first.
                                if (DAT_TileMapState.ShowHiLayer[layerTileIndex]
                                        + (DAT_TileMapState.WallGFXLayer[layerTileIndex] >> 10)
                                        + DAT_TileMapState.WallGFXLayer[layerTileIndex]
                                    != 0) {
                                    DAT_RenderMap_YOffset = 0;
                                } else {
                                    DAT_RenderMap_YOffset = 0;
                                }
                                if (DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset + 7 == 0) {
                                    DAT_RenderMap_RowsLeft = 8;
                                } else {
                                    DAT_RenderMap_RowsLeft = 8;
                                }
                                if ((DAT_TileMapState.Logic2Layer[layerTileIndex] & Map::LogicHelpers::L2_PLATEAU_HIGH)
                                    != 0) {
                                    INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                            != 0
                                        ? 90
                                        : 0;
                                    int const waveStep = (seaRandom & 0xf) + this->animationFrame16;
                                    INT_00ed314c = waveStep;
                                    if (INT_00ed314c >= 16) {
                                        INT_00ed314c -= 16;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = DAT_TileMapState.GfxLayer[layerTileIndex] + INT_00ed314c;
                                } else {
                                    ushort const seaDisplay = DAT_TileMapState.MiscDisplayLayer[layerTileIndex];
                                    if ((seaDisplay & Map::LogicHelpers::MD_SEA_UNNAMED_0x80) != 0) {
                                        DAT_GmImageAddressToBeRendered = DAT_TileMapState.GfxLayer[layerTileIndex]
                                            + DAT_MapRenderDefinedData
                                                  .waveFrameOffsets[(this->animationFrame36 + INT_00ed314c / 2) % 12];
                                    } else if ((seaDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                        if (DAT_TileMapState.GfxLayer[layerTileIndex]
                                            == GMFirstPictureIndex[166] + 1500) {
                                            int const waveFrame = (this->animationFrame36 + INT_00ed315c) % 32;
                                            if (waveFrame < 18) {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_TileMapState.GfxLayer[layerTileIndex] + waveFrame % 6;
                                            } else {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_MapRenderDefinedData.waveFrameOffsets[waveFrame % 12] + 1488
                                                    + GMFirstPictureIndex[166];
                                            }
                                        } else if (DAT_TileMapState.GfxLayer[layerTileIndex]
                                            == GMFirstPictureIndex[166] + 1506) {
                                            int const waveFrame = (this->animationFrame36 + INT_00ed315c) % 32;
                                            if (waveFrame < 18) {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_TileMapState.GfxLayer[layerTileIndex] + waveFrame % 12;
                                            } else {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_MapRenderDefinedData.waveFrameOffsets[waveFrame % 12] + 1488
                                                    + GMFirstPictureIndex[166];
                                            }
                                        } else if (DAT_TileMapState.GfxLayer[layerTileIndex]
                                            == GMFirstPictureIndex[166] + 1518) {
                                            int const waveFrame = (this->animationFrame36 + INT_00ed315c) % 32;
                                            if (waveFrame < 18) {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_TileMapState.GfxLayer[layerTileIndex] + waveFrame % 18;
                                            } else {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_MapRenderDefinedData.waveFrameOffsets[waveFrame % 12] + 1488
                                                    + GMFirstPictureIndex[166];
                                            }
                                        }
                                    } else {
                                        if ((seaDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                            DAT_GmImageAddressToBeRendered = DAT_TileMapState.GfxLayer[layerTileIndex]
                                                + DAT_MapRenderDefinedData.seaShoreFrameOffsets[this->animationFrame32]
                                                    * 34;
                                        } else {
                                            if ((seaDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) == 0) {
                                                INT_00ed314c &= 7;
                                                for (int cap = 0;
                                                    cap < countof(this->landscapeAnimationRandomTileArray); ++cap) {
                                                    if (layerTileIndex
                                                        == this->landscapeAnimationRandomTileArray[cap]) {
                                                        whiteCapImage = this->landscapeSeaWhiteCapsAnimationFrames[cap]
                                                            + 1 + (INT_00ed314c & 3) * 8;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                DAT_SFXState.notifyAmbientSoundEvent(2);
                            } else if ((DAT_00ed3148 & Map::LogicHelpers::L_RIVER) != 0) {
                                DAT_RenderMap_YOffset
                                    = DAT_TileMapState
                                          .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                                int const rowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                                DAT_RenderMap_RowsLeft = rowsLeft;
                                if ((DAT_TileMapState.Logic2Layer[layerTileIndex]
                                        & (Map::LogicHelpers::L2_THICK_SCRUB | Map::LogicHelpers::L2_STONES_OR_DUNES
                                            | Map::LogicHelpers::L2_PLATEAU_HIGH))
                                    != 0) {
                                    INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                            != 0
                                        ? 90
                                        : 0;
                                    INT_00ed314c
                                        = DAT_TileMapState.WallGFXLayer[layerTileIndex] + this->animationFrame16;
                                    DAT_GmImageAddressToBeRendered
                                        = INT_00ed314c % 16 + DAT_TileMapState.GfxLayer[layerTileIndex];
                                } else if ((DAT_TileMapState.Logic2Layer[layerTileIndex]
                                               & (Map::LogicHelpers::L2_MOAT_UNDUG
                                                   | Map::LogicHelpers::L2_PLATEAU_MEDIUM))
                                    != 0) {
                                    INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                            != 0
                                        ? 90
                                        : 0;
                                    INT_00ed314c
                                        = DAT_TileMapState.WallGFXLayer[layerTileIndex] + this->animationFrame16 / 2;
                                    DAT_GmImageAddressToBeRendered
                                        = INT_00ed314c % 8 + DAT_TileMapState.GfxLayer[layerTileIndex];
                                } else if ((DAT_TileMapState.Logic2Layer[layerTileIndex]
                                               & Map::LogicHelpers::L2_OASIS_GRASS)
                                    != 0) {
                                    INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                            != 0
                                        ? 90
                                        : 0;
                                    INT_00ed314c
                                        = DAT_TileMapState.WallGFXLayer[layerTileIndex] + this->animationFrame16;
                                    DAT_GmImageAddressToBeRendered
                                        = INT_00ed314c % 16 + DAT_TileMapState.GfxLayer[layerTileIndex];
                                } else if ((DAT_TileMapState.Logic2Layer[layerTileIndex] & Map::LogicHelpers::L2_BEACH)
                                    != 0) {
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
                            } else if (DAT_00ed3148
                                == (Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE | Map::LogicHelpers::L_MARSH
                                    | Map::LogicHelpers::L_OIL)) {
                                DAT_RenderMap_YOffset
                                    = DAT_TileMapState
                                          .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                                int const rowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                                DAT_RenderMap_RowsLeft = rowsLeft;
                                int const lowBits = (byte)DAT_TileMapState.RandomLayer[layerTileIndex] & 7;
                                if (this->slowAnimationTicked != 0) {
                                    DAT_TileMapState.WallGFXLayer[layerTileIndex]++;
                                }
                                int const wallImage = (uint)DAT_TileMapState.WallGFXLayer[layerTileIndex];
                                INT_00ed314c = wallImage;
                                if (lowBits == 0) {
                                    if (INT_00ed314c >= 511) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsA[INT_00ed314c]
                                        + DAT_TileMapState.GfxLayer[layerTileIndex];
                                } else if (lowBits == 1) {
                                    if (INT_00ed314c >= 511) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsB[INT_00ed314c]
                                        + DAT_TileMapState.GfxLayer[layerTileIndex];
                                } else if (lowBits != 4 && lowBits != 5) {
                                    if (INT_00ed314c >= 127) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsC[INT_00ed314c]
                                        + DAT_TileMapState.GfxLayer[layerTileIndex];
                                } else {
                                    if (INT_00ed314c >= 255) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsC[INT_00ed314c]
                                        + DAT_TileMapState.GfxLayer[layerTileIndex];
                                }
                            } else {
                                goto plainTile;
                            }
                        } else {
                            // also reached from the terrain chain above
                        plainTile:
                            heightIndex = (uint)DAT_TileMapState.HeightLayer[layerTileIndex];
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0
                                && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES)
                                    != 0) {
                                heightIndex -= 8;
                            }
                            DAT_RenderMap_YOffset = DAT_TileMapState.heightBasedScreenYOffset[heightIndex];
                            if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                    & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                    != 0
                                && !DAT_TileMapState.disableElevationRendering) {
                                INT_00ed3154 = 90;
                            } else {
                                INT_00ed3154 = 0;
                            }
                            int const rowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                            DAT_RenderMap_RowsLeft = rowsLeft;
                        }
                        tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                        if (_flatView) {
                            // Match-driven: the height store in both arms is merged back behind the editor test
                            if (this->DAT_MapEditorDisplayLayer != 0) {
                                DAT_RenderMap_YOffset = 8;
                                DAT_RenderMap_RowsLeft = 0;
                                INT_00ed3154 = 0;
                            } else {
                                DAT_RenderMap_YOffset = 8;
                                DAT_RenderMap_RowsLeft = 0;
                                INT_00ed3154 = 0;
                                INT_00ed314c = (uint)DAT_TileMapState.RandomLayer[layerTileIndex] & 0xf;
                                if (tileBuildingID != 0 && (DAT_00ed3148 & Map::LogicHelpers::L_MOAT) == 0) {
                                    int flatType
                                        = DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray
                                              [(short)DAT_BuildingsState.buildings[tileBuildingID].buildingType];
                                    if (flatType == 3) {
                                        BOOLEnum isMainTile = FALSE;
                                        if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                & Map::LogicHelpers::MD_BUILDING_MAIN_TILE)
                                            != 0) {
                                            isMainTile = TRUE;
                                        }
                                        int const flatImages = GMFirstPictureIndex[157];
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                            DAT_GmImageAddressToBeRendered = flatImages + 24 + isMainTile;
                                        } else if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                            DAT_GmImageAddressToBeRendered = flatImages + 26 + isMainTile;
                                        } else if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                            DAT_GmImageAddressToBeRendered = flatImages + 28 + isMainTile;
                                        } else {
                                            DAT_GmImageAddressToBeRendered = flatImages + 30 + isMainTile;
                                        }
                                    } else if (flatType >= 0) {
                                        DAT_GmImageAddressToBeRendered = (INT_00ed314c & 3) + GMFirstPictureIndex[157]
                                            + ((tileBuildingID & 1) + flatType * 2) * 4;
                                    }
                                } else {
                                    if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                                        int const flatImages = GMFirstPictureIndex[157];
                                        if ((DAT_00ed3148 & Map::LogicHelpers::L_STAIRS) != 0) {
                                            DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                            if ((DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 134U)
                                                || (DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 136U)) {
                                                DAT_GmImageAddressToBeRendered = flatImages + 42;
                                            } else {
                                                DAT_GmImageAddressToBeRendered = flatImages + 40;
                                            }
                                        } else {
                                            if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0) {
                                                DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                                if (DAT_TileMapState.DamageLayer[layerTileIndex] != 0) {
                                                    DAT_GmImageAddressToBeRendered
                                                        = (INT_00ed314c & 1) + 44 + flatImages;
                                                } else {
                                                    DAT_GmImageAddressToBeRendered
                                                        = (INT_00ed314c & 3) + 36 + flatImages;
                                                }
                                            } else {
                                                if (DAT_TileMapState.DamageLayer[layerTileIndex] != 0) {
                                                    DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                                    DAT_GmImageAddressToBeRendered
                                                        = (INT_00ed314c & 1) + 44 + flatImages;
                                                }
                                            }
                                        }
                                    } else {
                                        if ((DAT_00ed3148 & Map::LogicHelpers::L_ROCKY) != 0) {
                                            int rockID = *organism;
                                            int const randomValue = DAT_TileMapState.RandomLayer[layerTileIndex];
                                            if (rockID >= 2000) {
                                                rockID -= 2000;
                                                if (DAT_LandscapeState.rocks[rockID].size > 1) {
                                                    DAT_GmImageAddressToBeRendered
                                                        = DAT_LandscapeState.getRandomRockImageOffset(
                                                              (randomValue & 3) + 1)
                                                        - 1
                                                        + GMFirstPictureIndex[DAT_LandscapeState.rocks[rockID]
                                                                .rockGmID];
                                                }
                                            } else {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_LandscapeState.getRandomRockImageOffset((randomValue & 3) + 1)
                                                    - 1 + GMFirstPictureIndex[56];
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    BOOLEnum previewOnGround = FALSE;
                    BOOLEnum previewOnWall = FALSE;
                    DAT_RenderMap_ImageID = (uint)DAT_TileMapState.ConstructionGFXLayer[layerTileIndex];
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
                            previewOnGround = TRUE;
                            previewOnWall = TRUE;
                        }
                    } else {
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                            && DAT_TileMapState.showMoatOverlay != 0) {
                            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                                DAT_RenderMap_ImageID = 57;
                                previewOnWall = TRUE;
                                previewOnGround = TRUE;
                            } else {
                                int const moatID = DAT_TileMapState.returnOwnedMoatAtTile(layerTileIndex);
                                if (DAT_GameState.mapAndTime.playerTeams[DAT_TileMapState.moats[moatID].owner]
                                    == DAT_GameState.mapAndTime
                                        .playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                                    DAT_RenderMap_ImageID = 57;
                                    previewOnWall = TRUE;
                                    previewOnGround = TRUE;
                                }
                            }
                        }
                    }
                    int unitID = (short)DAT_TileMapState.UnitLayer[layerTileIndex];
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
                    if (DAT_RenderMap_RowsLeft != 255 && innerColumn) {
                        OpenSHC::Rendering::RenderTerrainTilesCenterPiece();
                        if (previewOnGround) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_FLOATS,
                                DAT_RenderMap_ImageID, DAT_RenderMap_DrawSomeX,
                                (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY, 24);
                        }
                    }
                    if (DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0 && tileBuildingID == 0
                        && innerColumn && !previewOnGround) {
                        // draws the part of the tile's picture that stands above the ground (tiles without a building)
                        DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                            (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].horizontalOffsetImage
                                + DAT_RenderMap_DrawSomeX,
                            ((INT_00ed3154 - DAT_RenderMap_YOffset)
                                - DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset)
                                + DAT_RenderMap_DrawSomeY,
                            (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].buildingWidth,
                            DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset + 7,
                            (ushort*)(DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered] + 512
                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                    }
                    if (whiteCapImage != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_WHITECAPS, whiteCapImage,
                            (DAT_RenderMap_DrawSomeX
                                - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[173].originX)
                                + 15,
                            (DAT_RenderMap_DrawSomeY
                                - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[173].originY)
                                + 7);
                    }
                    if (tileBuildingID != 0) {
                        if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                            this->viewportState.mouseRayBuildingID = tileBuildingID;
                            this->viewportState.mouseRayUnitID = 0;
                        } else {
                            *this->viewportState.ptrColor = pixelColour;
                        }
                    }
                    if ((DAT_00ed3148 & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_CRENEL)) == 0
                        && tileBuildingID == 0) {
                        int const edgeDisplay
                            = DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES;
                        if (edgeDisplay != 0
                            && (DAT_RenderMap_ImageID == 0
                                || ((DAT_00ed3148 & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                                    && DAT_TileMapState.showMoatOverlay != 0))
                            && (DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0
                            && !_flatView) {
                            int const wallHeight = DAT_TileMapState.WallGFXLayer[layerTileIndex];
                            int const edgeLift = wallHeight - DAT_TileMapState.heightBasedScreenYOffset[wallHeight];
                            DAT_GmImageAddressToBeRendered = DAT_TileMapState.AlphaGFXLayer[layerTileIndex];
                            if ((edgeDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                    DAT_GmImageAddressToBeRendered, DAT_RenderMap_DrawSomeX,
                                    edgeLift - wallHeight + INT_00ed3154 + DAT_RenderMap_DrawSomeY + 7);
                            } else if ((edgeDisplay & Map::LogicHelpers::MD_SEA_UNNAMED_0x80) != 0) {
                                int const cliffImage = GMFirstPictureIndex[54] + DAT_GmImageAddressToBeRendered - 1;
                                // renders wall connections
                                DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                                    DAT_RenderMap_DrawSomeX,
                                    edgeLift - wallHeight - DAT_GMImageHeaders.imh[cliffImage].height + INT_00ed3154
                                        + DAT_RenderMap_DrawSomeY + 98,
                                    DAT_GMImageHeaders.imh[cliffImage].width,
                                    DAT_GMImageHeaders.imh[cliffImage].height - edgeLift,
                                    (ushort*)(DAT_GMImageOffsets[cliffImage]
                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                            } else if ((edgeDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                    DAT_GmImageAddressToBeRendered, DAT_RenderMap_DrawSomeX + 16,
                                    edgeLift - wallHeight + INT_00ed3154 + DAT_RenderMap_DrawSomeY);
                            } else if ((edgeDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) != 0) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                    DAT_GmImageAddressToBeRendered, DAT_RenderMap_DrawSomeX,
                                    edgeLift - wallHeight + INT_00ed3154 + DAT_RenderMap_DrawSomeY - 1);
                            }
                        }
                    }
                    uint floaterID = (uint)DAT_TileMapState.FloatingLayer[layerTileIndex];
                    if (floaterID != 0) {
                        int floaterYOffset = DAT_RenderMap_YOffset;
                        if (DAT_TileMapState.isViewFullyRaised != 0 && !_flatView) {
                            if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                floaterYOffset += DAT_BuildingsState.getBuildingHeightForBuildingID(tileBuildingID);
                            } else {
                                if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    if ((tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex]) != 0) {
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                            floaterYOffset += 6;
                                        } else {
                                            floaterYOffset += 20;
                                        }
                                    } else {
                                        floaterYOffset += 4;
                                    }
                                }
                            }
                        }
                        do {
                            uint floaterFlags = this->floatersArray[floaterID].variation;
                            if ((floaterFlags & 2) != 0) {
                                if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                        & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                    != 0) {
                                    this->scheduleUnitForBatchedRendering(0,
                                        this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                        (this->floatersArray[floaterID].originY - floaterYOffset)
                                            + DAT_RenderMap_DrawSomeY,
                                        this->floatersArray[floaterID].imageID, floaterFlags,
                                        this->floatersArray[floaterID].gmID, 0);
                                } else {
                                    if ((floaterFlags & 4) != 0) {
                                        DAT_RenderedUnitOwner = (floaterFlags & 0x10) != 0
                                            ? 0
                                            : DAT_GameSynchronyState.currentPlayerSlotID;
                                        DAT_CurrentlyRenderedSpriteID = this->floatersArray[floaterID].gmID;
                                        uint const drawFlags = this->floatersArray[floaterID].variation;
                                        if ((drawFlags & 0x20) != 0) {
                                            int const imageID = this->floatersArray[floaterID].imageID;
                                            GmID const gmID = (GmID)this->floatersArray[floaterID].gmID;
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(gmID, imageID,
                                                this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID].originY - floaterYOffset)
                                                    + DAT_RenderMap_DrawSomeY,
                                                gmID, ((int)drawFlags >> 16) + imageID, 0);
                                        } else if ((drawFlags & 0xffff0000) != 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                (GmID)this->floatersArray[floaterID].gmID,
                                                this->floatersArray[floaterID].imageID,
                                                this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID].originY - floaterYOffset)
                                                    + DAT_RenderMap_DrawSomeY,
                                                (int)drawFlags >> 16);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGM(
                                                (eGM)this->floatersArray[floaterID].gmID,
                                                this->floatersArray[floaterID].imageID,
                                                this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID].originY - floaterYOffset)
                                                    + DAT_RenderMap_DrawSomeY);
                                        }
                                    } else {
                                        if ((floaterFlags & 0x20) != 0) {
                                            int const imageID = this->floatersArray[floaterID].imageID;
                                            GmID const gmID = (GmID)this->floatersArray[floaterID].gmID;
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(gmID, imageID,
                                                this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID].originY - floaterYOffset)
                                                    + DAT_RenderMap_DrawSomeY,
                                                gmID, ((int)floaterFlags >> 16) + imageID, 0);
                                        } else if ((floaterFlags & 0xffff0000) != 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                (GmID)this->floatersArray[floaterID].gmID,
                                                this->floatersArray[floaterID].imageID,
                                                this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID].originY - floaterYOffset)
                                                    + DAT_RenderMap_DrawSomeY,
                                                (int)floaterFlags >> 16);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGM(
                                                (eGM)this->floatersArray[floaterID].gmID,
                                                this->floatersArray[floaterID].imageID,
                                                this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID].originY - floaterYOffset)
                                                    + DAT_RenderMap_DrawSomeY);
                                        }
                                    }
                                }
                            }
                            floaterID = this->floatersArray[floaterID].nextFloaterID;
                        } while (floaterID != 0);
                    }
                    int crowStep = 0;
                    while (entityID != 0) {
                        crowStep++;
                        if (crowStep >= 10 || DAT_EntityState.entityArray[entityID].logicalState == 0)
                            break;
                        EntityTypeShort birdType;
                        if (DAT_EntityState.entityArray[entityID].graphicType2 != 0
                            && ((birdType = DAT_EntityState.entityArray[entityID].entityType,
                                    birdType == OpenSHC::Map::Entities::ET_CROW
                                        || (birdType == OpenSHC::Map::Entities::ET_SEAGULL))
                                || (birdType == OpenSHC::Map::Entities::ET_COW_FLYING))
                            && DAT_EntityState.entityArray[entityID].imageID != 0) {
                            DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_EntityState.entityArray[entityID].gmID;
                            int entityYOffset = DAT_RenderMap_YOffset;
                            DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                            if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                entityYOffset += DAT_BuildingsState.getBuildingHeightForBuildingID(tileBuildingID);
                            } else {
                                if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                                    if (tileBuildingID != 0) {
                                        entityYOffset += 20;
                                    } else {
                                        entityYOffset += 4;
                                    }
                                }
                            }
                            int const originX = DAT_EntityState.entityArray[entityID].originX;
                            int const originY = DAT_EntityState.entityArray[entityID].originY;
                            this->scheduleUnitForBatchedRendering(-1,
                                (DAT_EntityState.entityArray[entityID].x1 - originX) + DAT_RenderMap_DrawSomeX,
                                ((DAT_EntityState.entityArray[entityID].y1 - originY) - entityYOffset)
                                    + DAT_RenderMap_DrawSomeY,
                                DAT_EntityState.entityArray[entityID].imageID, 20, 0, 0);
                        }
                        if ((entityID == DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID)
                            || (entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID,
                                DAT_GameSynchronyState.syncStatus != 0))
                            break;
                    }
                    entityID = DAT_TileMapState.EntityLayer[layerTileIndex];
                    if (tileBuildingID != 0
                        && DAT_BuildingsState.buildings[tileBuildingID].buildingType
                            == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                        && !_flatView && DAT_TileMapState.isViewFullyRaised != 0
                        && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_BUILDING_TILES)
                            == Map::LogicHelpers::MD_BUILDING_MAIN_TILE) {
                        this->renderBuildingStatusIconsAndCracks(tileBuildingID, DAT_RenderMap_DrawSomeX,
                            INT_00ed3154 + DAT_RenderMap_DrawSomeY, layerTileIndex);
                    }
                    // ------ BEGIN RENDER UNITS ------
                    if (unitID != 0) {
                        DAT_UnitsState.triggerDesyncIfTileUnitLinkageInvalid(layerTileIndex);
                        // Match-driven: the loop is entered at its test, so the unit ID stays live around the loop and
                        // the next ID is loaded into edx (a while loop copies the test to the front).
                        goto checkUnit;
                        do {
                            {
                                if (DAT_UnitsState.units[unitID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE)
                                    break;
                                int fadeStrength = 0;
                                DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_UnitsState.units[unitID].spriteID;
                                UnitStateShort currentUnitState;
                                if ((DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                    && (DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]
                                        != DAT_GameState.mapAndTime
                                            .playerTeams[DAT_GameSynchronyState.currentPlayerSlotID])) {
                                    if (DAT_UnitsState.units[unitID].assassinNearestEnemyMicroDistance <= 160
                                        || (currentUnitState = DAT_UnitsState.units[unitID].state.generic,
                                            currentUnitState == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                                                || (currentUnitState
                                                    == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL))) {
                                        if (120 < DAT_UnitsState.units[unitID].assassinNearestEnemyMicroDistance
                                            && (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                                                || (DAT_UnitsState.units[unitID].idleCounterUnk <= 2400))) {
                                            fadeStrength = 16;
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
                                    int imageIndex = DAT_UnitsState.units[unitID].gfxNumber - 1
                                        + GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                    int unitYOffset;
                                    if (!DAT_TileMapState.isViewFullyRaised) {
                                        unitYOffset = DAT_RenderMap_YOffset;
                                    } else if (_flatView) {
                                        unitYOffset = DAT_RenderMap_YOffset
                                            - (DAT_UnitsState.units[unitID].buildingHeight
                                                - (char)DAT_UnitsState.units[unitID].negativeHeight);
                                    } else {
                                        unitYOffset = DAT_UnitsState.units[unitID].terrainOrClimbHeight
                                            + DAT_UnitsState.units[unitID].loweredViewHeightOffset;
                                    }
                                    short const positionX = DAT_UnitsState.units[unitID].orientationRelatedPositionX;
                                    DAT_UnitsState.units[unitID].ropeDrawX = positionX - 6 + DAT_RenderMap_DrawSomeX;
                                    DAT_UnitsState.units[unitID].drawX = DAT_UnitsState.units[unitID].climbDrawXOffset
                                        - DAT_UnitsState.units[unitID].spriteOriginX + DAT_RenderMap_DrawSomeX
                                        + positionX;
                                    DAT_UnitsState.units[unitID].ropeDrawY
                                        = (DAT_UnitsState.units[unitID].orientationRelatedPositionY - unitYOffset) - 12
                                        + DAT_RenderMap_DrawSomeY;
                                    DAT_UnitsState.units[unitID].drawY
                                        = DAT_UnitsState.units[unitID].offsetGraphicsHeight
                                        - DAT_UnitsState.units[unitID].buildingHeight - unitYOffset
                                        - DAT_UnitsState.units[unitID].spriteOriginY + DAT_RenderMap_DrawSomeY
                                        + (short)(char)DAT_UnitsState.units[unitID].negativeHeight
                                        + DAT_UnitsState.units[unitID].orientationRelatedPositionY;
                                    DAT_UnitsState.units[unitID].drawWidth = DAT_GMImageHeaders.imh[imageIndex].width;
                                    if (DAT_UnitsState.units[unitID].negativeHeight != 0) {
                                        DAT_UnitsState.units[unitID].drawHeight1
                                            = DAT_UnitsState.units[unitID].spriteOriginY
                                            - (short)(char)DAT_UnitsState.units[unitID].negativeHeight + 8;
                                    } else {
                                        DAT_UnitsState.units[unitID].drawHeight1
                                            = DAT_GMImageHeaders.imh[imageIndex].height;
                                    }
                                    if (DAT_UnitsState.units[unitID].vanish != 0) {
                                        if (DAT_UnitsState.units[unitID].vanish != 1) {
                                            if (fadeStrength == 0) {
                                                DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1,
                                                    (byte*)(DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                                            } else {
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1,
                                                    (byte*)(DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                    fadeStrength);
                                            }
                                            int unitVanish = DAT_UnitsState.units[unitID].vanish;
                                            if (1 < unitVanish) {
                                                DAT_UnitsState.units[unitID].vanish = unitVanish - 1;
                                            }
                                        }
                                    } else {
                                        int const batchMode = DAT_UnitsState.units[unitID].renderBatchMode;
                                        if (batchMode == 1) {
                                            this->scheduleUnitForBatchedRendering(unitID,
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                                1);
                                        } else if (batchMode == 2) {
                                            this->scheduleUnitForBatchedRendering(unitID,
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                                0);
                                        } else if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                                != 0
                                            && DAT_UnitsState.units[unitID].renderBatchMode != -1) {
                                            this->scheduleUnitForBatchedRendering(unitID,
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                                0);
                                        } else if ((DAT_00ed3148 & Map::LogicHelpers::L_BUILDING) != 0) {
                                            if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                                == OpenSHC::Map::Buildings::BT_TOWER2) {
                                                if (DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected
                                                        == 2
                                                    || DAT_UnitsState.units[unitID]
                                                            .facingDirectionMapOrientationCorrected
                                                        == 6) {
                                                    int imageA;
                                                    if ((DAT_UnitsState.units[unitID].unitType
                                                            == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                                        && (imageA = DAT_UnitsState.units[unitID].imageID2,
                                                            imageA != 0)) {
                                                        imageA = imageA - 1
                                                            + GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                                        int const offsetA = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                            ? 0
                                                            : DAT_UnitsState.units[unitID].gfxYOffset;
                                                        int fadeA = (32 - fadeStrength) / 3;
                                                        DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                            DAT_UnitsState.units[unitID].drawX,
                                                            DAT_UnitsState.units[unitID].gfxYOffset
                                                                + DAT_UnitsState.units[unitID].drawY,
                                                            DAT_UnitsState.units[unitID].drawWidth,
                                                            DAT_UnitsState.units[unitID].drawHeight1 - offsetA,
                                                            (byte*)(DAT_GMImageOffsets[imageA]
                                                                + (int)
                                                                    DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                            (16 - fadeA) * 2);
                                                        if (DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID
                                                            != 0) {
                                                            int const trailImage
                                                                = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID] - 1
                                                                + DAT_UnitsState.units[unitID]
                                                                      .imageID2YOffset_OR_trailImageID;
                                                            int const offA = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                                ? 0
                                                                : DAT_UnitsState.units[unitID].gfxYOffset;
                                                            DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                                DAT_UnitsState.units[unitID].drawX,
                                                                DAT_UnitsState.units[unitID].gfxYOffset
                                                                    + DAT_UnitsState.units[unitID].drawY,
                                                                DAT_UnitsState.units[unitID].drawWidth,
                                                                DAT_UnitsState.units[unitID].drawHeight1 - offA,
                                                                (byte*)(DAT_GMImageOffsets[trailImage]
                                                                    + (int)DAT_TextureRenderCoreObject
                                                                        .gmProcessedImageData),
                                                                32 - fadeA);
                                                        }
                                                    }
                                                    pixelColour = *this->viewportState.ptrColor;
                                                    *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                                                    if (fadeStrength == 0) {
                                                        int const offC = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                            ? 0
                                                            : DAT_UnitsState.units[unitID].gfxYOffset;
                                                        DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                            DAT_UnitsState.units[unitID].drawX,
                                                            DAT_UnitsState.units[unitID].gfxYOffset
                                                                + DAT_UnitsState.units[unitID].drawY,
                                                            DAT_UnitsState.units[unitID].drawWidth,
                                                            DAT_UnitsState.units[unitID].drawHeight1 - offC,
                                                            (byte*)(DAT_GMImageOffsets[imageIndex]
                                                                + (int)
                                                                    DAT_TextureRenderCoreObject.gmProcessedImageData));
                                                    } else {
                                                        int const offB = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                            ? 0
                                                            : DAT_UnitsState.units[unitID].gfxYOffset;
                                                        DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                            DAT_UnitsState.units[unitID].drawX,
                                                            DAT_UnitsState.units[unitID].gfxYOffset
                                                                + DAT_UnitsState.units[unitID].drawY,
                                                            DAT_UnitsState.units[unitID].drawWidth,
                                                            DAT_UnitsState.units[unitID].drawHeight1 - offB,
                                                            (byte*)(DAT_GMImageOffsets[imageIndex]
                                                                + (int)
                                                                    DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                            fadeStrength);
                                                    }
                                                    if (DAT_UnitsState.units[unitID].graphicSize != 4
                                                        && DAT_UnitsState.units[unitID].graphicSize >= 2) {
                                                        DAT_CurrentlyRenderedSpriteID
                                                            = (GmIDInt)DAT_UnitsState.units[unitID].overlaySpriteID;
                                                        DAT_RenderedUnitOwner
                                                            = (uint)DAT_UnitsState.units[unitID].displayColorPlayerID;
                                                        if (0 < DAT_UnitsState.units[unitID].overlayImageID) {
                                                            int const offF
                                                                = DAT_UnitsState.units[unitID].overlayImageYOffset < 0
                                                                ? 0
                                                                : DAT_UnitsState.units[unitID].overlayImageYOffset;
                                                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                                DAT_UnitsState.units[unitID].drawX,
                                                                DAT_UnitsState.units[unitID].overlayImageYOffset
                                                                    + DAT_UnitsState.units[unitID].drawY,
                                                                DAT_UnitsState.units[unitID].drawWidth,
                                                                DAT_UnitsState.units[unitID].drawHeight1 - offF,
                                                                (byte*)(DAT_GMImageOffsets
                                                                            [GMFirstPictureIndex
                                                                                    [DAT_CurrentlyRenderedSpriteID]
                                                                                + DAT_UnitsState.units[unitID]
                                                                                    .overlayImageID
                                                                                - 1]
                                                                    + (int)DAT_TextureRenderCoreObject
                                                                        .gmProcessedImageData));
                                                        }
                                                    }
                                                    if (DAT_UnitsState.units[unitID].graphicSize >= 3) {
                                                        if (0 < DAT_UnitsState.units[unitID].imageID2) {
                                                            int offG;
                                                            if (DAT_UnitsState.units[unitID]
                                                                    .imageID2YOffset_OR_trailImageID
                                                                < 0) {
                                                                offG = 0;
                                                            } else {
                                                                offG = DAT_UnitsState.units[unitID]
                                                                           .imageID2YOffset_OR_trailImageID;
                                                            }
                                                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                                DAT_UnitsState.units[unitID].drawX,
                                                                DAT_UnitsState.units[unitID]
                                                                        .imageID2YOffset_OR_trailImageID
                                                                    + DAT_UnitsState.units[unitID].drawY,
                                                                DAT_UnitsState.units[unitID].drawWidth,
                                                                DAT_UnitsState.units[unitID].drawHeight1 - offG,
                                                                (byte*)(DAT_GMImageOffsets
                                                                            [GMFirstPictureIndex
                                                                                    [DAT_CurrentlyRenderedSpriteID]
                                                                                + DAT_UnitsState.units[unitID].imageID2
                                                                                - 1]
                                                                    + (int)DAT_TextureRenderCoreObject
                                                                        .gmProcessedImageData));
                                                        }
                                                        if (DAT_GameSynchronyState.currentGameMode
                                                            != OpenSHC::Game::GM_SOLITARY) {
                                                            int flagY;
                                                            int flagX;
                                                            if ((DAT_UnitsState.units[unitID].unitType
                                                                    == OpenSHC::Map::Units::UT_S_TOWER)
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
                                                                if ((DAT_UnitsState.units[unitID].unitType
                                                                        != OpenSHC::Map::Units::UT_S_BATTERINGRAM)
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
                                                            DAT_CurrentlyRenderedSpriteID
                                                                = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                                                            DAT_RenderedUnitOwner
                                                                = (uint)DAT_UnitsState.units[unitID].owner;
                                                            int const animationTick
                                                                = (DAT_UnitsState.units[unitID].fixedRng
                                                                      + DAT_GameState.mapAndTime.totalGameTicks)
                                                                % 64;
                                                            DAT_TextureRenderCoreObject.renderGM(
                                                                OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                                                                animationTick / 2 + 1, flagX, flagY);
                                                        }
                                                    }
                                                // the sprite path above joins the colour-key test, as in the original
                                                checkMagentaKey:
                                                    if (*this->viewportState.ptrColor
                                                        != (ushort)COL_MAGENTA.shortValue) {
                                                        this->viewportState.mouseRayUnitID = unitID;
                                                        this->viewportState.mouseRayBuildingID = 0;
                                                    } else {
                                                        *this->viewportState.ptrColor = pixelColour;
                                                    }
                                                } else {
                                                    this->scheduleUnitForBatchedRendering(unitID,
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1,
                                                        DAT_GMImageOffsets[imageIndex]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                                        1);
                                                }
                                            } else {
                                                this->scheduleUnitForBatchedRendering(unitID,
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1,
                                                    DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                                    1);
                                            }
                                        } else {
                                            int imageD;
                                            if ((DAT_UnitsState.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                                && (imageD = DAT_UnitsState.units[unitID].imageID2, imageD != 0)) {
                                                imageD
                                                    = imageD - 1 + GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                                uint towerOffset;
                                                if (DAT_UnitsState.units[unitID].gfxYOffset < 0) {
                                                    towerOffset = 0;
                                                } else {
                                                    towerOffset = (uint)DAT_UnitsState.units[unitID].gfxYOffset;
                                                }
                                                int fadeB = (32 - fadeStrength) / 3;
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].gfxYOffset
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - towerOffset,
                                                    (byte*)(DAT_GMImageOffsets[imageD]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                    (16 - fadeB) * 2);
                                                if (DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID != 0) {
                                                    int const trailImage
                                                        = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID] - 1
                                                        + DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID;
                                                    int const offD = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                        ? 0
                                                        : DAT_UnitsState.units[unitID].gfxYOffset;
                                                    DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        DAT_UnitsState.units[unitID].gfxYOffset
                                                            + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offD,
                                                        (byte*)(DAT_GMImageOffsets[trailImage]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                        32 - fadeB);
                                                }
                                            }
                                            pixelColour = *this->viewportState.ptrColor;
                                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                                            if (DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown != 0) {
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1,
                                                    (byte*)(DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                    (char)DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown);
                                                if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                                                    this->viewportState.mouseRayUnitID = unitID;
                                                    this->viewportState.mouseRayBuildingID = 0;
                                                } else {
                                                    *this->viewportState.ptrColor = pixelColour;
                                                }
                                            } else {
                                                if (DAT_UnitsState.units[unitID].graphicSize == 4) {
                                                    this->renderAssassinClimbingOverlay(unitID);
                                                }
                                                int const offE = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                    ? 0
                                                    : DAT_UnitsState.units[unitID].gfxYOffset;
                                                DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].gfxYOffset
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - offE,
                                                    (byte*)(DAT_GMImageOffsets[imageIndex]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                                                if (DAT_UnitsState.units[unitID].graphicSize != 4
                                                    && DAT_UnitsState.units[unitID].graphicSize >= 2) {
                                                    DAT_CurrentlyRenderedSpriteID
                                                        = (GmIDInt)DAT_UnitsState.units[unitID].overlaySpriteID;
                                                    DAT_RenderedUnitOwner
                                                        = (uint)DAT_UnitsState.units[unitID].displayColorPlayerID;
                                                    if (0 < DAT_UnitsState.units[unitID].overlayImageID) {
                                                        int const offH
                                                            = DAT_UnitsState.units[unitID].overlayImageYOffset < 0
                                                            ? 0
                                                            : DAT_UnitsState.units[unitID].overlayImageYOffset;
                                                        DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                            DAT_UnitsState.units[unitID].drawX,
                                                            DAT_UnitsState.units[unitID].overlayImageYOffset
                                                                + DAT_UnitsState.units[unitID].drawY,
                                                            DAT_UnitsState.units[unitID].drawWidth,
                                                            DAT_UnitsState.units[unitID].drawHeight1 - offH,
                                                            (byte*)(DAT_GMImageOffsets
                                                                        [GMFirstPictureIndex
                                                                                [DAT_CurrentlyRenderedSpriteID]
                                                                            + DAT_UnitsState.units[unitID]
                                                                                .overlayImageID
                                                                            - 1]
                                                                + (int)
                                                                    DAT_TextureRenderCoreObject.gmProcessedImageData));
                                                    }
                                                }
                                                if (DAT_UnitsState.units[unitID].graphicSize >= 3) {
                                                    if (0 < DAT_UnitsState.units[unitID].imageID2) {
                                                        int offI;
                                                        if (DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID
                                                            < 0) {
                                                            offI = 0;
                                                        } else {
                                                            offI = DAT_UnitsState.units[unitID]
                                                                       .imageID2YOffset_OR_trailImageID;
                                                        }
                                                        DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                            DAT_UnitsState.units[unitID].drawX,
                                                            DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID
                                                                + DAT_UnitsState.units[unitID].drawY,
                                                            DAT_UnitsState.units[unitID].drawWidth,
                                                            DAT_UnitsState.units[unitID].drawHeight1 - offI,
                                                            (byte*)(DAT_GMImageOffsets
                                                                        [GMFirstPictureIndex
                                                                                [DAT_CurrentlyRenderedSpriteID]
                                                                            + DAT_UnitsState.units[unitID].imageID2 - 1]
                                                                + (int)
                                                                    DAT_TextureRenderCoreObject.gmProcessedImageData));
                                                    }
                                                    if (DAT_GameSynchronyState.currentGameMode
                                                        != OpenSHC::Game::GM_SOLITARY) {
                                                        int flagYB;
                                                        int flagXB;
                                                        if ((DAT_UnitsState.units[unitID].unitType
                                                                == OpenSHC::Map::Units::UT_S_TOWER)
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
                                                            if ((DAT_UnitsState.units[unitID].unitType
                                                                    != OpenSHC::Map::Units::UT_S_BATTERINGRAM)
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
                                                        DAT_CurrentlyRenderedSpriteID
                                                            = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                                                        DAT_RenderedUnitOwner
                                                            = (uint)DAT_UnitsState.units[unitID].owner;
                                                        int const animationTick
                                                            = (DAT_UnitsState.units[unitID].fixedRng
                                                                  + DAT_GameState.mapAndTime.totalGameTicks)
                                                            % 64;
                                                        DAT_TextureRenderCoreObject.renderGM(
                                                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                                                            animationTick / 2 + 1, flagXB, flagYB);
                                                    }
                                                }
                                            // the second sprite path joins this colour-key test, as in the original
                                            checkMagentaKeyAgain:
                                                if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                                                    this->viewportState.mouseRayUnitID = unitID;
                                                    this->viewportState.mouseRayBuildingID = 0;
                                                } else {
                                                    *this->viewportState.ptrColor = pixelColour;
                                                }
                                            }
                                            if (DAT_UnitsState.units[unitID].isSelected != 0
                                                && DAT_UnitsState.units[unitID].usingTeleport == 0
                                                && DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown == 0) {
                                                int selectX = (DAT_UnitsState.units[unitID].drawWidth - 22) / 2;
                                                int const playerID = DAT_UnitsState.units[unitID].owner;
                                                if (DAT_UnitsState.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_LORD) {
                                                    if (DAT_UnitsState.units[unitID].maxHealthRatingLord == 0) {
                                                        DAT_TextureRenderCoreObject.renderGM(
                                                            OpenSHC::DE::SHCDE::GM_FLOATS,
                                                            DAT_UnitsState.units[unitID].healthbar + 17,
                                                            DAT_UnitsState.units[unitID].drawX + selectX,
                                                            DAT_UnitsState.units[unitID].hitboxYOffset - 6
                                                                + DAT_UnitsState.units[unitID].drawY);
                                                    } else {
                                                        DAT_TextureRenderCoreObject.renderGM(
                                                            OpenSHC::DE::SHCDE::GM_FLOATS,
                                                            DAT_UnitsState.units[unitID].healthbar + 228
                                                                + DAT_UnitsState.units[unitID].maxHealthRatingLord * 11,
                                                            DAT_UnitsState.units[unitID].drawX + selectX,
                                                            DAT_UnitsState.units[unitID].hitboxYOffset - 8
                                                                + DAT_UnitsState.units[unitID].drawY);
                                                    }
                                                } else {
                                                    int const fear
                                                        = DAT_GameState.playerDataArray[playerID].fearFactorLevel;
                                                    if (fear != 0) {
                                                        int fearImage;
                                                        if (fear > 0) {
                                                            fearImage = fear * 11 + 118;
                                                        } else {
                                                            fearImage = 173 - fear * 11;
                                                        }
                                                        DAT_TextureRenderCoreObject.renderGM(
                                                            OpenSHC::DE::SHCDE::GM_FLOATS,
                                                            DAT_UnitsState.units[unitID].healthbar + fearImage,
                                                            DAT_UnitsState.units[unitID].drawX + selectX,
                                                            DAT_UnitsState.units[unitID].hitboxYOffset - 8
                                                                + DAT_UnitsState.units[unitID].drawY);
                                                    } else {
                                                        DAT_TextureRenderCoreObject.renderGM(
                                                            OpenSHC::DE::SHCDE::GM_FLOATS,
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
                                                        || DAT_UnitsState.units[unitID].state.generic
                                                            == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                                                        || DAT_UnitsState.units[unitID].state.generic
                                                            == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL)) {
                                                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 447,
                                                        DAT_UnitsState.units[unitID].drawX + 2 + selectX,
                                                        DAT_UnitsState.units[unitID].hitboxYOffset - 27
                                                            + DAT_UnitsState.units[unitID].drawY,
                                                        16);
                                                }
                                            }
                                            short field6e;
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
                                                int offsetX = 0;
                                                int offsetY = 0;
                                                int const frame = DAT_TileMapState.cursorOverlayAnimationFrame;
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
                                                // Match-driven: two equal cases give the original's constant order.
                                                case OpenSHC::Map::Units::UT_S_BALLISTA:
                                                    offsetX = 19;
                                                    offsetY = 36;
                                                    break;
                                                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                                    offsetX = 19;
                                                    offsetY = 36;
                                                    break;
                                                }
                                                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                    OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 116,
                                                    DAT_UnitsState.units[unitID].drawX + offsetX,
                                                    (DAT_UnitsState.units[unitID].hitboxYOffset - offsetY)
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                    DAT_TileMapState.cursorOverlayAnimationFrame + 132, 0);
                                                DAT_UnitsState.units[unitID].cursorOverlayType = 0;
                                                break;
                                            }
                                            case 3: {
                                                int offsetX = 0;
                                                int offsetY = 0;
                                                int const frame = DAT_TileMapState.cursorOverlayAnimationFrame;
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
                                                // Match-driven: two equal cases give the original's constant order.
                                                case OpenSHC::Map::Units::UT_S_BALLISTA:
                                                    offsetX = 19;
                                                    offsetY = 36;
                                                    break;
                                                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                                                    offsetX = 19;
                                                    offsetY = 36;
                                                    break;
                                                }
                                                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                    OpenSHC::IO::Graphics::GID_FLOATS_NEW, frame + 148,
                                                    DAT_UnitsState.units[unitID].drawX + offsetX,
                                                    (DAT_UnitsState.units[unitID].hitboxYOffset - offsetY)
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                                                    DAT_TileMapState.cursorOverlayAnimationFrame + 164, 0);
                                                DAT_UnitsState.units[unitID].cursorOverlayType = 0;
                                                break;
                                            }
                                            }
                                        }
                                    }
                                }
                            }
                            unitID = (int)(short)DAT_UnitsState.units[unitID].nextUnitOnTheSameTile;
                            if (DAT_GameSynchronyState.syncStatus != 0)
                                break;
                        checkUnit:;
                        } while (unitID > 0);
                    }
                    // ------ END RENDER UNITS ------
                    int entityStep = 0;

                    while (entityID != 0) {
                        if ((++entityStep >= 10) || (DAT_EntityState.entityArray[entityID].logicalState == 0))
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
                            }

                            DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                            int entityHeight = DAT_EntityState.entityArray[entityID].height;
                            BOOLEnum drawDirectly = FALSE;

                            switch (DAT_CurrentlyRenderedSpriteID) {
                            case OpenSHC::IO::Graphics::GID_ANIM_FLAGS:
                            case OpenSHC::IO::Graphics::GID_ANIM_CRUSADER_FLAG:
                                if (_flatView) {
                                    goto nextEntity;
                                }
                                // falls through
                            case OpenSHC::IO::Graphics::GID_BODY_INFO:
                                drawDirectly = TRUE;
                                // falls through
                            case OpenSHC::IO::Graphics::GID_BODY_FIRE:
                            case OpenSHC::IO::Graphics::GID_BODY_DISEASE:
                            case OpenSHC::IO::Graphics::GID_BLAST_3:
                            case OpenSHC::IO::Graphics::GID_BODY_FIRE_2:
                                // Match-driven: the unit ID test leaves no code (both arms are the same).
                                if (unitID == 0) {
                                    if (DAT_TileMapState.isViewFullyRaised == 0 || _flatView) {
                                        entityHeight = DAT_RenderMap_YOffset;
                                    }
                                } else {
                                    if (DAT_TileMapState.isViewFullyRaised == 0 || _flatView) {
                                        entityHeight = DAT_RenderMap_YOffset;
                                    }
                                }
                                break;
                            case OpenSHC::IO::Graphics::GID_BODY_BRAZIER:
                                entityHeight = DAT_RenderMap_YOffset - DAT_TileMapState.HeightLayer[layerTileIndex]
                                    + entityHeight + 4;
                                if (DAT_TileMapState.isViewFullyRaised == 0) {
                                    entityHeight = DAT_TileMapState.BuildingLayer[layerTileIndex] != 0
                                        ? DAT_RenderMap_YOffset + 20
                                        : DAT_RenderMap_YOffset;
                                } else if (_flatView) {
                                    entityHeight = DAT_RenderMap_YOffset;
                                } else if (DAT_TileMapState.BuildingLayer[layerTileIndex] != 0) {
                                    entityHeight -= 10;
                                }
                                drawDirectly = TRUE;
                                break;
                            case OpenSHC::IO::Graphics::GID_ANIM_HEADS:
                                entityHeight
                                    += DAT_RenderMap_YOffset - DAT_TileMapState.HeightLayer[layerTileIndex] + 7;
                                if ((DAT_TileMapState.LogicLayer[layerTileIndex] & Map::LogicHelpers::L_CRENEL_MERLON)
                                    != 0) {
                                    entityHeight += 18;
                                }
                                if (DAT_TileMapState.isViewFullyRaised == 0) {
                                    if (DAT_TileMapState.BuildingLayer[layerTileIndex] != 0) {
                                        entityHeight = DAT_RenderMap_YOffset + 20;
                                    } else {
                                        entityHeight = DAT_RenderMap_YOffset;
                                    }
                                    if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                            & Map::LogicHelpers::L_CRENEL_MERLON)
                                        != 0) {
                                        entityHeight += 18;
                                    }
                                } else if (_flatView) {
                                    goto nextEntity;
                                }
                                drawDirectly = TRUE;
                                break;
                            case OpenSHC::IO::Graphics::GID_BODY_MISSILE_COW:
                                if (DAT_EntityState.entityArray[entityID].impactCountdown_OR_burnCounter == 0)
                                    break;
                                if (DAT_TileMapState.isViewFullyRaised == 0 || _flatView) {
                                    entityHeight = DAT_RenderMap_YOffset;
                                }
                                break;
                            }

                            if (drawDirectly) {
                                if (DAT_EntityState.entityArray[entityID].overlayGmPictureIndex != 0
                                    && DAT_TextureRenderCoreObject.isZoom2 != 0) {
                                    entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                                    continue;
                                }
                                if (DAT_EntityState.entityArray[entityID].blendStrength < 0) {
                                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                        (GmID)DAT_CurrentlyRenderedSpriteID,
                                        DAT_EntityState.entityArray[entityID].graphicType2,
                                        (DAT_EntityState.entityArray[entityID].x1
                                            - DAT_EntityState.entityArray[entityID].originX)
                                            + DAT_RenderMap_DrawSomeX,
                                        ((DAT_EntityState.entityArray[entityID].y1
                                             - DAT_EntityState.entityArray[entityID].originY)
                                            - entityHeight)
                                            + DAT_RenderMap_DrawSomeY,
                                        (GmID)(DAT_CurrentlyRenderedSpriteID),
                                        DAT_EntityState.entityArray[entityID].imageID,
                                        -1 - DAT_EntityState.entityArray[entityID].blendStrength);
                                } else {
                                    if (DAT_EntityState.entityArray[entityID].blendStrength != 0) {
                                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                                            (GmID)DAT_CurrentlyRenderedSpriteID,
                                            DAT_EntityState.entityArray[entityID].graphicType2,
                                            (DAT_EntityState.entityArray[entityID].x1
                                                - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX,
                                            ((DAT_EntityState.entityArray[entityID].y1
                                                 - DAT_EntityState.entityArray[entityID].originY)
                                                - entityHeight)
                                                + DAT_RenderMap_DrawSomeY,
                                            DAT_EntityState.entityArray[entityID].blendStrength);
                                    } else {
                                        DAT_TextureRenderCoreObject.renderGM((eGM)DAT_CurrentlyRenderedSpriteID,
                                            DAT_EntityState.entityArray[entityID].graphicType2,
                                            (DAT_EntityState.entityArray[entityID].x1
                                                - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX,
                                            ((DAT_EntityState.entityArray[entityID].y1
                                                 - DAT_EntityState.entityArray[entityID].originY)
                                                - entityHeight)
                                                + DAT_RenderMap_DrawSomeY);
                                    }
                                }
                            } else {
                                this->scheduleUnitForBatchedRendering(-1,
                                    (DAT_EntityState.entityArray[entityID].x1
                                        - DAT_EntityState.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX,
                                    ((DAT_EntityState.entityArray[entityID].y1
                                         - DAT_EntityState.entityArray[entityID].originY)
                                        - entityHeight)
                                        + DAT_RenderMap_DrawSomeY,
                                    DAT_EntityState.entityArray[entityID].graphicType2,
                                    DAT_EntityState.entityArray[entityID].blendStrength,
                                    DAT_EntityState.entityArray[entityID].imageID, 0);
                            }
                        }

                    nextEntity:
                        int nextEntityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                        if (entityID == nextEntityID) {
                            break;
                        }
                        entityID = nextEntityID;
                        if (DAT_GameSynchronyState.syncStatus != 0) {
                            break;
                        }
                    }
                    entityID = (uint)(byte)DAT_TileMapState.EntityLayerLT25[layerTileIndex];
                    entityStep = 0;
                    if (entityID != 0) {
                        do {
                            entityStep++;
                            // Match-driven: the barriers in front of the breaks emit no code; they make the tree below
                            // read the ground offset from memory, as the original does.
                            if (entityStep >= 10) {
                                _ReadWriteBarrier();
                                break;
                            }
                            if (DAT_EntityState.entityArray[entityID].tile != layerTileIndex) {
                                DAT_TileMapState.EntityLayerLT25[layerTileIndex] = '\0';
                                _ReadWriteBarrier();
                                break;
                            }
                            if (DAT_EntityState.entityArray[entityID].logicalState == 0) {
                                _ReadWriteBarrier();
                                break;
                            }
                            if (DAT_EntityState.entityArray[entityID].graphicType2 != 0) {
                                DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_EntityState.entityArray[entityID].gmID;
                                DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                                int const heightAboveGround = DAT_EntityState.entityArray[entityID].height;
                                if ((DAT_EntityState.entityArray[entityID].overlayGmPictureIndex != 0)
                                    && (DAT_TextureRenderCoreObject.isZoom2 != 0)) {
                                    entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                                    continue;
                                }
                                if (DAT_EntityState.entityArray[entityID].blendStrength < 0) {
                                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                        (GmID)DAT_CurrentlyRenderedSpriteID,
                                        DAT_EntityState.entityArray[entityID].graphicType2,
                                        (DAT_EntityState.entityArray[entityID].x1
                                            - DAT_EntityState.entityArray[entityID].originX)
                                            + DAT_RenderMap_DrawSomeX,
                                        ((DAT_EntityState.entityArray[entityID].y1
                                             - DAT_EntityState.entityArray[entityID].originY)
                                            - heightAboveGround)
                                            + DAT_RenderMap_DrawSomeY,
                                        (GmID)(DAT_CurrentlyRenderedSpriteID),
                                        DAT_EntityState.entityArray[entityID].imageID,
                                        -1 - DAT_EntityState.entityArray[entityID].blendStrength);
                                } else {
                                    if (DAT_EntityState.entityArray[entityID].blendStrength != 0) {
                                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                                            (GmID)DAT_CurrentlyRenderedSpriteID,
                                            DAT_EntityState.entityArray[entityID].graphicType2,
                                            (DAT_EntityState.entityArray[entityID].x1
                                                - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX,
                                            ((DAT_EntityState.entityArray[entityID].y1
                                                 - DAT_EntityState.entityArray[entityID].originY)
                                                - heightAboveGround)
                                                + DAT_RenderMap_DrawSomeY,
                                            DAT_EntityState.entityArray[entityID].blendStrength);
                                    } else {
                                        DAT_TextureRenderCoreObject.renderGM((eGM)DAT_CurrentlyRenderedSpriteID,
                                            DAT_EntityState.entityArray[entityID].graphicType2,
                                            (DAT_EntityState.entityArray[entityID].x1
                                                - DAT_EntityState.entityArray[entityID].originX)
                                                + DAT_RenderMap_DrawSomeX,
                                            ((DAT_EntityState.entityArray[entityID].y1
                                                 - DAT_EntityState.entityArray[entityID].originY)
                                                - heightAboveGround)
                                                + DAT_RenderMap_DrawSomeY);
                                    }
                                }
                                short const overlayPicture
                                    = DAT_EntityState.entityArray[entityID].overlayGmPictureIndex;
                                if (overlayPicture != 0) {
                                    int overlayX = (DAT_EntityState.entityArray[entityID].x1
                                                       - DAT_EntityState.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX;
                                    int overlayHeight = ((DAT_EntityState.entityArray[entityID].y1
                                                             - DAT_EntityState.entityArray[entityID].originY)
                                                            - heightAboveGround)
                                        + DAT_RenderMap_DrawSomeY;
                                    DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                                    int blendStrength = DAT_EntityState.entityArray[entityID].blendStrength;
                                    uint numberColour = 0;
                                    if ((DAT_EntityState.entityArray[entityID].entityType
                                            == OpenSHC::Map::Entities::ET_TRADE_BUY_POPUP)
                                        || (DAT_EntityState.entityArray[entityID].entityType
                                            == OpenSHC::Map::Entities::ET_TRADE_SELL_POPUP)) {
                                        DAT_EntityState.entityArray[entityID].blendStrength -= 2;
                                        DAT_TextManagerObject.renderPlusSignForNumbers = 1;
                                        if (DAT_EntityState.entityArray[entityID].entityType
                                            == OpenSHC::Map::Entities::ET_TRADE_SELL_POPUP) {
                                            numberColour = Rendering::Colors::COL_0000FF;
                                        }
                                    }
                                    if (blendStrength < 0) {
                                        blendStrength = 0;
                                    }
                                    DAT_CurrentlyRenderedSpriteID
                                        = (GmIDInt)(short)DAT_EntityState.entityArray[entityID].overlayGmID;
                                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                                        (GmID)DAT_CurrentlyRenderedSpriteID, overlayPicture,
                                        (short)DAT_EntityState.entityArray[entityID].overlayOffsetX + overlayX,
                                        (short)DAT_EntityState.entityArray[entityID].overlayOffsetY + overlayHeight,
                                        blendStrength);
                                    DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                        DAT_EntityState.entityArray[entityID].displayValue,
                                        (short)DAT_EntityState.entityArray[entityID].displayValueOffsetX + overlayX,
                                        (short)DAT_EntityState.entityArray[entityID].displayValueOffsetY
                                            + overlayHeight,
                                        OpenSHC::Text::TTA_LEFT, numberColour, 18, FALSE, blendStrength);
                                    DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                                    DAT_TextManagerObject.renderPlusSignForNumbers = 0;
                                }
                            }
                            if ((entityID == ((uint)DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID))
                                || (entityID = ((uint)DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID),
                                    DAT_GameSynchronyState.syncStatus != 0))
                                break;
                        } while (entityID != 0);
                    }
                    if ((organismID != 0) && (organismID < 2000)) {
                        DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_LandscapeState.trees[organismID].treeGmID;
                        int treeImage = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID] - 1
                            + DAT_LandscapeState.trees[organismID].spriteFrame;
                        if (0 < DAT_CurrentlyRenderedSpriteID && treeImage != 0
                            && DAT_LandscapeState.trees[organismID].spriteFrame != 0) {
                            DAT_RenderedUnitOwner = DAT_LandscapeState.trees[organismID].appleTreeColorVariation;
                            DAT_TextureRenderCoreObject.ownerIsPaletteIndex = 1;
                            // renders trees
                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                (DAT_RenderMap_DrawSomeX - DAT_LandscapeState.trees[organismID].gmOriginX) + 14,
                                ((DAT_RenderMap_DrawSomeY - DAT_LandscapeState.trees[organismID].gmOriginY)
                                    - DAT_RenderMap_YOffset)
                                    + 6,
                                DAT_GMImageHeaders.imh[treeImage].width, DAT_GMImageHeaders.imh[treeImage].height,
                                (byte*)(DAT_GMImageOffsets[treeImage]
                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                            DAT_TextureRenderCoreObject.ownerIsPaletteIndex = 0;
                            if ((DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR)
                                && (DAT_LandscapeState.trees[organismID].hasCrow != 0)) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_CROW,
                                    this->animationFrame36 % 12 + 73, DAT_RenderMap_DrawSomeX - 30,
                                    (DAT_RenderMap_DrawSomeY - DAT_RenderMap_YOffset) - 220);
                            }
                        }
                        DAT_SFXState.notifyAmbientSoundEvent(4);
                        DAT_SFXState.notifyAmbientSoundEvent(8);
                    }
                    if (DAT_RenderMap_RowsLeft != 0 && DAT_RenderMap_RowsLeft < 255 && innerColumn) {
                        uint pillarFlags = (uint)(short)DAT_TileMapState.MiscDisplayLayer[layerTileIndex];
                        DAT_RenderMap_WhatToDraw = pillarFlags & Map::LogicHelpers::MD_PILLAR_SIDESUnk;
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                            DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.WallGFXLayer[layerTileIndex];
                            if (tileBuildingID != 0) {
                                DAT_RenderMap_SecondBlitImageIndex
                                    = (uint)DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                            } else {
                                DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                            }
                            OpenSHC::Rendering::BlitMapImageWithVerticalClip();
                        } else {
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_RIVER) != 0) {
                                DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                                if (DAT_GmImageAddressToBeRendered == 32) {
                                    DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[9] + 31;
                                } else {
                                    DAT_GmImageAddressToBeRendered += this->animationFrame16;
                                    if (DAT_GmImageAddressToBeRendered >= 51) {
                                        DAT_GmImageAddressToBeRendered -= 16;
                                    }
                                    DAT_GmImageAddressToBeRendered += GMFirstPictureIndex[9] - 1;
                                    if (32 < DAT_RenderMap_RowsLeft
                                        && (DAT_RenderMap_DrawSomeY - DAT_RenderMap_RowsLeft) < viewHeight - 160) {
                                        DAT_SFXState.notifyAmbientSoundEvent(6);
                                    }
                                }
                                DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                                if ((pillarFlags & Map::LogicHelpers::MD_PILLAR_Y_OFFSETUnk) != 0) {
                                    OpenSHC::Rendering::BlitMapImageWithVerticalClipAndYOffset();
                                } else {
                                    OpenSHC::Rendering::BlitMapImageWithVerticalClip();
                                }
                            } else {
                                DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                                DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                                if ((pillarFlags & Map::LogicHelpers::MD_PILLAR_Y_OFFSETUnk) != 0) {
                                    OpenSHC::Rendering::BlitMapImageWithVerticalClipAndYOffset();
                                } else {
                                    OpenSHC::Rendering::BlitMapImageWithVerticalClip();
                                }
                                if (previewOnWall) {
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
            if (rowWidth == _viewportHeight) {
                rowWidth = _viewportHeight;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
            } else {
                rowWidth = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
            }
            for (column = _zoomOffset; column < rowWidth; ++column) {
                layerTileIndex = this->screenPointToTileNumber[column + rowStartTile];
                DAT_00ed3148 = DAT_TileMapState.LogicLayer[layerTileIndex];
                if ((DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0) {
                    innerColumn = column >= 2 && column < rowWidth - 2;
                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.GfxLayer[layerTileIndex];
                    uint floaterID2 = (uint)DAT_TileMapState.FloatingLayer[layerTileIndex];
                    DAT_RenderMap_ImageID = (uint)DAT_TileMapState.ConstructionGFXLayer[layerTileIndex];
                    if (DAT_RenderMap_ImageID != 0) {
                        DAT_GmImageAddressToBeRendered = DAT_RenderMap_ImageID;
                    }
                    DAT_RenderMap_YOffset
                        = DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                    INT_00ed3154
                        = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                            != 0
                        ? 90
                        : 0;
                    uint buildingID2 = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                    if (_flatView) {
                        int const flatImages = GMFirstPictureIndex[157];
                        if (buildingID2 != 0) {
                            int flatType2 = DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray
                                                [(short)DAT_BuildingsState.buildings[buildingID2].buildingType];
                            if (flatType2 == 3) {
                                uint isMainTile2 = 0;
                                if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                        & Map::LogicHelpers::MD_BUILDING_MAIN_TILE)
                                    != 0) {
                                    isMainTile2 = 1;
                                }
                                if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                    DAT_GmImageAddressToBeRendered = isMainTile2 + 24 + flatImages;
                                } else if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                    DAT_GmImageAddressToBeRendered = isMainTile2 + 26 + flatImages;
                                } else if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                    DAT_GmImageAddressToBeRendered = isMainTile2 + 28 + flatImages;
                                } else {
                                    DAT_GmImageAddressToBeRendered = isMainTile2 + 30 + flatImages;
                                }
                            } else if (flatType2 >= 0) {
                                DAT_GmImageAddressToBeRendered
                                    = (INT_00ed314c & 3) + flatImages + ((buildingID2 & 1) + flatType2 * 2) * 4;
                            }
                        } else {
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_WALL_OR_GATEHOUSE) != 0) {
                                if ((DAT_00ed3148 & Map::LogicHelpers::L_STAIRS) != 0) {
                                    DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                    if ((DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 134U)
                                        || (DAT_GmImageAddressToBeRendered == GMFirstPictureIndex[12] + 136U)) {
                                        DAT_GmImageAddressToBeRendered = flatImages + 42;
                                    } else {
                                        DAT_GmImageAddressToBeRendered = flatImages + 40;
                                    }
                                } else {
                                    if ((DAT_00ed3148 & Map::LogicHelpers::L_CRENEL) != 0) {
                                        DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                        DAT_GmImageAddressToBeRendered = (INT_00ed314c & 3) + 36 + flatImages;
                                    }
                                }
                            } else {
                                if ((DAT_00ed3148 & Map::LogicHelpers::L_ROCKY) != 0) {
                                    int rockID2 = DAT_TileMapState.OrganismLayer[layerTileIndex];
                                    if (rockID2 >= 2000) {
                                        rockID2 -= 2000;
                                        if (DAT_LandscapeState.rocks[rockID2].size > 1) {
                                            DAT_GmImageAddressToBeRendered
                                                = (DAT_LandscapeState.getRandomRockImageOffset(
                                                      ((byte)DAT_TileMapState.RandomLayer[layerTileIndex] & 3) + 1))
                                                - 1 + GMFirstPictureIndex[DAT_LandscapeState.rocks[rockID2].rockGmID];
                                        }
                                    }
                                }
                            }
                        }
                        DAT_RenderMap_YOffset = 8;
                    }
                    if (buildingID2 != 0) {
                        if (row < rowCount - 42 && innerColumn && 4 < column) {
                            DAT_BuildingsState.buildings[buildingID2].visibleTileCount++;
                        }
                        pixelColour = *this->viewportState.ptrColor;
                        *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                        if ((DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0) && (innerColumn)) {
                            // renders building sprite ontop of tilemap
                            DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                                (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].horizontalOffsetImage
                                    + DAT_RenderMap_DrawSomeX,
                                ((INT_00ed3154 - DAT_RenderMap_YOffset)
                                    - DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset)
                                    + DAT_RenderMap_DrawSomeY,
                                (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].buildingWidth,
                                DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset + 7,
                                (ushort*)(DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered] + 512
                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                        }
                        if (_flatView
                            && DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray
                                    [(short)DAT_BuildingsState.buildings[buildingID2].buildingType]
                                >= 0) {
                            if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                                this->viewportState.mouseRayBuildingID = buildingID2;
                                this->viewportState.mouseRayUnitID = 0;
                            } else {
                                *this->viewportState.ptrColor = pixelColour;
                            }
                        } else {
                            if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE
                                && DAT_TileMapState.isViewFullyRaised != 0
                                && layerTileIndex
                                    == this->translationMatrix[(short)DAT_BuildingsState.buildings[buildingID2].y + 2]
                                            .addXgetTile
                                        + 2 + (int)(short)DAT_BuildingsState.buildings[buildingID2].x) {
                                this->renderBuildingAnimation(buildingID2, DAT_RenderMap_DrawSomeX + 16,
                                    INT_00ed3154 + 24 + DAT_RenderMap_DrawSomeY, layerTileIndex, 1);
                            }
                            if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                    & Map::LogicHelpers::MD_BUILDING_TILES)
                                != 0) {
                                if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_DRAWBRIDGE) {
                                    if (DAT_TileMapState.isViewFullyRaised != 0) {
                                        if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                & Map::LogicHelpers::MD_BUILDING_TILES)
                                            == Map::LogicHelpers::MD_BUILDING_TILES) {
                                            this->renderBuildingAnimation(buildingID2, DAT_RenderMap_DrawSomeX + 16,
                                                INT_00ed3154 + 40 + DAT_RenderMap_DrawSomeY, layerTileIndex, 0);
                                        } else if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_BUILDING_OVERLAY_TILE)
                                            != 0) {
                                            this->renderGmOverlayBuilding(buildingID2, DAT_RenderMap_DrawSomeX,
                                                (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY,
                                                layerTileIndex);
                                        }
                                    }
                                } else {
                                    if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                            & Map::LogicHelpers::MD_BUILDING_OVERLAY_TILE)
                                        != 0) {
                                        this->renderGmOverlayBuilding(buildingID2, DAT_RenderMap_DrawSomeX,
                                            (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY,
                                            layerTileIndex);
                                    } else {
                                        this->renderBuildingStatusIconsAndCracks(buildingID2, DAT_RenderMap_DrawSomeX,
                                            (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY,
                                            layerTileIndex);
                                    }
                                }
                            }
                            if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                                this->viewportState.mouseRayBuildingID = buildingID2;
                                this->viewportState.mouseRayUnitID = 0;
                            } else {
                                *this->viewportState.ptrColor = pixelColour;
                            }
                        }
                    }
                    if ((DAT_00ed3148 & Map::LogicHelpers::L_PLAIN2_AND_PITCH) != 0
                        && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_RUBBLE_INNER)
                            != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState.cursorOverlayAnimationFrame, DAT_RenderMap_DrawSomeX - 35,
                            (INT_00ed3154 - DAT_RenderMap_YOffset) - 74 + DAT_RenderMap_DrawSomeY,
                            OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 16,
                            0);
                        DAT_TileMapState.MiscDisplayLayer[layerTileIndex] &= ~Map::LogicHelpers::MD_RUBBLE_INNER;
                    }
                    if (floaterID2 != 0) {
                        int floaterY = DAT_RenderMap_YOffset;
                        if (DAT_TileMapState.isViewFullyRaised != 0 && !_flatView) {
                            if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                int const floaterBuildingID = DAT_TileMapState.BuildingLayer[layerTileIndex];
                                floaterY += DAT_BuildingsState.getBuildingHeightForBuildingID(floaterBuildingID);
                            } else if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                           & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                != 0) {
                                int const floaterBuildingID = DAT_TileMapState.BuildingLayer[layerTileIndex];
                                if (floaterBuildingID != 0) {
                                    if (DAT_BuildingsState.buildings[floaterBuildingID].buildingType
                                        == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                        floaterY += 6;
                                    } else {
                                        floaterY += 20;
                                    }
                                } else {
                                    floaterY += 4;
                                }
                            }
                        }
                        int const groundYOffset = floaterY;
                        do {
                            uint floaterFlags2 = this->floatersArray[floaterID2].variation;
                            if ((floaterFlags2 & 1) != 0) {
                                if ((floaterFlags2 & 8) != 0 && DAT_TileMapState.isViewFullyRaised != 0 && !_flatView) {
                                    floaterY = DAT_TileMapState.getTotalHeightAt(layerTileIndex, 0);
                                    if (floaterY < 0) {
                                        floaterY = -1 - floaterY;
                                    }
                                } else {
                                    floaterY = groundYOffset;
                                }
                                if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                        & Map::LogicHelpers::MD_BATCHED_SPRITES)
                                    != 0) {
                                    this->scheduleUnitForBatchedRendering(0,
                                        this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                        (this->floatersArray[floaterID2].originY - floaterY) + DAT_RenderMap_DrawSomeY,
                                        this->floatersArray[floaterID2].imageID,
                                        this->floatersArray[floaterID2].variation, this->floatersArray[floaterID2].gmID,
                                        0);
                                } else {
                                    floaterFlags2 = this->floatersArray[floaterID2].variation;
                                    if ((floaterFlags2 & 4) != 0) {
                                        DAT_RenderedUnitOwner = (floaterFlags2 & 0x10) != 0
                                            ? 0
                                            : DAT_GameSynchronyState.currentPlayerSlotID;
                                        DAT_CurrentlyRenderedSpriteID = this->floatersArray[floaterID2].gmID;
                                        uint const drawFlags = this->floatersArray[floaterID2].variation;
                                        if ((drawFlags & 0x20) != 0) {
                                            int const imageID = this->floatersArray[floaterID2].imageID;
                                            GmID const gmID = (GmID)this->floatersArray[floaterID2].gmID;
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(gmID, imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY,
                                                gmID, ((int)drawFlags >> 16) + imageID, 0);
                                        } else if ((drawFlags & 0xffff0000) != 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                (GmID)this->floatersArray[floaterID2].gmID,
                                                this->floatersArray[floaterID2].imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY,
                                                (int)drawFlags >> 16);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGM(
                                                (eGM)this->floatersArray[floaterID2].gmID,
                                                this->floatersArray[floaterID2].imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY);
                                        }
                                    } else {
                                        if ((floaterFlags2 & 0x20) != 0) {
                                            int const imageID = this->floatersArray[floaterID2].imageID;
                                            GmID const gmID = (GmID)this->floatersArray[floaterID2].gmID;
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(gmID, imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY,
                                                gmID, ((int)floaterFlags2 >> 16) + imageID, 0);
                                        } else if ((floaterFlags2 & 0xffff0000) != 0) {
                                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                (GmID)this->floatersArray[floaterID2].gmID,
                                                this->floatersArray[floaterID2].imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY,
                                                (int)floaterFlags2 >> 16);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGM(
                                                (eGM)this->floatersArray[floaterID2].gmID,
                                                this->floatersArray[floaterID2].imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY);
                                        }
                                    }
                                }
                            }
                            floaterID2 = this->floatersArray[floaterID2].nextFloaterID;
                        } while (floaterID2 != 0);
                    }
                    DAT_TileMapState.ConstructionGFXLayer[layerTileIndex] = 0;
                    DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                        &= ~Map::LogicHelpers::MD_PREVIEW_IGNORES_PLACEMENT_FAIL;
                }
                DAT_RenderMap_DrawSomeX += 32;
            }
            uint rowStep;
            if (rowWidth == _viewportHeight) {
                rowWidth = _viewportHeight;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
                rowStep = 200;
            } else {
                rowWidth = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
                rowStep = 201;
            }
            if (!_flatView) {
                for (column = _zoomOffset; column < rowWidth; ++column, DAT_RenderMap_DrawSomeX += 32) {
                    layerTileIndex = this->screenPointToTileNumber[column + rowStartTile];
                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.AlphaGFXLayer[layerTileIndex];
                    if (DAT_GmImageAddressToBeRendered != 0
                        && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES) == 0) {
                        if ((column < 2) || (column >= rowWidth - 2)) {
                            innerColumn = FALSE;
                        } else {
                            innerColumn = TRUE;
                        }
                        DAT_00ed3148 = DAT_TileMapState.LogicLayer[layerTileIndex];
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_BUILDING) != 0) {
                            int const buildingID = DAT_TileMapState.BuildingLayer[layerTileIndex];
                            if (DAT_BuildingsState.buildings[buildingID].tickRelatedVisuallyActiveIndicator > 0
                                && DAT_BuildingsState.buildings[buildingID].tickRelatedVisuallyActiveIndicator < 5
                                && innerColumn) {
                                DAT_RenderMap_YOffset
                                    = DAT_TileMapState
                                          .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                                DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                                OpenSHC::Rendering::ApplyBlending(
                                    (DAT_BuildingsState.buildings[buildingID].tickRelatedVisuallyActiveIndicator << 5)
                                    / 5);
                                if (DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0) {
                                    DAT_TextureRenderCoreObject.renderInterfaceOrBuildingOccupationArea(
                                        (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered]
                                                .horizontalOffsetImage
                                            + DAT_RenderMap_DrawSomeX,
                                        (DAT_RenderMap_DrawSomeY - DAT_RenderMap_YOffset)
                                            - DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset,
                                        (char)DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].buildingWidth,
                                        DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].tileOffset + 7,
                                        (ushort*)(DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered] + 512
                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                        (DAT_BuildingsState.buildings[buildingID].tickRelatedVisuallyActiveIndicator
                                            << 5)
                                            / 5);
                                }
                            }
                        }
                    }
                }
            }
            rowStartTile += rowStep;
            DAT_RenderMap_DrawSomeY += 8;
        }
        this->renderUnits();
        this->renderUnits();
        this->renderUnits();
        this->renderUnits();
        this->renderUnits();
        if (DAT_TileMapState.mapSize == 160
            && DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768
            && this->viewportState.isZoomedOut != 0
            && (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            // the original writes the four fading rows out
            DAT_PencilRenderCore.drawBlendedBlackBox(0, 716, 4056, 716, 26);
            DAT_PencilRenderCore.drawBlendedBlackBox(0, 717, 4056, 717, 20);
            DAT_PencilRenderCore.drawBlendedBlackBox(0, 718, 4056, 718, 14);
            DAT_PencilRenderCore.drawBlendedBlackBox(0, 719, 4056, 719, 8);
            DAT_PencilRenderCore.drawColorBox(0, 720, 4056, 2033, (ushort)(COL_BLACK.shortValue));
            DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        }
        int mouseX;
        int mouseY;
        int cursorX;
        int cursorY;
        if (this->viewportState.isZoomedOut == 0) {
            cursorX = this->viewportState.currentCameraOffsetX + DAT_MouseState.screenSpaceX;
            mouseX = cursorX;
            cursorY = this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY;
            mouseY = cursorY;
        } else {
            mouseX = this->viewportState.currentCameraOffsetX + DAT_MouseState.screenSpaceX;
            mouseY = this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY;
            cursorX = this->viewportState.currentCameraOffsetX + 160 + DAT_MouseState.screenSpaceX * 2;
            cursorY = this->viewportState.currentCameraOffsetY + DAT_MouseState.screenSpaceY * 2;
        }
        // read through the global object, as in the original
        if (DAT_ViewportRenderState.viewportState.isMouseInViewport != 0) {
            int iconX;
            int iconY;
            // one switch over the cursor overlay, as in the original (1000 and 1001 share the closing bracket)
            switch (DAT_MouseState.commandCursorOverlay) {
            case 1:
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CURSORS, 81,
                    cursorX - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[107].originX,
                    (cursorY - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[107].originY) + 45);
                goto clearFloaters;
            case 3:
                DAT_TextureRenderCoreObject.renderGMWithBlending((GmID)DAT_TileMapState.cursorOverlayGmID,
                    DAT_TileMapState.cursorOverlayImageBase + 16 + DAT_TileMapState.cursorOverlayAnimationFrame,
                    cursorX
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originX,
                    cursorY
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originY,
                    21);
            case 2:
                DAT_TextureRenderCoreObject.renderGM((eGM)DAT_TileMapState.cursorOverlayGmID,
                    DAT_TileMapState.cursorOverlayImageBase + DAT_TileMapState.cursorOverlayAnimationFrame,
                    cursorX
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originX,
                    cursorY
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originY);
                goto clearFloaters;
            case 4:
                DAT_TextureRenderCoreObject.renderGM((eGM)DAT_TileMapState.cursorOverlayGmID,
                    DAT_TileMapState.cursorOverlayImageBase, cursorX - 8, cursorY - 8);
                goto clearFloaters;
            case 5: {
                int const flagImage
                    = (int)DAT_TileMapState.flagAnimationFrame % (int)DAT_TileMapState.flagAnimationDivisor
                    + DAT_TileMapState.cursorOverlayImageBase;
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask((GmID)DAT_TileMapState.cursorOverlayGmID, flagImage,
                    cursorX
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originX,
                    cursorY
                        - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[DAT_TileMapState.cursorOverlayGmID]
                            .originY,
                    (GmID)(DAT_TileMapState.cursorOverlayGmID), DAT_TileMapState.flagAnimationDivisor + flagImage, 0);
                goto clearFloaters;
            }
            case 1000:
                DAT_TextureRenderCoreObject.isZoom2 = 0;
                iconX = mouseX + 28;
                iconY = mouseY + 4;
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 123, iconX, iconY);
                iconY += 3;
                iconX += 32;
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "("
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    braceClose, iconX, iconY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_TextManagerObject.renderNumberWithShadow(
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .startResources[OpenSHC::Game::Resources::RT_STONE]
                            - DAT_TileMapState.wallPlacementCost,
                        iconX, iconY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderNumberWithShadow(
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .currentResources[OpenSHC::Game::Resources::RT_STONE]
                            - DAT_TileMapState.wallPlacementCost,
                        iconX, iconY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                }
                break;
            case 1001:
                DAT_TextureRenderCoreObject.isZoom2 = 0;
                iconY = mouseY + 4;
                iconX = mouseX + 28;
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 126, iconX, iconY);
                iconX += 32;
                iconY += 3;
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "("
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    braceClose, iconX, iconY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberWithShadow(
                    (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .currentResources[OpenSHC::Game::Resources::RT_WOOD]
                        - DAT_TileMapState.wallPlacementCost),
                    iconX, iconY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
                break;
            default:
                goto clearFloaters;
            }
            // ")"
            DAT_TextManagerObject.renderInGameTextWithShadow(S_BRACE_OPEN_005A2774, iconX, iconY,
                OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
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
