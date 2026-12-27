#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_GmImageAddressToBeRendered.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::Game::GameMode2;
    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::Map::MapType2;
    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::UI::Enums::MenuViewType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E3D10
    // FUNCTION: STRONGHOLDCRUSADER 0x004E3980
    void ViewportRenderState::renderGmOverlayBuilding(int tileIndex, int xUnk, int yUnk, int param_4)
    {
        // the mine offsets and two armory slots share a variable each: the original keeps them in the same stack slots
        int slot;
        int mineOffsetXOrImage9Slot = 0;
        int mineOffsetYOrOverlaySlot = 0;
        DAT_RenderedUnitOwner = DAT_BuildingsState.buildings[tileIndex].renderColorPlayerID;
        if (DAT_BuildingsState.buildings[tileIndex].displayOwnerFlag != 0) {
            int frame;
            if (DAT_BuildingsState.buildings[tileIndex].tickRelatedVisuallyActiveIndicator <= 0) {
                frame = 32;
            } else if (DAT_BuildingsState.buildings[tileIndex].tickRelatedVisuallyActiveIndicator >= 5) {
                frame = 32;
            } else {
                frame = 32 - DAT_BuildingsState.buildings[tileIndex].tickRelatedVisuallyActiveIndicator * 32 / 5;
            }
            if (frame == 32) {
                frame = 0;
            }
            if (DAT_BuildingsState.buildings[tileIndex].buildingType == OpenSHC::Map::Buildings::BT_CAMPGROUND) {
                if (DAT_BuildingsState.buildings[tileIndex].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    int const y = (yUnk
                                      - DAT_TextureRenderCoreObject
                                          .gmFileHeaderColorpaletteArray[OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC]
                                          .originY)
                        - 89;
                    int const x = (xUnk
                                      - DAT_TextureRenderCoreObject
                                          .gmFileHeaderColorpaletteArray[OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC]
                                          .originX)
                        - 5;
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC,
                        DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, x, y,
                        OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC,
                        DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 + 101, 0);
                }
            } else {
                if (DAT_TileMapState.disableElevationRendering != 0) {
                    return;
                }
                switch (DAT_BuildingsState.buildings[tileIndex].buildingType) {
                case OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 39, yUnk - 103);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_WOODCUTTER;
                    DAT_GmImageAddressToBeRendered = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        int const width
                            = DAT_GMImageHeaders.imh[DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1]
                                  .width;
                        int const height
                            = DAT_GMImageHeaders.imh[DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1]
                                  .height;
                        byte* const pixels = DAT_TextureRenderCoreObject.gmProcessedImageData
                            + DAT_GMImageOffsets[DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1];
                        DAT_TextureRenderCoreObject.renderUnitAnimation(xUnk - 35, yUnk - 57, width, height, pixels);
                    }
                    DAT_GmImageAddressToBeRendered = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        int const width
                            = DAT_GMImageHeaders.imh[DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2]
                                  .width;
                        int const height
                            = DAT_GMImageHeaders.imh[DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2]
                                  .height;
                        byte* const pixels = DAT_TextureRenderCoreObject.gmProcessedImageData
                            + DAT_GMImageOffsets[DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2];
                        DAT_TextureRenderCoreObject.renderUnitAnimation(xUnk - 56, yUnk - 70, width, height, pixels);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_INN:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 69, yUnk - 149);
                    }
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_INN;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        int const y = DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk;
                        int const x = DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk;
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, x, y);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        int const y = DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk;
                        int const x = DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk;
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, x, y);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        int const y = DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk;
                        int const x = DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk;
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, x, y);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        int const y = DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk;
                        int const x = DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk;
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, x, y);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CHOPPINGBLOCK:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_CHOPPING_BLOCK;
                    DAT_RenderedUnitOwner = 0;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_CHOPPING_BLOCK,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 35, yUnk - 76);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_OILSMELTER:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk + 3, yUnk - 125);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_BOILED_OIL;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_OIL_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 35, yUnk - 62);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 > 122) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_OIL_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 35, yUnk - 102);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_OIL_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 35, yUnk - 100);
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_QUARRY:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 38, yUnk - 60);
                    }
                    DAT_RenderedUnitOwner = 1;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_QUARRY;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk + 12, yUnk - 140);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 49, yUnk - 136);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 32, yUnk - 107);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 95, yUnk - 111);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_DRAWBRIDGE:
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk + 7, yUnk - 124);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 51, yUnk - 126);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_IRONMINE:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 39, yUnk - 33);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_IRON_MINER;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 0) {
                            mineOffsetXOrImage9Slot = -31;
                            mineOffsetYOrOverlaySlot = -88;
                        } else if (DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 1
                            || DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 2) {
                            mineOffsetYOrOverlaySlot = -157;
                            mineOffsetXOrImage9Slot = -26;
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2,
                                mineOffsetXOrImage9Slot + xUnk, mineOffsetYOrOverlaySlot + yUnk);
                        } else {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_IRON_MINER,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2,
                                mineOffsetXOrImage9Slot + xUnk, mineOffsetYOrOverlaySlot + yUnk,
                                DAT_BuildingsState.buildings[tileIndex].smelterBlendStrength);
                        }
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 31, yUnk - 89);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk - 23, yUnk - 54);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        int offsetX;
                        int offsetY;
                        if (DAT_BuildingsState.buildings[tileIndex].state == 0) {
                            offsetX = -35;
                            offsetY = -70;
                        } else if (DAT_BuildingsState.buildings[tileIndex].state == 1) {
                            offsetX = -35;
                            offsetY = -56;
                        } else if (DAT_BuildingsState.buildings[tileIndex].state == 2) {
                            offsetX = -35;
                            offsetY = -70;
                        } else if (DAT_BuildingsState.buildings[tileIndex].state == 3) {
                            offsetX = -35;
                            offsetY = -78;
                        } else if (DAT_BuildingsState.buildings[tileIndex].state == 4) {
                            offsetX = -35;
                            offsetY = -89;
                        } else if (DAT_BuildingsState.buildings[tileIndex].state == 5) {
                            offsetX = -35;
                            offsetY = -89;
                        } else {
                            offsetX = -51;
                            offsetY = -70;
                        }
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, offsetX + xUnk,
                            offsetY + yUnk);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 51, yUnk - 84);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_PITCHRIG:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk + 12, yUnk - 80);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_HUNTERSHUT:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 86);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_HUNTER;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_HUNTER_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 35, yUnk - 60);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_MILL: {
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 38, yUnk - 114);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_WINDMILL;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_WINDMILL_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 78, yUnk - 259);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_WINDMILL,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 78, yUnk - 259,
                            frame);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_WINDMILL_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 78, yUnk - 208);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_WINDMILL_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 89, yUnk - 292);
                    }
                    break;
                }
                case OpenSHC::Map::Buildings::BT_BAKERY:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 123);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_BAKER;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_WORKSHOP_BAKER_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 20, yUnk - 95);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_SMOKE_30X30;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SMOKE_30X30,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 4, yUnk - 140, 16);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_BREWERY:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 123);
                    }
                    DAT_RenderedUnitOwner = 2;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_BREWER;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_WORKSHOP_BREW_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 60, yUnk - 68);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_SMOKE_30X30;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SMOKE_30X30,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk + 7, yUnk - 124, 16);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_BLACKSMITH:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 123);
                    }
                    DAT_RenderedUnitOwner = 2;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_BLACKSMITH;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_WORKSHOP_SMITH_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 35, yUnk - 73);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_SMOKE_30X30;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SMOKE_30X30,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk + 3, yUnk - 124, 16);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_POLETURNER:
                case OpenSHC::Map::Buildings::BT_TANNER:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 128);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_FLETCHER:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 130);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_ARMOURER:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 137);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_WHEATFARM:
                case OpenSHC::Map::Buildings::BT_HOPFARM:
                case OpenSHC::Map::Buildings::BT_APPLEFARM:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 55, yUnk - 109);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_DAIRYFARM:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 55, yUnk - 109);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FARMER;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_FARMER,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 35, yUnk - 81,
                                DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FARMER_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 35, yUnk - 81);
                        }
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_FARMER,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 35, yUnk - 81,
                                DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FARMER_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 35, yUnk - 81);
                        }
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FARMER_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 35, yUnk - 81);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FARMER_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 35, yUnk - 81);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_STABLES:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 18, yUnk - 99);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_STABLES;
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 < 38) {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 80,
                                    yUnk - 107, DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 80,
                                    yUnk - 107);
                            }
                        } else {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 80,
                                    yUnk - 107, DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 103,
                                    yUnk - 100);
                            }
                        }
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 < 38) {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 58, yUnk - 96,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 58,
                                    yUnk - 96);
                            }
                        } else {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 58, yUnk - 96,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 81,
                                    yUnk - 83);
                            }
                        }
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 < 38) {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 36, yUnk - 85,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 36,
                                    yUnk - 85);
                            }
                        } else {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 36, yUnk - 85,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 55,
                                    yUnk - 74);
                            }
                        }
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 < 38) {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 14, yUnk - 74,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 14,
                                    yUnk - 74);
                            }
                            // the second image of the pair
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, 38, xUnk - 13, yUnk - 73,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, 38, xUnk - 2, yUnk - 73);
                            }
                        } else {
                            if (DAT_BuildingsState.buildings[tileIndex].renderBlendStrength != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 14, yUnk - 74,
                                    DAT_BuildingsState.buildings[tileIndex].renderBlendStrength);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_STABLE_ANIMS,
                                    DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 33,
                                    yUnk - 63);
                            }
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_GRANARY: {
                    for (slot = 0; slot < 16; ++slot) {
                        if (DAT_BuildingsState.buildings[tileIndex].tileRefs[slot] == param_4) {
                            break;
                        }
                    }
                    // size and position have names here: folded into the calls, the armory's sums change their order
                    if ((DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) && (slot == 0)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) && (slot == 1)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 != 0) && (slot == 2)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage6 != 0) && (slot == 3)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage6 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage6, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) && (slot == 4)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) && (slot == 5)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage4 != 0) && (slot == 6)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage4 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage4, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9 != 0) && (slot == 7)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) && (slot == 8)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3 != 0) && (slot == 9)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage7 != 0) && (slot == 10)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage7 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage7, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) && (slot == 11)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].overlayImageID - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage5 != 0) && (slot == 12)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage5 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage5, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8 != 0) && (slot == 13)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].flagSlot.overlayImage != 0) && (slot == 14)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].flagSlot.overlayImage - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].flagSlot.overlayImage, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage10 != 0) && (slot == 15)) {
                        int const imageIndex = GMFirstPictureIndex[OpenSHC::IO::Graphics::GID_ANIM_GOODS]
                            + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage10 - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const halfWidth = width / 2;
                        int const height = DAT_GMImageHeaders.imh[imageIndex].height;
                        int const y = (yUnk - height) - 5;
                        int const x = (xUnk - halfWidth) + 15;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage10, x, y, frame);
                    }
                    break;
                }
                case OpenSHC::Map::Buildings::BT_ARMORY: {
                    for (slot = 0; slot < 16; ++slot) {
                        if (DAT_BuildingsState.buildings[tileIndex].tileRefs[slot] == param_4) {
                            break;
                        }
                    }
                    int image3Slot = 0;
                    int image1Slot = 0;
                    mineOffsetXOrImage9Slot = 0;
                    mineOffsetYOrOverlaySlot = 0;
                    int flagSlot = 0;
                    switch (DAT_TileMapState.mapOrientation) {
                    case OpenSHC::Map::Enums::MO_NORTH:
                        image1Slot = 5;
                        flagSlot = 0;
                        image3Slot = 7;
                        mineOffsetXOrImage9Slot = 13;
                        mineOffsetYOrOverlaySlot = 15;
                        break;
                    case OpenSHC::Map::Enums::MO_EAST:
                        image1Slot = 4;
                        flagSlot = 3;
                        image3Slot = 6;
                        mineOffsetXOrImage9Slot = 12;
                        mineOffsetYOrOverlaySlot = 14;
                        break;
                    case OpenSHC::Map::Enums::MO_SOUTH:
                        image1Slot = 0;
                        flagSlot = 15;
                        image3Slot = 2;
                        mineOffsetXOrImage9Slot = 8;
                        mineOffsetYOrOverlaySlot = 10;
                        break;
                    case OpenSHC::Map::Enums::MO_WEST:
                        flagSlot = 12;
                        image1Slot = 1;
                        image3Slot = 3;
                        mineOffsetXOrImage9Slot = 9;
                        mineOffsetYOrOverlaySlot = 11;
                    }
                    int shownImage;
                    if (slot == image1Slot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    } else if (slot == image3Slot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3;
                    } else if (slot == mineOffsetXOrImage9Slot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9;
                    } else if (slot == mineOffsetYOrOverlaySlot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    } else {
                        shownImage = 0;
                    }
                    GmID overlayGmID;
                    int offsetX;
                    int offsetY;
                    if (shownImage < 32) {
                        overlayGmID = OpenSHC::IO::Graphics::GID_ANIM_SHIELDS;
                        offsetY = DAT_TextureRenderCoreObject
                                      .gmFileHeaderColorpaletteArray[OpenSHC::IO::Graphics::GID_ANIM_SHIELDS]
                                      .originY;
                        offsetX = -10;
                    } else {
                        overlayGmID = OpenSHC::IO::Graphics::GID_ANIM_GOODS;
                        offsetY = 0;
                        offsetX = 0;
                    }
                    DAT_CurrentlyRenderedSpriteID = overlayGmID;
                    DAT_RenderedUnitOwner = 0;
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) && (slot == image1Slot)) {
                        int const imageIndex = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1
                            + GMFirstPictureIndex[overlayGmID] - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const y = (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY;
                        int const x = (xUnk - width / 2) + 15 + offsetX;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            overlayGmID, DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3 != 0) && (slot == image3Slot)) {
                        int const imageIndex = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3
                            + GMFirstPictureIndex[overlayGmID] - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const y = (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY;
                        int const x = (xUnk - width / 2) + 15 + offsetX;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            overlayGmID, DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9 != 0)
                        && (slot == mineOffsetXOrImage9Slot)) {
                        int const imageIndex = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9
                            + GMFirstPictureIndex[overlayGmID] - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const y = (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY;
                        int const x = (xUnk - width / 2) + 15 + offsetX;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            overlayGmID, DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9, x, y, frame);
                    }
                    if ((DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0)
                        && (slot == mineOffsetYOrOverlaySlot)) {
                        int const imageIndex = DAT_BuildingsState.buildings[tileIndex].overlayImageID
                            + GMFirstPictureIndex[overlayGmID] - 1;
                        int const width = DAT_GMImageHeaders.imh[imageIndex].width;
                        int const y = (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY;
                        int const x = (xUnk - width / 2) + 15 + offsetX;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            overlayGmID, DAT_BuildingsState.buildings[tileIndex].overlayImageID, x, y, frame);
                    }
                    if (param_4 == DAT_BuildingsState.buildings[tileIndex].tileRefs[flagSlot]) {
                        DAT_RenderedUnitOwner = DAT_BuildingsState.buildings[tileIndex].renderColorPlayerID;
                        DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8, xUnk - 38, yUnk - 136);
                            break;
                        }
                    }
                    break;
                }
                case OpenSHC::Map::Buildings::BT_STONEKEEP:
                    if ((DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0)
                        && (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0)) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 96, yUnk - 143);
                        break;
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_STRONGHOLD:
                    if ((DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0)
                        && (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0)) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 159, yUnk - 298);
                        break;
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 7, yUnk - 193);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 96, yUnk - 193);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk + 3, yUnk - 91);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 51, yUnk - 91);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_GATE,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk + 17, yUnk - 94);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_GATE,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2, xUnk - 86, yUnk - 94);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk + 5, yUnk - 178);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 64, yUnk - 177);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 13, yUnk - 83);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk - 35, yUnk - 83);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_GATE,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk, yUnk - 88);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_GATE,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2, xUnk - 70, yUnk - 88);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_WOODGATE1:
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk + 3, yUnk - 110);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2, xUnk - 32, yUnk - 106);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 32, yUnk - 70);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4, xUnk + 8, yUnk - 71);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk + 17, yUnk - 55);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2, xUnk - 21, yUnk - 55);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER1:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 33, yUnk - 320);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2, xUnk - 34, yUnk - 379);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER2:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 48, yUnk - 194);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 41, yUnk - 147);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk - 2, yUnk - 140);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER3:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                            /*
                              crenellations
                             */

                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 63, yUnk - 225);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 41, yUnk - 150);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk + 13, yUnk - 147);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER4:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 77, yUnk - 246);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 57, yUnk - 154);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk + 15, yUnk - 150);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 != 0) {
                            /*
                              roof
                             */

                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2, xUnk - 77, yUnk - 315);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3, xUnk - 77, yUnk - 276);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER5:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, xUnk - 76, yUnk - 260);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3, xUnk - 50, yUnk - 157);
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 != 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS,
                                DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1, xUnk + 16, yUnk - 151);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_MARKETPLACE:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 39, yUnk - 106);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CHAPEL:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 38, yUnk - 124);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CHURCH:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 9, yUnk - 151);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CATHEDRAL:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 13, yUnk - 202);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_APOTHECARY:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk + 5, yUnk - 177);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_ENGINEERSGUILD:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 51, yUnk - 114);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TUNNELERSGUILD:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 54, yUnk - 119);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_MERCENARYPOST:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 107);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_BARRACKS:
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (DAT_BuildingsState.buildings[tileIndex].overlayImageID != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID, xUnk - 37, yUnk - 117);
                    }
                    break;
                }
            }
        }
        int markerYOffset = 0;
        int barYOffset = 0;
        int const buildingHeight
            = DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType];
        if (buildingHeight == 0) {
            markerYOffset = DAT_BuildingsState.buildings[tileIndex].widthOrHeight << 5;
            barYOffset = DAT_BuildingsState.buildings[tileIndex].widthOrHeight << 4;
        }
        if (((DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU)
                && (tileIndex == DAT_BuildingsState.menuSelectedBuildingID))
            || ((tileIndex == DAT_BuildingsState.selectedBuildingID)
                && (DAT_BuildingsState.selectedBuildingUID == DAT_BuildingsState.buildings[tileIndex].uid))) {
            if (DAT_BuildingsState.buildings[tileIndex].maxHealth != 0) {
                if (DAT_BuildingsState.buildings[tileIndex].buildingType != OpenSHC::Map::Buildings::BT_MANORHOUSE
                    && DAT_BuildingsState.buildings[tileIndex].buildingType != OpenSHC::Map::Buildings::BT_STONEKEEP
                    && DAT_BuildingsState.buildings[tileIndex].buildingType != OpenSHC::Map::Buildings::BT_STRONGHOLD
                    && DAT_BuildingsState.buildings[tileIndex].buildingType != OpenSHC::Map::Buildings::BT_KEEPFOUR
                    && DAT_BuildingsState.buildings[tileIndex].buildingType != OpenSHC::Map::Buildings::BT_KEEPFIVE
                    && DAT_BuildingsState.buildings[tileIndex].buildingType != OpenSHC::Map::Buildings::BT_CAMPGROUND) {
                    int const healthImage = DAT_DirectionAlgorithmState.computeHealthPercentage(
                                                DAT_BuildingsState.buildings[tileIndex].currentHealth,
                                                DAT_BuildingsState.buildings[tileIndex].maxHealth)
                        / 10;
                    switch (DAT_BuildingsState.buildings[tileIndex].buildingType) {
                    case OpenSHC::Map::Buildings::BT_TOWER2:
                        barYOffset += 80;
                        break;
                    case OpenSHC::Map::Buildings::BT_TOWER3:
                    case OpenSHC::Map::Buildings::BT_TOWER4:
                        barYOffset += 90;
                        break;
                    case OpenSHC::Map::Buildings::BT_TOWER5:
                        barYOffset += 100;
                        break;
                    case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                        barYOffset += 30;
                        break;
                    case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                        barYOffset += 20;
                        break;
                    case OpenSHC::Map::Buildings::BT_SIEGETOWER_PLACED:
                        barYOffset -= 30;
                        break;
                    }
                    if (healthImage >= 0 && healthImage <= 10) {
                        if ((DAT_BuildingsState.buildings[tileIndex].buildingType
                                == OpenSHC::Map::Buildings::BT_GRANARY)
                            || (DAT_BuildingsState.buildings[tileIndex].buildingType
                                == OpenSHC::Map::Buildings::BT_ARMORY)) {
                            for (slot = 0; slot < 16; ++slot) {
                                if (DAT_BuildingsState.buildings[tileIndex].tileRefs[slot] == param_4) {
                                    break;
                                }
                            }
                            if (((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_NORTH) && (slot == 15))
                                || ((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_EAST) && (slot == 12))
                                || ((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) && (slot == 0))
                                || ((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_WEST) && (slot == 3))) {
                                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS, healthImage + 17,
                                    xUnk + 4, yUnk - buildingHeight - barYOffset - 12);
                            }
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS, healthImage + 17,
                                xUnk + 4, yUnk - buildingHeight - barYOffset - 12);
                        }
                    }
                }
            }
        }
        if ((DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_CUSTOM_MAP)
            || (DAT_MapPropertiesState.SEC_U3_MapType2_1 != OpenSHC::Map::MT_SIEGE)) {
            if (DAT_BuildingsState.buildings[tileIndex].sleeping) {
                int const animationTick = (DAT_TileMapState.cursorOverlayAnimationFrame - 1) % 8;
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC,
                    animationTick + 203, xUnk - 35,
                    yUnk - DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType]
                        - barYOffset - 42,
                    OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC, animationTick + 211, 0);
            } else if (DAT_BuildingsState.buildings[tileIndex].currentlyNeededEmployeeCount != 0
                && DAT_GameCore.showMissingWorkerIcons != 0) {
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                    DAT_TileMapState.cursorOverlayAnimationFrame + 280, xUnk - 35,
                    yUnk - DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType]
                        - barYOffset - 42,
                    OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 296, 0);
            }
        }
        if (DAT_BuildingsState.buildings[tileIndex].targetMarker == OpenSHC::Map::Buildings::Enums::BTM_UNIT_TARGET) {
            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                DAT_TileMapState.cursorOverlayAnimationFrame, xUnk - 35,
                yUnk - DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType]
                    - markerYOffset - 42,
                OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 16, 0);
            DAT_BuildingsState.buildings[tileIndex].targetMarker = OpenSHC::Map::Buildings::Enums::BTM_NONE;
        } else if (DAT_BuildingsState.buildings[tileIndex].targetMarker
            == OpenSHC::Map::Buildings::Enums::BTM_ENGINEER_TARGET) {
            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                DAT_TileMapState.cursorOverlayAnimationFrame + 116, xUnk - 35,
                yUnk - DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType]
                    - markerYOffset - 42,
                OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 132, 0);
            DAT_BuildingsState.buildings[tileIndex].targetMarker = OpenSHC::Map::Buildings::Enums::BTM_NONE;
        }
    }

}
}
