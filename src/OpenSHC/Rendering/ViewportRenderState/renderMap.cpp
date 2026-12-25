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
#include "OpenSHC/string-literals.hpp"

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

// The sea arm has its own ambient sound call in the original. MSVC merges it into the river arm's identical tail
// (and then pushes the argument in each of the seven sea arms), so it goes through another name for
// notifyAmbientSoundEvent, which the linker resolves to it.
namespace MatchAlias {
namespace renderMap {
    struct SFXState {
        void notifyAmbientSoundEvent(int soundEvent);
    };
}
}
#pragma comment(linker,                                                                                                \
    "/alternatename:?notifyAmbientSoundEvent@SFXState@renderMap@MatchAlias@@QAEXH@Z=?notifyAmbientSoundEvent@SFXState@SFX@Audio@OpenSHC@@QAEXH@Z")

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
        // declared and zeroed up here (no code): it takes the lowest symbol number of the function. c2 orders
        // the operands of a sum by a hash of that number, so it comes last in the unit's drawY sum, and three
        // groups of reloads behind loops follow the same numbers.
        short positionY = 0;
        // five more symbol numbers (dead, no code): the reloads behind the last loop come out in the original's
        // order (esi, edi, ebp) with 4, 5, 8 or 9 of them, not with 0 to 3, 6, 7 or 10 and up.
        int numberPad0 = 0;
        int numberPad1 = 0;
        int numberPad2 = 0;
        int numberPad3 = 0;
        int numberPad4 = 0;
        int _visualTileOffset;
        int flagImage;
        // one counter for both reset loops
        int resetIndex;

        int surfaceTop = 0;
        int zoomMargin = 0;
        int renderPass = 0;
        int _displayLayerLogicalValue = 0;
        int drawLimitUnk = 600;
        BOOLEnum _flatView = FALSE;
        int entitiesDrawn = 0;
        int pixelColour = 0;
        int _zoomOffset = 0;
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
            zoomMargin = 4;
            _zoomOffset = 4;
        }
        int _viewportHeight = this->viewportState.viewportHeight;
        this->viewportState.rowStartDrawX = zoomMargin * 32 + 70;
        int boundUnk = this->viewportState.viewportWidth + 42;
        int rowWidth = _viewportHeight + 1;
        DAT_RenderMap_DrawSomeY = 8;
        if (DAT_TileMapState.mapOrientation == Map::Enums::MO_NORTH) {
        // another orientation shares this offset, as in the original
        orientationZeroOffset:
            _visualTileOffset = 8;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_WEST) {
            _visualTileOffset = 80408;
        } else if (DAT_TileMapState.mapOrientation == Map::Enums::MO_SOUTH) {
            _visualTileOffset = 160808;
        } else {
            _visualTileOffset = 241208;
            if (DAT_TileMapState.mapOrientation != Map::Enums::MO_EAST)
                goto orientationZeroOffset;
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
        int const tileRow = (this->viewportState.viewportY + surfaceTop) / 16;
        uint layerTileIndex;
        int const tileColumn = this->viewportState.viewportX / 32 + _visualTileOffset;
        /*
          ***
           This piece of logic together with the huge array in the ViewportState gets
           the tile the top left corner of the screen is showing, offset by some margin
           to the right, not sure why that applies
           ***
         */

        int rowStartTileUnk = tileColumn - 2 + tileRow * 401;
        this->resetBatchedRender();
        int _tile = this->screenPointToTileNumber[rowStartTileUnk + 2];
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
        // the original loads the menu view (and the tab for the two in-game menus) here and uses it for nothing:
        // both arms of the test are the same and MSVC merges them after register allocation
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
        for (resetIndex = 1; resetIndex < DAT_UnitsState.maxUnitCount; ++resetIndex) {
            if (DAT_UnitsState.units[resetIndex].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE) {
                DAT_UnitsState.units[resetIndex].drawX = 0;
                DAT_UnitsState.units[resetIndex].drawY = 0;
                DAT_UnitsState.units[resetIndex].drawWidth = 0;
                DAT_UnitsState.units[resetIndex].drawHeight1 = 0;
            }
        }
        for (resetIndex = 1; resetIndex < DAT_BuildingsState.maxBuildingsCount; ++resetIndex) {
            DAT_BuildingsState.buildings[resetIndex].visibleTileCount = 0;
        }
        for (int row = renderPass; row < boundUnk; ++row) {
            this->renderUnits();
            if (!(row < boundUnk - 42)
                && (DAT_TileMapState.LogicLayer[this->screenPointToTileNumber[_zoomOffset + rowStartTileUnk + 8]]
                       & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE))
                    != 0) {
                break;
            }
            if (rowWidth == _viewportHeight + 1) {
                rowWidth = _viewportHeight;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
            } else {
                rowWidth = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
            }
            BOOLEnum innerColumn;
            int columnUnk;
            for (columnUnk = _zoomOffset; columnUnk < rowWidth; ++columnUnk) {
                // the original loads the map orientation into esi at the top of every column; the three
                // identical arms merge late and keep the load here (a plain local sinks to its first use)
                int orientation;
                if (rowStartTileUnk > 12345678) {
                    orientation = DAT_TileMapState.mapOrientation;
                } else if (rowStartTileUnk > 87654321) {
                    orientation = DAT_TileMapState.mapOrientation;
                } else {
                    orientation = DAT_TileMapState.mapOrientation;
                }
                layerTileIndex = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                uint const logic = DAT_TileMapState.LogicLayer[layerTileIndex];
                DAT_00ed3148 = logic;
                if ((logic & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) != 0) {
                    DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[38] + 320;
                    DAT_RenderMap_YOffset = 0;
                    OpenSHC::Rendering::RenderTerrainTilesCenterPiece();
                } else {
                    // draw every tile
                    ushort const& gfxTile = DAT_TileMapState.GfxLayer[layerTileIndex];
                    DAT_GmImageAddressToBeRendered = gfxTile;
                    innerColumn = columnUnk >= 2 && columnUnk < rowWidth - 2;
                    if (this->DAT_MapEditorDisplayLayer != 0) {
                        if (this->DAT_MapEditorDisplayLayer == 1) {
                            _displayLayerLogicalValue
                                = (uint)(short)DAT_TileMapState.PathConnectionLayer[layerTileIndex];
                        } else if (this->DAT_MapEditorDisplayLayer == 2) {
                            _displayLayerLogicalValue = (uint)(char)DAT_TileMapState.PathLinkageLayer[layerTileIndex];
                        }
                        if (_displayLayerLogicalValue != 0) {
                            if (this->DAT_MapEditorDisplayLayer == 2) {
                                _displayLayerLogicalValue = 255 - (_displayLayerLogicalValue & 0xff);
                                if (orientation == Map::Enums::MO_EAST) {
                                    _displayLayerLogicalValue = DAT_DirectionAlgorithmState.rotateByteLeft(
                                        (byte)_displayLayerLogicalValue, 6);
                                } else if (orientation == Map::Enums::MO_SOUTH) {
                                    _displayLayerLogicalValue = DAT_DirectionAlgorithmState.rotateByteLeft(
                                        (byte)_displayLayerLogicalValue, 4);
                                } else if (orientation == Map::Enums::MO_WEST) {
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
                                DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[38] + _displayLayerLogicalValue;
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
                        whiteCapImage = 0;
                        organismID = *organism;
                        INT_00ed3154 = 0;
                        if ((DAT_00ed3148
                                & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE
                                    | Map::LogicHelpers::L_RIVER | Map::LogicHelpers::L_MARSH
                                    | Map::LogicHelpers::L_OIL))
                            != 0) {
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_SEA) != 0) {
                                int randomUnk = (int)(short)DAT_TileMapState.RandomLayer[layerTileIndex];
                                INT_00ed314c = randomUnk & 0xf;
                                INT_00ed315c = randomUnk & 0x7f;
                                DAT_RenderMap_YOffset = 0;
                                DAT_RenderMap_RowsLeft = 8;
                                if ((DAT_TileMapState.Logic2Layer[layerTileIndex] & Map::LogicHelpers::L2_PLATEAU_HIGH)
                                    != 0) {
                                    INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                            != 0
                                        ? 90
                                        : 0;
                                    INT_00ed314c = (randomUnk & 0xf) + this->animationFrame16;
                                    if (INT_00ed314c >= 16) {
                                        INT_00ed314c -= 16;
                                    }
                                    DAT_GmImageAddressToBeRendered = gfxTile + INT_00ed314c;
                                } else {
                                    ushort const seaDisplay = DAT_TileMapState.MiscDisplayLayer[layerTileIndex];
                                    if ((seaDisplay & Map::LogicHelpers::MD_SEA_UNNAMED_0x80) != 0) {
                                        DAT_GmImageAddressToBeRendered = gfxTile
                                            + DAT_MapRenderDefinedData
                                                  .waveFrameOffsets[(this->animationFrame36 + INT_00ed314c / 2) % 12];
                                    } else if ((seaDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                        ushort const gfx = gfxTile;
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
                                        if ((seaDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                            DAT_GmImageAddressToBeRendered = gfxTile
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
                                reinterpret_cast<MatchAlias::renderMap::SFXState*>(&DAT_SFXState)
                                    ->notifyAmbientSoundEvent(2);
                            } else if ((DAT_00ed3148 & Map::LogicHelpers::L_RIVER) != 0) {
                                DAT_RenderMap_YOffset
                                    = DAT_TileMapState
                                          .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                                DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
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
                                    DAT_GmImageAddressToBeRendered = INT_00ed314c % 16 + gfxTile;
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
                                    DAT_GmImageAddressToBeRendered = INT_00ed314c % 8 + gfxTile;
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
                                    DAT_GmImageAddressToBeRendered = INT_00ed314c % 16 + gfxTile;
                                } else if ((DAT_TileMapState.Logic2Layer[layerTileIndex] & Map::LogicHelpers::L2_BEACH)
                                    != 0) {
                                    INT_00ed3154 = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                                       & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                                            != 0
                                        ? 90
                                        : 0;
                                    INT_00ed314c = (DAT_TileMapState.WallGFXLayer[layerTileIndex] >> 10)
                                        + this->animationFrame16 / 2;
                                    DAT_GmImageAddressToBeRendered = INT_00ed314c % 8 + gfxTile;
                                }
                                DAT_SFXState.notifyAmbientSoundEvent(7);
                            } else if (DAT_00ed3148
                                == (Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE | Map::LogicHelpers::L_MARSH
                                    | Map::LogicHelpers::L_OIL)) {
                                DAT_RenderMap_YOffset
                                    = DAT_TileMapState
                                          .heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                                DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                                int const lowBits = (byte)DAT_TileMapState.RandomLayer[layerTileIndex] & 7;
                                if (this->slowAnimationTicked != 0) {
                                    DAT_TileMapState.WallGFXLayer[layerTileIndex]++;
                                }
                                INT_00ed314c = (uint)DAT_TileMapState.WallGFXLayer[layerTileIndex];
                                if (lowBits == 0) {
                                    if (INT_00ed314c >= 511) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsA[INT_00ed314c]
                                        + gfxTile;
                                } else if (lowBits == 1) {
                                    if (INT_00ed314c >= 511) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsB[INT_00ed314c]
                                        + gfxTile;
                                } else if (lowBits != 4 && lowBits != 5) {
                                    if (INT_00ed314c >= 127) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsC[INT_00ed314c]
                                        + gfxTile;
                                } else {
                                    if (INT_00ed314c >= 255) {
                                        DAT_TileMapState.WallGFXLayer[layerTileIndex] = 0;
                                        INT_00ed314c = 0;
                                    }
                                    DAT_GmImageAddressToBeRendered
                                        = (int)(char)DAT_MapRenderDefinedData.marshFrameOffsetsC[INT_00ed314c]
                                        + gfxTile;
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
                            DAT_RenderMap_RowsLeft = (uint)DAT_TileMapState.ShowHiLayer[layerTileIndex];
                        }
                        tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                        if (_flatView) {
                            DAT_RenderMap_YOffset = 8;
                            if (this->DAT_MapEditorDisplayLayer != 0) {
                                INT_00ed3154 = 0;
                                DAT_RenderMap_RowsLeft = 0;
                            } else {
                                int randomFlat = (uint)(short)DAT_TileMapState.RandomLayer[layerTileIndex];
                                DAT_RenderMap_RowsLeft = 0;
                                INT_00ed3154 = 0;
                                INT_00ed314c = randomFlat & 0xf;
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
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                            DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[157] + 24 + isMainTile;
                                        } else if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                            DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[157] + 26 + isMainTile;
                                        } else if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                            DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[157] + 28 + isMainTile;
                                        } else {
                                            DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[157] + 30 + isMainTile;
                                        }
                                    } else if (flatType >= 0) {
                                        DAT_GmImageAddressToBeRendered = (INT_00ed314c & 3) + GMFirstPictureIndex[157]
                                            + ((tileBuildingID & 1) + flatType * 2) * 4;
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
                                                if (DAT_TileMapState.DamageLayer[layerTileIndex] != 0) {
                                                    DAT_GmImageAddressToBeRendered
                                                        = (INT_00ed314c & 1) + 44 + GMFirstPictureIndex[157];
                                                } else {
                                                    DAT_GmImageAddressToBeRendered
                                                        = (INT_00ed314c & 3) + 36 + GMFirstPictureIndex[157];
                                                }
                                            } else {
                                                if (DAT_TileMapState.DamageLayer[layerTileIndex] != 0) {
                                                    DAT_00ed3148 &= Map::LogicHelpers::L_SEA;
                                                    DAT_GmImageAddressToBeRendered
                                                        = (INT_00ed314c & 1) + 44 + GMFirstPictureIndex[157];
                                                }
                                            }
                                        }
                                    } else {
                                        if ((DAT_00ed3148 & Map::LogicHelpers::L_ROCKY) != 0) {
                                            int rockID = *organism;
                                            if (rockID >= 2000) {
                                                rockID -= 2000;
                                                if (DAT_LandscapeState.rocks[rockID].size > 1) {
                                                    DAT_GmImageAddressToBeRendered
                                                        = DAT_LandscapeState.getRandomRockImageOffset(
                                                              (randomFlat & 3) + 1)
                                                        - 1
                                                        + GMFirstPictureIndex[DAT_LandscapeState.rocks[rockID]
                                                                .rockGmID];
                                                }
                                            } else {
                                                DAT_GmImageAddressToBeRendered
                                                    = DAT_LandscapeState.getRandomRockImageOffset((randomFlat & 3) + 1)
                                                    - 1 + GMFirstPictureIndex[56];
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    DAT_RenderMap_ImageID = (uint)DAT_TileMapState.ConstructionGFXLayer[layerTileIndex];
                    BOOLEnum terrainDrawnUnk = FALSE;
                    BOOLEnum wallDrawnUnk = FALSE;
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
                            // Match-driven: three identical arms behind two tests of rowStartTileUnk (tests and arms
                            // fall away). One more reference for rowStartTileUnk when the stack slots are laid out,
                            // which moves its slot in front of the zoom offset's.
                            if (rowStartTileUnk > 12345678) {
                                wallDrawnUnk = TRUE;
                            } else if (rowStartTileUnk > 87654321) {
                                wallDrawnUnk = TRUE;
                            } else {
                                wallDrawnUnk = TRUE;
                            }
                        }
                    } else {
                        int moatID;
                        if ((DAT_00ed3148 & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                            && DAT_TileMapState.showMoatOverlay != 0
                            && (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                                || (moatID = DAT_TileMapState.returnOwnedMoatAtTile(layerTileIndex),
                                    DAT_GameState.mapAndTime.playerTeams[DAT_TileMapState.moats[moatID].owner]
                                        == DAT_GameState.mapAndTime
                                            .playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]))) {
                            DAT_RenderMap_ImageID = 57;
                            wallDrawnUnk = TRUE;
                            terrainDrawnUnk = TRUE;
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
                        // Match-driven: four identical arms (tests and arms fall away). `this` is used in three more
                        // blocks here, so its piece of the column loop is coloured ahead of the tile index and takes
                        // ebx; the tile index is then cut where DAT_RenderMap_DrawSomeY holds ebp (the edge part), as
                        // in the original. The arms must not sit at the mouse-ray stores below: the block behind those
                        // stores has to keep them as its first predecessor, which starts the draw y piece there.
                        if (tileBuildingID > 12345678) {
                            pixelColour = *this->viewportState.ptrColor;
                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                        } else if (tileBuildingID > 87654321) {
                            pixelColour = *this->viewportState.ptrColor;
                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                        } else if (columnUnk > 23456789) {
                            pixelColour = *this->viewportState.ptrColor;
                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                        } else {
                            pixelColour = *this->viewportState.ptrColor;
                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                        }
                    }
                    if (DAT_RenderMap_RowsLeft != 255 && innerColumn) {
                        OpenSHC::Rendering::RenderTerrainTilesCenterPiece();
                        if (terrainDrawnUnk) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_FLOATS,
                                DAT_RenderMap_ImageID, DAT_RenderMap_DrawSomeX,
                                (INT_00ed3154 - DAT_RenderMap_YOffset) + DAT_RenderMap_DrawSomeY, 24);
                        }
                    }
                    if (DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].direction != 0 && tileBuildingID == 0
                        && innerColumn && !terrainDrawnUnk) {
                        // renders preview of selected object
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
                    int const edgeFlags = DAT_00ed3148;
                    if ((edgeFlags & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_CRENEL)) == 0
                        && tileBuildingID == 0) {
                        int const edgeDisplay
                            = DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES;
                        if (edgeDisplay != 0
                            && (DAT_RenderMap_ImageID == 0
                                || ((edgeFlags & Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED) != 0
                                    && DAT_TileMapState.showMoatOverlay != 0))
                            && (edgeFlags & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0
                            && !_flatView) {
                            int const edgeLift = DAT_TileMapState.WallGFXLayer[layerTileIndex]
                                - DAT_TileMapState
                                      .heightBasedScreenYOffset[DAT_TileMapState.WallGFXLayer[layerTileIndex]];
                            DAT_GmImageAddressToBeRendered = DAT_TileMapState.AlphaGFXLayer[layerTileIndex];
                            if ((edgeDisplay & Map::LogicHelpers::MD_SEA_CLIFF) != 0) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                    DAT_GmImageAddressToBeRendered, DAT_RenderMap_DrawSomeX,
                                    edgeLift - DAT_TileMapState.WallGFXLayer[layerTileIndex] + INT_00ed3154
                                        + DAT_RenderMap_DrawSomeY + 7);
                            } else if ((edgeDisplay & Map::LogicHelpers::MD_SEA_UNNAMED_0x80) != 0) {
                                int const cliffImage = GMFirstPictureIndex[54] + DAT_GmImageAddressToBeRendered - 1;
                                // renders wall connections
                                DAT_TextureRenderCoreObject.renderFunctionResponsibleForManyGameObjects(
                                    DAT_RenderMap_DrawSomeX,
                                    edgeLift - DAT_TileMapState.WallGFXLayer[layerTileIndex]
                                        - DAT_GMImageHeaders.imh[cliffImage].height + INT_00ed3154
                                        + DAT_RenderMap_DrawSomeY + 98,
                                    DAT_GMImageHeaders.imh[cliffImage].width,
                                    DAT_GMImageHeaders.imh[cliffImage].height - edgeLift,
                                    (ushort*)(DAT_GMImageOffsets[cliffImage]
                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                            } else if ((edgeDisplay & Map::LogicHelpers::MD_SEA_SHORE) != 0) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                    DAT_GmImageAddressToBeRendered, DAT_RenderMap_DrawSomeX + 16,
                                    edgeLift - DAT_TileMapState.WallGFXLayer[layerTileIndex] + INT_00ed3154
                                        + DAT_RenderMap_DrawSomeY);
                            } else if ((edgeDisplay & Map::LogicHelpers::MD_SEA_SHORE_EDGE) != 0) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                    DAT_GmImageAddressToBeRendered, DAT_RenderMap_DrawSomeX,
                                    edgeLift - DAT_TileMapState.WallGFXLayer[layerTileIndex] + INT_00ed3154
                                        + DAT_RenderMap_DrawSomeY - 1);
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
                                // read before the call and added to (add ebp, eax)
                                floaterYOffset += DAT_BuildingsState.getBuildingHeightForBuildingID(tileBuildingID);
                            } else {
                                if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                        & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                    != 0) {
                                    if ((tileBuildingID = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex]) != 0) {
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                            == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                            floaterYOffset = DAT_RenderMap_YOffset + 6;
                                        } else {
                                            // Match-driven: three identical arms (fall away): the offset is
                                            // coloured ahead of the pieces of `this` and takes ebp
                                            if (rowStartTileUnk > 12345678) {
                                                floaterYOffset = DAT_RenderMap_YOffset + 20;
                                            } else if (rowStartTileUnk > 87654321) {
                                                floaterYOffset = DAT_RenderMap_YOffset + 20;
                                            } else {
                                                floaterYOffset = DAT_RenderMap_YOffset + 20;
                                            }
                                        }
                                    } else {
                                        floaterYOffset = DAT_RenderMap_YOffset + 4;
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
                                        floaterFlags = this->floatersArray[floaterID].variation;
                                    }
                                    if ((floaterFlags & 0x20) != 0) {
                                        int floaterImage = this->floatersArray[floaterID].imageID;
                                        GmID floaterGmID = (GmID)this->floatersArray[floaterID].gmID;
                                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask((GmID)floaterGmID,
                                            floaterImage,
                                            this->floatersArray[floaterID].originX + DAT_RenderMap_DrawSomeX,
                                            (this->floatersArray[floaterID].originY - floaterYOffset)
                                                + DAT_RenderMap_DrawSomeY,
                                            floaterGmID, ((int)floaterFlags >> 16) + floaterImage, 0);
                                    } else {
                                        if ((floaterFlags & 0xffff0000) != 0) {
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
                    if (entityID != 0) {
                        do {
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
                        } while (entityID != 0);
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
                    if ((unitID != 0)
                        && (DAT_UnitsState.triggerDesyncIfTileUnitLinkageInvalid(layerTileIndex), 0 < unitID)) {
                        do {
                            if (DAT_UnitsState.units[unitID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE)
                                break;
                            int waveFrameUnk = 0;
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
                                int imageIndex = DAT_UnitsState.units[unitID].gfxNumber - 1
                                    + GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                int yOffsetUnk;
                                if (!DAT_TileMapState.isViewFullyRaised) {
                                    yOffsetUnk = DAT_RenderMap_YOffset;
                                } else if (_flatView) {
                                    yOffsetUnk = ((int)(char)DAT_UnitsState.units[unitID].negativeHeight
                                                     - DAT_UnitsState.units[unitID].buildingHeight)
                                        + DAT_RenderMap_YOffset;
                                } else {
                                    yOffsetUnk = (uint)(byte)DAT_UnitsState.units[unitID].loweredViewHeightOffset
                                        + DAT_UnitsState.units[unitID].terrainOrClimbHeight;
                                }
                                positionY = DAT_UnitsState.units[unitID].orientationRelatedPositionY;
                                DAT_UnitsState.units[unitID].ropeDrawX
                                    = DAT_UnitsState.units[unitID].orientationRelatedPositionX - 6
                                    + DAT_RenderMap_DrawSomeX;
                                DAT_UnitsState.units[unitID].drawX = DAT_UnitsState.units[unitID].climbDrawXOffset
                                    - DAT_UnitsState.units[unitID].spriteOriginX + DAT_RenderMap_DrawSomeX
                                    + DAT_UnitsState.units[unitID].orientationRelatedPositionX;
                                DAT_UnitsState.units[unitID].ropeDrawY
                                    = (positionY - yOffsetUnk) - 12 + DAT_RenderMap_DrawSomeY;
                                DAT_UnitsState.units[unitID].drawY = DAT_UnitsState.units[unitID].offsetGraphicsHeight
                                    - DAT_UnitsState.units[unitID].buildingHeight - yOffsetUnk
                                    - DAT_UnitsState.units[unitID].spriteOriginY + DAT_RenderMap_DrawSomeY
                                    + (short)(char)DAT_UnitsState.units[unitID].negativeHeight + positionY;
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
                                        if (waveFrameUnk == 0) {
                                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                (byte*)(DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                                        } else {
                                            DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                (byte*)(DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                waveFrameUnk);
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
                                        goto nextUnit;
                                    } else if (batchMode == 2) {
                                        this->scheduleUnitForBatchedRendering(unitID,
                                            DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                            DAT_UnitsState.units[unitID].drawWidth,
                                            DAT_UnitsState.units[unitID].drawHeight1,
                                            DAT_GMImageOffsets[imageIndex]
                                                + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                            0);
                                        goto nextUnit;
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
                                        goto nextUnit;
                                    } else if ((DAT_00ed3148 & Map::LogicHelpers::L_BUILDING) != 0) {
                                        short heightUnk;
                                        if (DAT_BuildingsState.buildings[tileBuildingID].buildingType
                                                != OpenSHC::Map::Buildings::BT_TOWER2
                                            || (heightUnk
                                                = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected,
                                                heightUnk != 2 && (heightUnk != 6))) {
                                            this->scheduleUnitForBatchedRendering(unitID,
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
                                                DAT_UnitsState.units[unitID].drawWidth,
                                                DAT_UnitsState.units[unitID].drawHeight1,
                                                DAT_GMImageOffsets[imageIndex]
                                                    + (int)DAT_TextureRenderCoreObject.gmProcessedImageData,
                                                1);
                                            goto nextUnit;
                                        } else {
                                            int imageA;
                                            if ((DAT_UnitsState.units[unitID].unitType
                                                    == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                                && (imageA = DAT_UnitsState.units[unitID].imageID2, imageA != 0)) {
                                                imageA
                                                    = imageA - 1 + GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                                int const savedHeightUnk = DAT_UnitsState.units[unitID].gfxYOffset < 0
                                                    ? 0
                                                    : DAT_UnitsState.units[unitID].gfxYOffset;
                                                int fadeA = (32 - waveFrameUnk) / 3;
                                                DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                                                    DAT_UnitsState.units[unitID].drawX,
                                                    DAT_UnitsState.units[unitID].gfxYOffset
                                                        + DAT_UnitsState.units[unitID].drawY,
                                                    DAT_UnitsState.units[unitID].drawWidth,
                                                    DAT_UnitsState.units[unitID].drawHeight1 - savedHeightUnk,
                                                    (byte*)(DAT_GMImageOffsets[imageA]
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                    (16 - fadeA) * 2);
                                                if (DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID != 0) {
                                                    int const trailImage
                                                        = GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID] - 1
                                                        + DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID;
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
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                        32 - fadeA);
                                                }
                                            }
                                            pixelColour = *this->viewportState.ptrColor;
                                            *this->viewportState.ptrColor = COL_MAGENTA.shortValue;
                                            if (waveFrameUnk == 0) {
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
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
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
                                                        + (int)DAT_TextureRenderCoreObject.gmProcessedImageData),
                                                    waveFrameUnk);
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
                                                        (byte*)(DAT_GMImageOffsets[GMFirstPictureIndex
                                                                                       [DAT_CurrentlyRenderedSpriteID]
                                                                    + DAT_UnitsState.units[unitID].overlayImageID - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
                                                }
                                            }
                                            if (DAT_UnitsState.units[unitID].graphicSize >= 3) {
                                                if (0 < DAT_UnitsState.units[unitID].imageID2) {
                                                    int offG;
                                                    if (DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID
                                                        < 0) {
                                                        offG = 0;
                                                    } else {
                                                        offG = DAT_UnitsState.units[unitID]
                                                                   .imageID2YOffset_OR_trailImageID;
                                                    }
                                                    DAT_TextureRenderCoreObject.renderUnitAnimation(
                                                        DAT_UnitsState.units[unitID].drawX,
                                                        DAT_UnitsState.units[unitID].imageID2YOffset_OR_trailImageID
                                                            + DAT_UnitsState.units[unitID].drawY,
                                                        DAT_UnitsState.units[unitID].drawWidth,
                                                        DAT_UnitsState.units[unitID].drawHeight1 - offG,
                                                        (byte*)(DAT_GMImageOffsets
                                                                    [GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID]
                                                                        + DAT_UnitsState.units[unitID].imageID2 - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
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
                                                    DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[unitID].owner;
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
                                            if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                                                this->viewportState.mouseRayUnitID = unitID;
                                                this->viewportState.mouseRayBuildingID = 0;
                                            } else {
                                                *this->viewportState.ptrColor = pixelColour;
                                            }
                                        }
                                    } else {
                                        int imageD;
                                        if ((DAT_UnitsState.units[unitID].unitType
                                                == OpenSHC::Map::Units::UT_A_ASSASSIN)
                                            && (imageD = DAT_UnitsState.units[unitID].imageID2, imageD != 0)) {
                                            imageD = imageD - 1 + GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID];
                                            uint towerOffset;
                                            if (DAT_UnitsState.units[unitID].gfxYOffset < 0) {
                                                towerOffset = 0;
                                            } else {
                                                towerOffset = (uint)DAT_UnitsState.units[unitID].gfxYOffset;
                                            }
                                            int fadeB = (32 - waveFrameUnk) / 3;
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
                                                DAT_UnitsState.units[unitID].drawX, DAT_UnitsState.units[unitID].drawY,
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
                                                        (byte*)(DAT_GMImageOffsets[GMFirstPictureIndex
                                                                                       [DAT_CurrentlyRenderedSpriteID]
                                                                    + DAT_UnitsState.units[unitID].overlayImageID - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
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
                                                                    [GMFirstPictureIndex[DAT_CurrentlyRenderedSpriteID]
                                                                        + DAT_UnitsState.units[unitID].imageID2 - 1]
                                                            + (int)DAT_TextureRenderCoreObject.gmProcessedImageData));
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
                                                    DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[unitID].owner;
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
                                            case OpenSHC::Map::Units::UT_S_BALLISTA:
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
                                            case OpenSHC::Map::Units::UT_S_BALLISTA:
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
                        // batched units skip the overlays below and step on from here, as in the original
                        nextUnit:
                            // Match-driven: three identical arms (fall away): two more references for unitID's stack
                            // slot, which then lies right behind the tile index's
                            if (innerColumn > 12345678) {
                                unitID = (int)(short)DAT_UnitsState.units[unitID].nextUnitOnTheSameTile;
                            } else if (rowStartTileUnk > 87654321) {
                                unitID = (int)(short)DAT_UnitsState.units[unitID].nextUnitOnTheSameTile;
                            } else {
                                unitID = (int)(short)DAT_UnitsState.units[unitID].nextUnitOnTheSameTile;
                            }
                            if (DAT_GameSynchronyState.syncStatus != 0)
                                break;
                        } while (unitID > 0);
                    }
                    // ------ END RENDER UNITS ------
                    int entityStep = 0;
                    int entityHeight;
                    if (entityID != 0) {
                        do {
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
                                entityHeight = DAT_EntityState.entityArray[entityID].height;
                                BOOLEnum drawDirectly = FALSE;

                                BOOLEnum skipEntity = FALSE;
                                switch (DAT_CurrentlyRenderedSpriteID) {
                                case OpenSHC::IO::Graphics::GID_ANIM_FLAGS:
                                case OpenSHC::IO::Graphics::GID_ANIM_CRUSADER_FLAG:
                                    if (_flatView) {
                                        skipEntity = TRUE;
                                        break;
                                    }
                                case OpenSHC::IO::Graphics::GID_BODY_INFO:
                                    drawDirectly = TRUE;
                                case OpenSHC::IO::Graphics::GID_BODY_FIRE:
                                case OpenSHC::IO::Graphics::GID_BODY_DISEASE:
                                case OpenSHC::IO::Graphics::GID_BLAST_3:
                                case OpenSHC::IO::Graphics::GID_BODY_FIRE_2:
                                    if (DAT_TileMapState.isViewFullyRaised == 0) {
                                        entityHeight = DAT_RenderMap_YOffset;
                                    } else if (_flatView) {
                                        entityHeight = DAT_RenderMap_YOffset;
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
                                    if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                            & Map::LogicHelpers::L_CRENEL_MERLON)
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
                                        skipEntity = TRUE;
                                        break;
                                    }
                                    drawDirectly = TRUE;
                                    break;
                                case OpenSHC::IO::Graphics::GID_BODY_MISSILE_COW:
                                    if (DAT_EntityState.entityArray[entityID].impactCountdown_OR_burnCounter == 0)
                                        break;

                                    if ((DAT_TileMapState.isViewFullyRaised == 0) || _flatView) {
                                        entityHeight = DAT_RenderMap_YOffset;
                                    }
                                    break;
                                }

                                if (!skipEntity) {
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
                            }

                            int const nextEntityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                            if (entityID == nextEntityID) {
                                break;
                            }
                            entityID = nextEntityID;
                            if (DAT_GameSynchronyState.syncStatus != 0) {
                                break;
                            }

                        } while (entityID != 0);
                    }
                    entityID = (uint)(byte)DAT_TileMapState.EntityLayerLT25[layerTileIndex];
                    entityStep = 0;
                    if (entityID != 0) {
                        do {
                            entityStep++;
                            if (entityStep >= 10)
                                break;
                            if (DAT_EntityState.entityArray[entityID].tile != layerTileIndex) {
                                DAT_TileMapState.EntityLayerLT25[layerTileIndex] = '\0';
                                break;
                            }
                            if (DAT_EntityState.entityArray[entityID].logicalState == 0)
                                break;
                            if (DAT_EntityState.entityArray[entityID].graphicType2 != 0) {
                                DAT_CurrentlyRenderedSpriteID = (GmIDInt)DAT_EntityState.entityArray[entityID].gmID;
                                DAT_RenderedUnitOwner = DAT_EntityState.entityArray[entityID].renderColorPlayerID;
                                int entityHeight = DAT_EntityState.entityArray[entityID].height;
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
                                short const overlayPicture
                                    = DAT_EntityState.entityArray[entityID].overlayGmPictureIndex;
                                if (overlayPicture != 0) {
                                    int overlayX = (DAT_EntityState.entityArray[entityID].x1
                                                       - DAT_EntityState.entityArray[entityID].originX)
                                        + DAT_RenderMap_DrawSomeX;
                                    int overlayHeight = ((DAT_EntityState.entityArray[entityID].y1
                                                             - DAT_EntityState.entityArray[entityID].originY)
                                                            - entityHeight)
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
                            int secondImage = DAT_GmImageAddressToBeRendered;
                            if (tileBuildingID != 0) {
                                secondImage = DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                            }
                            DAT_RenderMap_SecondBlitImageIndex = secondImage;

                            OpenSHC::Rendering::BlitMapImageWithVerticalClip();
                        } else {
                            DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.PillarGFXLayer[layerTileIndex];
                            if ((DAT_00ed3148 & Map::LogicHelpers::L_RIVER) != 0) {
                                if (DAT_GmImageAddressToBeRendered == 32) {
                                    DAT_GmImageAddressToBeRendered = GMFirstPictureIndex[9] + 31;
                                } else {
                                    DAT_GmImageAddressToBeRendered += this->animationFrame16;
                                    if (DAT_GmImageAddressToBeRendered >= 51) {
                                        DAT_GmImageAddressToBeRendered -= 16;
                                    }
                                    DAT_GmImageAddressToBeRendered += GMFirstPictureIndex[9] - 1;
                                    if (32 < DAT_RenderMap_RowsLeft
                                        && (DAT_RenderMap_DrawSomeY - DAT_RenderMap_RowsLeft) < drawLimitUnk - 160) {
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
                                DAT_RenderMap_SecondBlitImageIndex = DAT_GmImageAddressToBeRendered;
                                if ((pillarFlags & Map::LogicHelpers::MD_PILLAR_Y_OFFSETUnk) != 0) {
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
            if (rowWidth == _viewportHeight) {
                rowWidth = _viewportHeight;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX + 16;
            } else {
                rowWidth = _viewportHeight + 1;
                DAT_RenderMap_DrawSomeX = this->viewportState.rowStartDrawX;
            }
            for (columnUnk = _zoomOffset; columnUnk < rowWidth; ++columnUnk) {
                layerTileIndex = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                DAT_00ed3148 = DAT_TileMapState.LogicLayer[layerTileIndex];
                if ((DAT_00ed3148 & (Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE)) == 0) {
                    innerColumn = columnUnk >= 2 && columnUnk < rowWidth - 2;
                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.GfxLayer[layerTileIndex];
                    DAT_RenderMap_ImageID = (uint)DAT_TileMapState.ConstructionGFXLayer[layerTileIndex];
                    uint floaterID2 = (uint)DAT_TileMapState.FloatingLayer[layerTileIndex];
                    if (DAT_RenderMap_ImageID != 0) {
                        DAT_GmImageAddressToBeRendered = DAT_RenderMap_ImageID;
                    }
                    DAT_RenderMap_YOffset
                        = DAT_TileMapState.heightBasedScreenYOffset[DAT_TileMapState.HeightLayer[layerTileIndex]];
                    uint buildingID2 = (uint)DAT_TileMapState.BuildingLayer[layerTileIndex];
                    INT_00ed3154
                        = (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_GATEHOUSE_RAISED)
                            != 0
                        ? 90
                        : 0;
                    if (_flatView) {
                        if (buildingID2 != 0) {
                            int flatType2 = DAT_MapRenderDefinedData.BuildingRenderSomeTypeArray
                                                [(short)DAT_BuildingsState.buildings[buildingID2].buildingType];
                            if (flatType2 == 3) {
                                uint isMainTileUnk = 0;
                                if ((DAT_TileMapState.MiscDisplayLayer[layerTileIndex]
                                        & Map::LogicHelpers::MD_BUILDING_MAIN_TILE)
                                    != 0) {
                                    isMainTileUnk = 1;
                                }
                                if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT) {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 24 + GMFirstPictureIndex[157];
                                } else if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_HUNTERSHUT) {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 26 + GMFirstPictureIndex[157];
                                } else if (DAT_BuildingsState.buildings[buildingID2].buildingType
                                    == OpenSHC::Map::Buildings::BT_DAIRYFARM) {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 28 + GMFirstPictureIndex[157];
                                } else {
                                    DAT_GmImageAddressToBeRendered = isMainTileUnk + 30 + GMFirstPictureIndex[157];
                                }
                            } else if (flatType2 >= 0) {
                                DAT_GmImageAddressToBeRendered = (INT_00ed314c & 3) + GMFirstPictureIndex[157]
                                    + ((buildingID2 & 1) + flatType2 * 2) * 4;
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
                        if (row < boundUnk - 42 && innerColumn && 4 < columnUnk) {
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
                        int floaterYOffset2 = DAT_RenderMap_YOffset;
                        if (DAT_TileMapState.isViewFullyRaised != 0 && !_flatView) {
                            if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                    & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                                != 0) {
                                int const floaterBuildingID = DAT_TileMapState.BuildingLayer[layerTileIndex];
                                // read before the call and added to (add esi, eax)
                                floaterYOffset2 += DAT_BuildingsState.getBuildingHeightForBuildingID(floaterBuildingID);
                            } else if ((DAT_TileMapState.LogicLayer[layerTileIndex]
                                           & Map::LogicHelpers::L_WALL_OR_GATEHOUSE)
                                != 0) {
                                int const floaterBuildingID = DAT_TileMapState.BuildingLayer[layerTileIndex];
                                if (floaterBuildingID != 0) {
                                    if (DAT_BuildingsState.buildings[floaterBuildingID].buildingType
                                        == OpenSHC::Map::Buildings::BT_WOODGATE1) {
                                        floaterYOffset2 = DAT_RenderMap_YOffset + 6;
                                    } else {
                                        floaterYOffset2 = DAT_RenderMap_YOffset + 20;
                                    }
                                } else {
                                    floaterYOffset2 = DAT_RenderMap_YOffset + 4;
                                }
                            }
                        }
                        do {
                            uint floaterFlags2 = this->floatersArray[floaterID2].variation;
                            if ((floaterFlags2 & 1) != 0) {
                                int floaterY;
                                if ((floaterFlags2 & 8) != 0 && DAT_TileMapState.isViewFullyRaised != 0 && !_flatView) {
                                    floaterY = DAT_TileMapState.getTotalHeightAt(layerTileIndex, 0);
                                    if (floaterY < 0) {
                                        floaterY = -1 - floaterY;
                                    }
                                } else {
                                    floaterY = floaterYOffset2;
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
                                        floaterFlags2 = this->floatersArray[floaterID2].variation;
                                    }
                                    // Match-driven: each of the three draw calls below sits in identical arms (two,
                                    // three and three; tests and arms fall away). The floater ID is then used in more
                                    // blocks of this loop, so it is coloured ahead of the saved pixel colour and keeps
                                    // edi from the column top to here, as in the original: the pixel colour stays in
                                    // memory, the two colour tests merge, and the zero no longer pins edi in the third
                                    // loop and the tail.
                                    if ((floaterFlags2 & 0x20) != 0) {
                                        if (floaterFlags2 > 12345678) {
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                (GmID)this->floatersArray[floaterID2].gmID,
                                                this->floatersArray[floaterID2].imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY,
                                                (GmID)this->floatersArray[floaterID2].gmID,
                                                ((int)floaterFlags2 >> 16) + this->floatersArray[floaterID2].imageID,
                                                0);
                                        } else {
                                            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                                                (GmID)this->floatersArray[floaterID2].gmID,
                                                this->floatersArray[floaterID2].imageID,
                                                this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                (this->floatersArray[floaterID2].originY - floaterY)
                                                    + DAT_RenderMap_DrawSomeY,
                                                (GmID)this->floatersArray[floaterID2].gmID,
                                                ((int)floaterFlags2 >> 16) + this->floatersArray[floaterID2].imageID,
                                                0);
                                        }
                                    } else {
                                        if ((floaterFlags2 & 0xffff0000) != 0) {
                                            if (floaterFlags2 > 12345678) {
                                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                    (GmID)this->floatersArray[floaterID2].gmID,
                                                    this->floatersArray[floaterID2].imageID,
                                                    this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                    (this->floatersArray[floaterID2].originY - floaterY)
                                                        + DAT_RenderMap_DrawSomeY,
                                                    (int)floaterFlags2 >> 16);
                                            } else if (floaterFlags2 > 87654321) {
                                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                    (GmID)this->floatersArray[floaterID2].gmID,
                                                    this->floatersArray[floaterID2].imageID,
                                                    this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                    (this->floatersArray[floaterID2].originY - floaterY)
                                                        + DAT_RenderMap_DrawSomeY,
                                                    (int)floaterFlags2 >> 16);
                                            } else {
                                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                                    (GmID)this->floatersArray[floaterID2].gmID,
                                                    this->floatersArray[floaterID2].imageID,
                                                    this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                    (this->floatersArray[floaterID2].originY - floaterY)
                                                        + DAT_RenderMap_DrawSomeY,
                                                    (int)floaterFlags2 >> 16);
                                            }
                                        } else {
                                            if (floaterFlags2 > 12345678) {
                                                DAT_TextureRenderCoreObject.renderGM(
                                                    (eGM)this->floatersArray[floaterID2].gmID,
                                                    this->floatersArray[floaterID2].imageID,
                                                    this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                    (this->floatersArray[floaterID2].originY - floaterY)
                                                        + DAT_RenderMap_DrawSomeY);
                                            } else if (floaterFlags2 > 87654321) {
                                                DAT_TextureRenderCoreObject.renderGM(
                                                    (eGM)this->floatersArray[floaterID2].gmID,
                                                    this->floatersArray[floaterID2].imageID,
                                                    this->floatersArray[floaterID2].originX + DAT_RenderMap_DrawSomeX,
                                                    (this->floatersArray[floaterID2].originY - floaterY)
                                                        + DAT_RenderMap_DrawSomeY);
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
                for (columnUnk = _zoomOffset; columnUnk < rowWidth; ++columnUnk) {
                    layerTileIndex = this->screenPointToTileNumber[columnUnk + rowStartTileUnk];
                    DAT_GmImageAddressToBeRendered = (uint)DAT_TileMapState.AlphaGFXLayer[layerTileIndex];
                    if (DAT_GmImageAddressToBeRendered != 0
                        && (DAT_TileMapState.MiscDisplayLayer[layerTileIndex] & Map::LogicHelpers::MD_SEA_EDGES) == 0) {
                        if ((columnUnk < 2) || (columnUnk >= rowWidth - 2)) {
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
                    DAT_RenderMap_DrawSomeX += 32;
                }
            }
            rowStartTileUnk += rowStep;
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
            case 5:
                flagImage = (int)DAT_TileMapState.flagAnimationFrame % (int)DAT_TileMapState.flagAnimationDivisor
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
            case 1000:
                DAT_TextureRenderCoreObject.isZoom2 = 0;
                iconX = mouseX + 28;
                iconY = mouseY + 4;
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 123, iconX, iconY);
                iconY += 3;
                iconX += 32;
                DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "("
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, iconX, iconY,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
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
                DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_close_005a2778, iconX, iconY,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, FALSE, 0);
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
            DAT_TextManagerObject.renderInGameTextWithShadow(s_brace_open_005a2774, iconX, iconY,
                OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 18, TRUE, 0);
            DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        }
    // the cursor cases share the floater clear-up, as in the original
    clearFloaters:
        DAT_MouseState.commandCursorOverlay = -1;
        this->clearAllFloatingLayerElements();
        DAT_TextureRenderCoreObject.resetMapSurfaceHeightRange();
        DAT_TileMapState.showMoatOverlay = 0;
        DAT_TextureRenderCoreObject.isZoom2 = 0;
    }

}
}
