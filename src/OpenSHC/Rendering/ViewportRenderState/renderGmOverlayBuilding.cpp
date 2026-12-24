#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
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

// The compiler intrinsic _ReadWriteBarrier() emits no code and makes the optimiser assume that memory may have
// changed. The health bar below uses it to get the original's six separate loads of the building type.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Dead zero-initialised locals: each takes one symbol number in the compiler front end and no code. c2 orders the
// operands of a sum by a hash of the symbol number (FactCanonSort: number * 32 for a local, wrapping at 0x800), so
// the armory's offsetX / offsetY sort behind the xUnk / yUnk parameters only when their numbers are 0x800 and up.
#define SYMBOL_PAD_1(name) int name = 0;
#define SYMBOL_PAD_4(name) SYMBOL_PAD_1(name##a) SYMBOL_PAD_1(name##b) SYMBOL_PAD_1(name##c) SYMBOL_PAD_1(name##d)
#define SYMBOL_PAD_16(name) SYMBOL_PAD_4(name##a) SYMBOL_PAD_4(name##b) SYMBOL_PAD_4(name##c) SYMBOL_PAD_4(name##d)
#define SYMBOL_PAD_64(name) SYMBOL_PAD_16(name##a) SYMBOL_PAD_16(name##b) SYMBOL_PAD_16(name##c) SYMBOL_PAD_16(name##d)
#define SYMBOL_PAD_256(name) SYMBOL_PAD_64(name##a) SYMBOL_PAD_64(name##b) SYMBOL_PAD_64(name##c) SYMBOL_PAD_64(name##d)

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::Game::GameMode2;
    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::Map::MapType2;
    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::Map::Buildings::BuildingTypeShort;
    using OpenSHC::UI::Enums::MenuViewType;

    // FUNCTION: STRONGHOLDCRUSADER 0x004E3980
    void ViewportRenderState::renderGmOverlayBuilding(int tileIndex, int xUnk, int yUnk, int param_4)
    {
        // declared ahead of their first assignment: folding them in changes the code (each one measured)
        short activeTicks;
        BuildingTypeShort buildingType;
        int image;
        int frame;
        GmID overlayGmID;
        eGM gmID;
        GmID maskGmID;
        // the mine offsets and two armory slots share a variable each, as in the original: one each, 75.2% -> 74.5%
        int mineOffsetXOrImage9Slot;
        int mineOffsetYOrOverlaySlot;
        int image1Slot;
        int image3Slot;
        int flagSlot;
        int slot;

        mineOffsetXOrImage9Slot = 0;
        mineOffsetYOrOverlaySlot = 0;
        DAT_RenderedUnitOwner = DAT_BuildingsState.buildings[tileIndex].renderColorPlayerID;
        if (DAT_BuildingsState.buildings[tileIndex].displayOwnerFlag != 0) {
            activeTicks = DAT_BuildingsState.buildings[tileIndex].tickRelatedVisuallyActiveIndicator;
            if (activeTicks <= 0) {
                frame = 32;
            } else if (activeTicks >= 5) {
                frame = 32;
            } else {
                frame = 32 - activeTicks * 32 / 5;
            }
            if (frame == 32) {
                frame = 0;
            }
            buildingType = DAT_BuildingsState.buildings[tileIndex].buildingType;
            if (buildingType == OpenSHC::Map::Buildings::BT_CAMPGROUND) {
                if (DAT_BuildingsState.buildings[tileIndex].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC, frame,
                        (xUnk - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[85].originX) - 5,
                        (yUnk - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[85].originY) - 89,
                        OpenSHC::IO::Graphics::GID_FLOAT_POP_CIRC, frame + 101, 0);
                }
            } else {
                if (DAT_TileMapState.disableElevationRendering != 0) {
                    return;
                }
                switch (buildingType) {
                case OpenSHC::Map::Buildings::BT_WOODCUTTERSHUT:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 39, yUnk - 103);
                    }
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_WOODCUTTER;
                    DAT_GmImageAddressToBeRendered = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (DAT_GmImageAddressToBeRendered != 0) {
                        DAT_TextureRenderCoreObject.renderUnitAnimation(xUnk - 35, yUnk - 57,
                            DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].width,
                            DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].height,
                            DAT_TextureRenderCoreObject.gmProcessedImageData
                                + DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered]);
                    }
                    DAT_GmImageAddressToBeRendered = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (DAT_GmImageAddressToBeRendered != 0) {
                        DAT_TextureRenderCoreObject.renderUnitAnimation(xUnk - 56, yUnk - 70,
                            DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].width,
                            DAT_GMImageHeaders.imh[DAT_GmImageAddressToBeRendered].height,
                            DAT_TextureRenderCoreObject.gmProcessedImageData
                                + DAT_GMImageOffsets[DAT_GmImageAddressToBeRendered]);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_INN:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 69, yUnk - 149);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_INN;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN, frame,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN, frame,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN, frame,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_ANIM_INN, frame,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetX + xUnk,
                            DAT_BuildingsState.buildings[tileIndex].spriteOffetY + yUnk);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CHOPPINGBLOCK:
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_CHOPPING_BLOCK;
                    DAT_RenderedUnitOwner = 0;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_CHOPPING_BLOCK, frame, xUnk - 35, yUnk - 76);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_OILSMELTER:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk + 3, yUnk - 125);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_BOILED_OIL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_OIL_ANIMS, frame, xUnk - 35, yUnk - 62);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        if (frame > 122) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_OIL_ANIMS, frame, xUnk - 35, yUnk - 102);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_OIL_ANIMS, frame, xUnk - 35, yUnk - 100);
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_QUARRY:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 38, yUnk - 60);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 1;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_QUARRY;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS, frame, xUnk + 12, yUnk - 140);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS, frame, xUnk - 49, yUnk - 136);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS, frame, xUnk - 32, yUnk - 107);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_QUARRY_ANIMS, frame, xUnk - 95, yUnk - 111);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_DRAWBRIDGE:
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 7, yUnk - 124);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 51, yUnk - 126);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_IRONMINE:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 39, yUnk - 33);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_IRON_MINER;
                    if (frame != 0) {
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 0) {
                            mineOffsetXOrImage9Slot = -31;
                            mineOffsetYOrOverlaySlot = -88;
                        } else if (DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 1
                            || DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 2) {
                            mineOffsetYOrOverlaySlot = -157;
                            mineOffsetXOrImage9Slot = -26;
                        }
                        if (DAT_BuildingsState.buildings[tileIndex].extraAnimationState1 == 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_MINE_ANIMS, frame,
                                mineOffsetXOrImage9Slot + xUnk, mineOffsetYOrOverlaySlot + yUnk);
                        } else {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_IRON_MINER,
                                frame, mineOffsetXOrImage9Slot + xUnk, mineOffsetYOrOverlaySlot + yUnk,
                                DAT_BuildingsState.buildings[tileIndex].smelterBlendStrength);
                        }
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_MINE_ANIMS, frame, xUnk - 31, yUnk - 89);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_MINE_ANIMS, frame, xUnk - 23, yUnk - 54);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (frame != 0) {
                        short const minerState = DAT_BuildingsState.buildings[tileIndex].state;
                        int offsetX;
                        int offsetY;
                        if (minerState == 0) {
                            offsetX = -35;
                            offsetY = -70;
                        } else if (minerState == 1) {
                            offsetX = -35;
                            offsetY = -56;
                        } else if (minerState == 2) {
                            offsetX = -35;
                            offsetY = -70;
                        } else if (minerState == 3) {
                            offsetX = -35;
                            offsetY = -78;
                        } else if (minerState == 4) {
                            offsetX = -35;
                            offsetY = -89;
                        } else if (minerState == 5) {
                            offsetX = -35;
                            offsetY = -89;
                        } else {
                            offsetX = -51;
                            offsetY = -70;
                        }
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_MINE_ANIMS, frame, offsetX + xUnk, offsetY + yUnk);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_MINE_ANIMS, frame, xUnk - 51, yUnk - 84);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_PITCHRIG:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk + 12, yUnk - 80);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_HUNTERSHUT:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 86);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_HUNTER;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_HUNTER_ANIMS, frame, xUnk - 35, yUnk - 60);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_MILL: {
                    int millImage = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (millImage != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, millImage, xUnk - 38, yUnk - 114);
                    }
                    millImage = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_WINDMILL;
                    if (millImage != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_WINDMILL_ANIMS, millImage, xUnk - 78, yUnk - 259);
                    }
                    millImage = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (millImage != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_ANIM_WINDMILL, millImage, xUnk - 78, yUnk - 259, frame);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_WINDMILL_ANIMS, frame, xUnk - 78, yUnk - 208);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_WINDMILL_ANIMS, frame, xUnk - 89, yUnk - 292);
                    }
                    break;
                }
                case OpenSHC::Map::Buildings::BT_BAKERY:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 123);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = 66;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_WORKSHOP_BAKER_ANIMS, frame, xUnk - 20, yUnk - 95);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_SMOKE_30X30;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SMOKE_30X30, frame, xUnk - 4, yUnk - 140, 16);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_BREWERY:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 123);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 2;
                    DAT_CurrentlyRenderedSpriteID = 51;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_WORKSHOP_BREW_ANIMS, frame, xUnk - 60, yUnk - 68);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_SMOKE_30X30;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SMOKE_30X30, frame, xUnk + 7, yUnk - 124, 16);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_BLACKSMITH:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 123);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 2;
                    DAT_CurrentlyRenderedSpriteID = 58;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_WORKSHOP_SMITH_ANIMS, frame, xUnk - 35, yUnk - 73);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_SMOKE_30X30;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SMOKE_30X30, frame, xUnk + 3, yUnk - 124, 16);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_POLETURNER:
                case OpenSHC::Map::Buildings::BT_TANNER:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 128);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_FLETCHER:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 130);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_ARMOURER:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 137);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_WHEATFARM:
                case OpenSHC::Map::Buildings::BT_HOPFARM:
                case OpenSHC::Map::Buildings::BT_APPLEFARM:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 55, yUnk - 109);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_DAIRYFARM:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 55, yUnk - 109);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FARMER;
                    if (frame != 0) {
                        short const blend = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                        if (blend != 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_ANIM_FARMER, frame, xUnk - 35, yUnk - 81, blend);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_FARMER_ANIMS, frame, xUnk - 35, yUnk - 81);
                        }
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        short const blend = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                        if (blend != 0) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_ANIM_FARMER, frame, xUnk - 35, yUnk - 81, blend);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_FARMER_ANIMS, frame, xUnk - 35, yUnk - 81);
                        }
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_FARMER_ANIMS, frame, xUnk - 35, yUnk - 81);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_FARMER_ANIMS, frame, xUnk - 35, yUnk - 81);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_STABLES:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = 189;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 18, yUnk - 99);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    DAT_RenderedUnitOwner = 0;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_STABLES;
                    if (frame != 0) {
                        short const blend = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                        if (frame < 38) {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 80, yUnk - 107, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 80, yUnk - 107);
                            }
                        } else {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 80, yUnk - 107, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 103, yUnk - 100);
                            }
                        }
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        short const blend = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                        if (frame < 38) {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 58, yUnk - 96, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 58, yUnk - 96);
                            }
                        } else {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 58, yUnk - 96, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 81, yUnk - 83);
                            }
                        }
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        short const blend = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                        if (frame < 38) {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 36, yUnk - 85, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 36, yUnk - 85);
                            }
                        } else {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 36, yUnk - 85, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 55, yUnk - 74);
                            }
                        }
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (frame != 0) {
                        short const blend = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                        if (frame < 38) {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 14, yUnk - 74, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 14, yUnk - 74);
                            }
                            // the second image of the pair
                            short const blend2 = DAT_BuildingsState.buildings[tileIndex].renderBlendStrength;
                            if (blend2 != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, 38, xUnk - 13, yUnk - 73, blend2);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, 38, xUnk - 2, yUnk - 73);
                            }
                        } else {
                            if (blend != 0) {
                                DAT_TextureRenderCoreObject.renderGMWithBlending(
                                    OpenSHC::IO::Graphics::GID_ANIM_STABLES, frame, xUnk - 14, yUnk - 74, blend);
                            } else {
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_STABLE_ANIMS, frame, xUnk - 33, yUnk - 63);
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
                    image = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if ((image != 0) && (slot == 0)) {
                        // the field, not image: the sum is then lea [image + first - 1] as in the original
                        int const imageIndex = GMFirstPictureIndex[28]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if ((image != 0) && (slot == 1)) {
                        int const imageIndex = GMFirstPictureIndex[28]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2;
                    if ((image != 0) && (slot == 2)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage6;
                    if ((image != 0) && (slot == 3)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage6 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage6,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if ((image != 0) && (slot == 4)) {
                        int const imageIndex = GMFirstPictureIndex[28]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if ((image != 0) && (slot == 5)) {
                        int const imageIndex = GMFirstPictureIndex[28]
                            + DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage4;
                    if ((image != 0) && (slot == 6)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage4 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage4,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9;
                    if ((image != 0) && (slot == 7)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    if ((image != 0) && (slot == 8)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3;
                    if ((image != 0) && (slot == 9)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage7;
                    if ((image != 0) && (slot == 10)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage7 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage7,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    if ((image != 0) && (slot == 11)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].overlayImageID - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].overlayImageID,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage5;
                    if ((image != 0) && (slot == 12)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage5 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage5,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8;
                    if ((image != 0) && (slot == 13)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].flagSlot.overlayImage;
                    if ((image != 0) && (slot == 14)) {
                        int const imageIndex = GMFirstPictureIndex[28]
                            + DAT_BuildingsState.buildings[tileIndex].flagSlot.overlayImage - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS,
                            DAT_BuildingsState.buildings[tileIndex].flagSlot.overlayImage,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage10;
                    if ((image != 0) && (slot == 15)) {
                        int const imageIndex
                            = GMFirstPictureIndex[28] + DAT_BuildingsState.buildings[tileIndex].extraOverlayImage10 - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_ANIM_GOODS, image,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 5, frame);
                    }
                    break;
                }
                case OpenSHC::Map::Buildings::BT_ARMORY: {
                    for (slot = 0; slot < 16; ++slot) {
                        if (DAT_BuildingsState.buildings[tileIndex].tileRefs[slot] == param_4) {
                            break;
                        }
                    }
                    // Three identical arms behind two tests of slot: the tests and two of the arms vanish in the late
                    // merge, but at register allocation slot is still referenced here, so its register piece runs from
                    // the loop to this block (loop counter in edx, one store behind the loop) as in the original.
                    if (slot == 12345678) {
                        image3Slot = 0;
                    } else if (slot == 12345679) {
                        image3Slot = 0;
                    } else {
                        image3Slot = 0;
                    }
                    image1Slot = 0;
                    mineOffsetXOrImage9Slot = 0;
                    mineOffsetYOrOverlaySlot = 0;
                    flagSlot = 0;
                    switch (DAT_TileMapState.mapOrientation) {
                    case 0:
                        image1Slot = 5;
                        flagSlot = 0;
                        image3Slot = 7;
                        mineOffsetXOrImage9Slot = 13;
                        mineOffsetYOrOverlaySlot = 15;
                        break;
                    case 2:
                        image1Slot = 4;
                        flagSlot = 3;
                        image3Slot = 6;
                        mineOffsetXOrImage9Slot = 12;
                        mineOffsetYOrOverlaySlot = 14;
                        break;
                    case 4:
                        image1Slot = 0;
                        flagSlot = 15;
                        image3Slot = 2;
                        mineOffsetXOrImage9Slot = 8;
                        mineOffsetYOrOverlaySlot = 10;
                        break;
                    case 6:
                        flagSlot = 12;
                        image1Slot = 1;
                        image3Slot = 3;
                        mineOffsetXOrImage9Slot = 9;
                        mineOffsetYOrOverlaySlot = 11;
                    }
                    int shownImage = 0;
                    if (slot == image1Slot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    } else if (slot == image3Slot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3;
                    } else if (slot == mineOffsetXOrImage9Slot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9;
                    } else if (slot == mineOffsetYOrOverlaySlot) {
                        shownImage = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    }
                    // 403 symbols in front of the offsets: offsetX = 0x800, offsetY = 0x801 (their numbers are taken at
                    // the first assignment, in the if / else below). The 132 behind them move the numbers of the
                    // temporaries, and renderMap (same unit) orders three groups of reloads by them: of 100 to 170 only
                    // 131 and 132 keep renderMap's code as it is.
                    SYMBOL_PAD_256(padA) SYMBOL_PAD_64(padB) SYMBOL_PAD_64(padC) SYMBOL_PAD_16(padD)
                    SYMBOL_PAD_1(padE) SYMBOL_PAD_1(padF) SYMBOL_PAD_1(padG)
                    int offsetX;
                    int offsetY;
                    // if / else with all three values in both arms, as in the original: the path on which no slot
                    // matched (shownImage 0) then jumps straight into the first arm
                    if (shownImage < 32) {
                        overlayGmID = OpenSHC::IO::Graphics::GID_ANIM_SHIELDS;
                        offsetX = -10;
                        offsetY = DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[104].originY;
                    } else {
                        overlayGmID = OpenSHC::IO::Graphics::GID_ANIM_GOODS;
                        offsetX = 0;
                        offsetY = 0;
                    }
                    SYMBOL_PAD_64(padH) SYMBOL_PAD_64(padI) SYMBOL_PAD_4(padJ)
                    DAT_CurrentlyRenderedSpriteID = overlayGmID;
                    int blendFrame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    DAT_RenderedUnitOwner = 0;
                    if ((blendFrame != 0) && (slot == image1Slot)) {
                        int const imageIndex = blendFrame + GMFirstPictureIndex[overlayGmID] - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(overlayGmID,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15 + offsetX,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3;
                    if ((image != 0) && (slot == image3Slot)) {
                        int const imageIndex = image + GMFirstPictureIndex[overlayGmID] - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(overlayGmID,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15 + offsetX,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9;
                    if ((image != 0) && (slot == mineOffsetXOrImage9Slot)) {
                        int const imageIndex = image + GMFirstPictureIndex[overlayGmID] - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(overlayGmID,
                            DAT_BuildingsState.buildings[tileIndex].extraOverlayImage9,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15 + offsetX,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY, frame);
                    }
                    image = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    if ((image != 0) && (slot == mineOffsetYOrOverlaySlot)) {
                        int const imageIndex = image + GMFirstPictureIndex[overlayGmID] - 1;
                        DAT_TextureRenderCoreObject.renderGMWithBlending(overlayGmID, image,
                            (xUnk - DAT_GMImageHeaders.imh[imageIndex].width / 2) + 15 + offsetX,
                            (yUnk - DAT_GMImageHeaders.imh[imageIndex].height) - 15 + offsetY, frame);
                    }
                    if (param_4 == DAT_BuildingsState.buildings[tileIndex].tileRefs[flagSlot]) {
                        DAT_RenderedUnitOwner = DAT_BuildingsState.buildings[tileIndex].renderColorPlayerID;
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage8;
                        DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 38, yUnk - 136);
                            break;
                        }
                    }
                    break;
                }
                case OpenSHC::Map::Buildings::BT_STONEKEEP:
                    if ((DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0)
                        && (frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, frame != 0)) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 96, yUnk - 143);
                        break;
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_STRONGHOLD:
                    if ((DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0)
                        && (frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1, frame != 0)) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 159, yUnk - 298);
                        break;
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 7, yUnk - 193);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 96, yUnk - 193);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 3, yUnk - 91);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 51, yUnk - 91);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_BODY_GATE, frame, xUnk + 17, yUnk - 94);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_BODY_GATE, frame, xUnk - 86, yUnk - 94);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 5, yUnk - 178);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 64, yUnk - 177);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 13, yUnk - 83);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 35, yUnk - 83);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_BODY_GATE, frame, xUnk, yUnk - 88);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_BODY_GATE, frame, xUnk - 70, yUnk - 88);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_WOODGATE1:
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 3, yUnk - 110);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite2;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 32, yUnk - 106);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 32, yUnk - 70);
                    }
                    frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite4;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 8, yUnk - 71);
                    }
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 17, yUnk - 55);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 21, yUnk - 55);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER1:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 33, yUnk - 320);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 34, yUnk - 379);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER2:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 48, yUnk - 194);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 41, yUnk - 147);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 2, yUnk - 140);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER3:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                        if (frame != 0) {
                            /*
                              crenellations
                             */

                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 63, yUnk - 225);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 41, yUnk - 150);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 13, yUnk - 147);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER4:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 77, yUnk - 246);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 57, yUnk - 154);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 15, yUnk - 150);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage2;
                        if (frame != 0) {
                            /*
                              roof
                             */

                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 77, yUnk - 315);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage3;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 77, yUnk - 276);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TOWER5:
                    if (DAT_BuildingsState.buildings[tileIndex].useOffsetGraphics == 0) {
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 76, yUnk - 260);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraAnimationSprite3;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk - 50, yUnk - 157);
                        }
                        frame = DAT_BuildingsState.buildings[tileIndex].extraOverlayImage1;
                        if (frame != 0) {
                            DAT_TextureRenderCoreObject.renderGM(
                                OpenSHC::DE::SHCDE::GM_CASTLE_ANIMS, frame, xUnk + 16, yUnk - 151);
                            break;
                        }
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_MARKETPLACE:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 39, yUnk - 106);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CHAPEL:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 38, yUnk - 124);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CHURCH:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 9, yUnk - 151);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_CATHEDRAL:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 13, yUnk - 202);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_APOTHECARY:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk + 5, yUnk - 177);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_ENGINEERSGUILD:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 51, yUnk - 114);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_TUNNELERSGUILD:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 54, yUnk - 119);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_MERCENARYPOST:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 107);
                    }
                    break;
                case OpenSHC::Map::Buildings::BT_BARRACKS:
                    frame = DAT_BuildingsState.buildings[tileIndex].overlayImageID;
                    DAT_CurrentlyRenderedSpriteID = OpenSHC::IO::Graphics::GID_ANIM_FLAG_SMALL;
                    if (frame != 0) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, frame, xUnk - 37, yUnk - 117);
                    }
                    break;
                }
            }
        }
        int barXOffset = 0;
        int barYOffset = 0;
        int const buildingHeight
            = DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType];
        if (buildingHeight == 0) {
            uint const buildingSize = DAT_BuildingsState.buildings[tileIndex].widthOrHeight;
            barXOffset = buildingSize << 5;
            barYOffset = buildingSize << 4;
        }
        if (((DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU)
                && (tileIndex == DAT_BuildingsState.menuSelectedBuildingID))
            || ((tileIndex == DAT_BuildingsState.selectedBuildingID)
                && (DAT_BuildingsState.selectedBuildingUID == DAT_BuildingsState.buildings[tileIndex].uid))) {
            short const maxHealth = DAT_BuildingsState.buildings[tileIndex].maxHealth;
            if (maxHealth != 0) {
                // The original loads the building type again for each of the six tests
                // (`movzx ecx, word [type]; cmp cx, K`). The barrier between the load and the compare keeps the
                // compiler from reusing the previous load and from folding the load into the compare.
                BuildingTypeShort healthBarType;
                if ((healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType, _ReadWriteBarrier(),
                        healthBarType != OpenSHC::Map::Buildings::BT_MANORHOUSE)
                    && (healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType, _ReadWriteBarrier(),
                        healthBarType != OpenSHC::Map::Buildings::BT_STONEKEEP)
                    && (healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType, _ReadWriteBarrier(),
                        healthBarType != OpenSHC::Map::Buildings::BT_STRONGHOLD)
                    && (healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType, _ReadWriteBarrier(),
                        healthBarType != OpenSHC::Map::Buildings::BT_KEEPFOUR)
                    && (healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType, _ReadWriteBarrier(),
                        healthBarType != OpenSHC::Map::Buildings::BT_KEEPFIVE)
                    && (healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType, _ReadWriteBarrier(),
                        healthBarType != OpenSHC::Map::Buildings::BT_CAMPGROUND)) {
                    int const healthImage = DAT_DirectionAlgorithmState.computeHealthPercentage(
                                                DAT_BuildingsState.buildings[tileIndex].currentHealth, maxHealth)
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
                        _ReadWriteBarrier();
                        healthBarType = DAT_BuildingsState.buildings[tileIndex].buildingType;
                        if ((healthBarType == OpenSHC::Map::Buildings::BT_GRANARY)
                            || (healthBarType == OpenSHC::Map::Buildings::BT_ARMORY)) {
                            int healthSlot;
                            for (healthSlot = 0; healthSlot < 16; ++healthSlot) {
                                if (DAT_BuildingsState.buildings[tileIndex].tileRefs[healthSlot] == param_4) {
                                    break;
                                }
                            }
                            if (((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_NORTH)
                                    && (healthSlot == 15))
                                || ((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_EAST)
                                    && (healthSlot == 12))
                                || ((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_SOUTH)
                                    && (healthSlot == 0))
                                || ((DAT_TileMapState.mapOrientation == OpenSHC::Map::Enums::MO_WEST)
                                    && (healthSlot == 3))) {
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
        short const bannerState = DAT_BuildingsState.buildings[tileIndex].targetMarker;
        if (bannerState == OpenSHC::Map::Buildings::Enums::BTM_UNIT_TARGET) {
            int const maskImage = DAT_TileMapState.cursorOverlayAnimationFrame + 16;
            int const overlayImage = DAT_TileMapState.cursorOverlayAnimationFrame;
            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW, overlayImage,
                xUnk - 35,
                yUnk - DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType]
                    - barXOffset - 42,
                OpenSHC::IO::Graphics::GID_FLOATS_NEW, maskImage, 0);
            DAT_BuildingsState.buildings[tileIndex].targetMarker = OpenSHC::Map::Buildings::Enums::BTM_NONE;
        } else if (bannerState == OpenSHC::Map::Buildings::Enums::BTM_ENGINEER_TARGET) {
            int const maskImage = DAT_TileMapState.cursorOverlayAnimationFrame + 132;
            int const overlayImage = DAT_TileMapState.cursorOverlayAnimationFrame + 116;
            DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW, overlayImage,
                xUnk - 35,
                yUnk - DAT_BuildingDefinedData.BuildingHeights[DAT_BuildingsState.buildings[tileIndex].buildingType]
                    - barXOffset - 42,
                OpenSHC::IO::Graphics::GID_FLOATS_NEW, maskImage, 0);
            DAT_BuildingsState.buildings[tileIndex].targetMarker = OpenSHC::Map::Buildings::Enums::BTM_NONE;
        }
    }

}
}
