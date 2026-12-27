#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/States/UnitStateShort.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"

#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_GMImageOffsets.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::DE::SHCDE::eGM;
    using OpenSHC::Game::GameMode;
    using OpenSHC::IO::Graphics::GmID;
    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::Map::Units::UnitTypeShort;
    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::Map::Units::States::UnitStateShort;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E7BA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004E7810
    void ViewportRenderState::renderUnits()
    {
        short graphicSize;
        int overlayX;
        int overlayY;

        this->unitBatchedRenderCounterUntil6++;
        int _renderBatchSize = 0;
        int _unitID = 0;
        int _imageID = 0;
        int _blendStrength = 0;
        int _gmID = 0;
        int _drawX = 0;
        int _drawY = 0;
        if (5 < this->unitBatchedRenderCounterUntil6) {
            this->unitBatchedRenderCounterUntil6 = 1;
        }
        if (this->unitBatchedRenderCounterUntil6 == 1) {
            _renderBatchSize = this->unitBatch1Count;
            this->unitBatch1Count = 0;
        } else if (this->unitBatchedRenderCounterUntil6 == 2) {
            _renderBatchSize = this->unitBatch2Count;
            this->unitBatch2Count = 0;
        } else if (this->unitBatchedRenderCounterUntil6 == 3) {
            _renderBatchSize = this->unitBatch3Count;
            this->unitBatch3Count = 0;
        } else if (this->unitBatchedRenderCounterUntil6 == 4) {
            _renderBatchSize = this->unitBatch4Count;
            this->unitBatch4Count = 0;
        } else if (this->unitBatchedRenderCounterUntil6 == 5) {
            _renderBatchSize = this->unitBatch5Count;
            this->unitBatch5Count = 0;
        }
        for (int _batchedUnitID = 0; _batchedUnitID < _renderBatchSize; _batchedUnitID++) {
            switch (this->unitBatchedRenderCounterUntil6) {
            case 1:
                _unitID = this->unitBatch1[_batchedUnitID].unitIDOrStatus;
                DAT_RenderedUnitOwner = this->unitBatch1[_batchedUnitID].ownerColor;
                DAT_CurrentlyRenderedSpriteID = this->unitBatch1[_batchedUnitID].spriteID;
                _imageID = this->unitBatch1[_batchedUnitID].imageID;
                _drawY = this->unitBatch1[_batchedUnitID].drawY;
                _drawX = this->unitBatch1[_batchedUnitID].drawX;
                _blendStrength = this->unitBatch1[_batchedUnitID].blendStrength;
                _gmID = this->unitBatch1[_batchedUnitID].gmID;
                break;
            case 2:
                _unitID = this->unitBatch2[_batchedUnitID].unitIDOrStatus;
                DAT_RenderedUnitOwner = this->unitBatch2[_batchedUnitID].ownerColor;
                DAT_CurrentlyRenderedSpriteID = this->unitBatch2[_batchedUnitID].spriteID;
                _imageID = this->unitBatch2[_batchedUnitID].imageID;
                _drawY = this->unitBatch2[_batchedUnitID].drawY;
                _drawX = this->unitBatch2[_batchedUnitID].drawX;
                _blendStrength = this->unitBatch2[_batchedUnitID].blendStrength;
                _gmID = this->unitBatch2[_batchedUnitID].gmID;
                break;
            case 3:
                _unitID = this->unitBatch3[_batchedUnitID].unitIDOrStatus;
                DAT_RenderedUnitOwner = this->unitBatch3[_batchedUnitID].ownerColor;
                DAT_CurrentlyRenderedSpriteID = this->unitBatch3[_batchedUnitID].spriteID;
                _imageID = this->unitBatch3[_batchedUnitID].imageID;
                _drawY = this->unitBatch3[_batchedUnitID].drawY;
                _drawX = this->unitBatch3[_batchedUnitID].drawX;
                _blendStrength = this->unitBatch3[_batchedUnitID].blendStrength;
                _gmID = this->unitBatch3[_batchedUnitID].gmID;
                break;
            case 4:
                _unitID = this->unitBatch4[_batchedUnitID].unitIDOrStatus;
                DAT_RenderedUnitOwner = this->unitBatch4[_batchedUnitID].ownerColor;
                DAT_CurrentlyRenderedSpriteID = this->unitBatch4[_batchedUnitID].spriteID;
                _imageID = this->unitBatch4[_batchedUnitID].imageID;
                _drawY = this->unitBatch4[_batchedUnitID].drawY;
                _drawX = this->unitBatch4[_batchedUnitID].drawX;
                _blendStrength = this->unitBatch4[_batchedUnitID].blendStrength;
                _gmID = this->unitBatch4[_batchedUnitID].gmID;
                break;
            case 5:
                _unitID = this->unitBatch5[_batchedUnitID].unitIDOrStatus;
                DAT_RenderedUnitOwner = this->unitBatch5[_batchedUnitID].ownerColor;
                DAT_CurrentlyRenderedSpriteID = this->unitBatch5[_batchedUnitID].spriteID;
                _imageID = this->unitBatch5[_batchedUnitID].imageID;
                _drawY = this->unitBatch5[_batchedUnitID].drawY;
                _drawX = this->unitBatch5[_batchedUnitID].drawX;
                _blendStrength = this->unitBatch5[_batchedUnitID].blendStrength;
                _gmID = this->unitBatch5[_batchedUnitID].gmID;
            }
            if (_unitID == -1) {
                if (_blendStrength < 0) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask((GmID)DAT_CurrentlyRenderedSpriteID, _imageID,
                        _drawX, _drawY, (GmID)(DAT_CurrentlyRenderedSpriteID), _gmID, -1 - _blendStrength);
                } else if (_blendStrength != 0) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        (GmID)DAT_CurrentlyRenderedSpriteID, _imageID, _drawX, _drawY, _blendStrength);
                } else {
                    DAT_TextureRenderCoreObject.renderGM((eGM)DAT_CurrentlyRenderedSpriteID, _imageID, _drawX, _drawY);
                }
            } else if (_unitID != 0) {
                ushort savedPixelColor = *this->viewportState.ptrColor;
                *this->viewportState.ptrColor = (ushort)COL_MAGENTA.shortValue;
                int _alpha = (int)(char)DAT_UnitsState.units[_unitID].disappearFadeAlphaCountdown;
                if (DAT_UnitsState.units[_unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN) {
                    if (DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[_unitID].owner]
                            != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                        && 120 < DAT_UnitsState.units[_unitID].assassinNearestEnemyMicroDistance
                        && (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                            || (DAT_UnitsState.units[_unitID].idleCounterUnk <= 2400))) {
                        _alpha = 32 - (32 - _alpha) / 2;
                    }
                    overlayX = DAT_UnitsState.units[_unitID].imageID2;
                    if (overlayX != 0) {
                        overlayY = (32 - _alpha) / 3;
                        DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(_drawX, _drawY, _imageID,
                            _blendStrength,
                            DAT_TextureRenderCoreObject.gmProcessedImageData
                                + DAT_GMImageOffsets[GMFirstPictureIndex[(int)DAT_CurrentlyRenderedSpriteID] + overlayX
                                    - 1],
                            (16 - overlayY) * 2);
                        graphicSize = DAT_UnitsState.units[_unitID].imageID2YOffset_OR_trailImageID;
                        if (graphicSize != 0) {
                            DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(_drawX, _drawY, _imageID,
                                _blendStrength,
                                DAT_TextureRenderCoreObject.gmProcessedImageData
                                    + DAT_GMImageOffsets[GMFirstPictureIndex[(int)DAT_CurrentlyRenderedSpriteID]
                                        + graphicSize - 1],
                                32 - overlayY);
                        }
                    }
                }
                if (_alpha != 0) {
                    DAT_TextureRenderCoreObject.renderUnitAnimationWithBlending(
                        _drawX, _drawY, _imageID, _blendStrength, (byte*)_gmID, _alpha);
                    if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                        this->viewportState.mouseRayUnitID = _unitID;
                        this->viewportState.mouseRayBuildingID = 0;
                    } else {
                        *this->viewportState.ptrColor = savedPixelColor;
                    }
                } else {
                    if (DAT_UnitsState.units[_unitID].graphicSize == 4) {
                        this->renderAssassinClimbingOverlay(_unitID);
                    }
                    graphicSize = DAT_UnitsState.units[_unitID].gfxYOffset;
                    if (graphicSize < 0) {
                        overlayX = 0;
                    } else {
                        overlayX = graphicSize;
                    }
                    DAT_TextureRenderCoreObject.renderUnitAnimation(
                        _drawX, graphicSize + _drawY, _imageID, _blendStrength - overlayX, (byte*)_gmID);
                    graphicSize = DAT_UnitsState.units[_unitID].graphicSize;
                    if (graphicSize != 4 && graphicSize >= 2) {
                        DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[_unitID].displayColorPlayerID;
                        DAT_CurrentlyRenderedSpriteID = DAT_UnitsState.units[_unitID].overlaySpriteID;
                        overlayX = DAT_UnitsState.units[_unitID].overlayImageID;
                        if (0 < overlayX) {
                            byte* const image = DAT_TextureRenderCoreObject.gmProcessedImageData
                                + DAT_GMImageOffsets[GMFirstPictureIndex[(int)DAT_CurrentlyRenderedSpriteID] + overlayX
                                    - 1];
                            graphicSize = DAT_UnitsState.units[_unitID].overlayImageYOffset;
                            if (graphicSize < 0) {
                                overlayY = 0;
                            } else {
                                overlayY = graphicSize;
                            }
                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                _drawX, graphicSize + _drawY, _imageID, _blendStrength - overlayY, image);
                        }
                    }
                    if (DAT_UnitsState.units[_unitID].graphicSize >= 3) {
                        overlayX = DAT_UnitsState.units[_unitID].imageID2;
                        if (0 < overlayX) {
                            byte* const image = DAT_TextureRenderCoreObject.gmProcessedImageData
                                + DAT_GMImageOffsets[GMFirstPictureIndex[(int)DAT_CurrentlyRenderedSpriteID] + overlayX
                                    - 1];
                            graphicSize = DAT_UnitsState.units[_unitID].imageID2YOffset_OR_trailImageID;
                            if (graphicSize < 0) {
                                overlayY = 0;
                            } else {
                                overlayY = graphicSize;
                            }
                            DAT_TextureRenderCoreObject.renderUnitAnimation(
                                _drawX, graphicSize + _drawY, _imageID, _blendStrength - overlayY, image);
                        }
                        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                            if ((DAT_UnitsState.units[_unitID].unitType == OpenSHC::Map::Units::UT_S_TOWER)
                                && (DAT_UnitsState.units[_unitID].dying == 0)) {
                                overlayX = _drawX;
                                overlayY = _drawY;
                                switch (DAT_UnitsState.units[_unitID].facingDirectionMapOrientationCorrected) {
                                case 0:
                                    overlayX = _drawX + 34;
                                    break;
                                case 1:
                                    overlayX = _drawX + 47;
                                    overlayY = _drawY - 12;
                                    break;
                                case 2:
                                    overlayX = _drawX + 75;
                                    overlayY = _drawY - 19;
                                    break;
                                case 3:
                                    overlayX = _drawX + 101;
                                    overlayY = _drawY - 10;
                                    break;
                                case 4:
                                    overlayX = _drawX + 112;
                                    overlayY = _drawY + 2;
                                    break;
                                case 5:
                                    overlayX = _drawX + 100;
                                    overlayY = _drawY + 20;
                                    break;
                                case 6:
                                    overlayX = _drawX + 70;
                                    overlayY = _drawY + 19;
                                    break;
                                case 7:
                                    overlayX = _drawX + 44;
                                    overlayY = _drawY + 23;
                                }
                                DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[_unitID].owner;
                                DAT_CurrentlyRenderedSpriteID = 189;
                                int const animationTick
                                    = (DAT_UnitsState.units[_unitID].fixedRng + DAT_GameState.mapAndTime.totalGameTicks)
                                    % 64;
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, animationTick / 2 + 1, overlayX, overlayY);
                            } else if ((DAT_UnitsState.units[_unitID].unitType
                                           == OpenSHC::Map::Units::UT_S_BATTERINGRAM)
                                && (DAT_UnitsState.units[_unitID].dying == 0)) {
                                overlayX = _drawX;
                                overlayY = _drawY;
                                switch (DAT_UnitsState.units[_unitID].facingDirectionMapOrientationCorrected) {
                                case 0:
                                case 1:
                                    overlayX = _drawX + 44;
                                    overlayY = _drawY - 20;
                                    break;
                                case 2:
                                    overlayX = _drawX + 49;
                                    overlayY = _drawY - 17;
                                    break;
                                case 3:
                                    overlayX = _drawX + 41;
                                    overlayY = _drawY - 15;
                                    break;
                                case 4:
                                    overlayX = _drawX + 34;
                                    overlayY = _drawY - 17;
                                    break;
                                case 5:
                                case 6:
                                    overlayX = _drawX + 32;
                                    overlayY = _drawY - 20;
                                    break;
                                case 7:
                                    overlayX = _drawX + 40;
                                    overlayY = _drawY - 23;
                                }
                                DAT_RenderedUnitOwner = (uint)DAT_UnitsState.units[_unitID].owner;
                                DAT_CurrentlyRenderedSpriteID = 189;
                                int const animationTick
                                    = (DAT_UnitsState.units[_unitID].fixedRng + DAT_GameState.mapAndTime.totalGameTicks)
                                    % 64;
                                DAT_TextureRenderCoreObject.renderGM(
                                    OpenSHC::DE::SHCDE::GM_ANIM_FLAG_SMALL, animationTick / 2 + 1, overlayX, overlayY);
                            }
                        }
                    }
                    if (*this->viewportState.ptrColor != (ushort)COL_MAGENTA.shortValue) {
                        this->viewportState.mouseRayUnitID = _unitID;
                        this->viewportState.mouseRayBuildingID = 0;
                    } else {
                        *this->viewportState.ptrColor = savedPixelColor;
                    }
                }
            } else {
                if ((_blendStrength & 4) != 0) {
                    if ((_blendStrength & 0x10) != 0) {
                        DAT_RenderedUnitOwner = 0;
                    } else {
                        DAT_RenderedUnitOwner = DAT_GameSynchronyState.currentPlayerSlotID;
                    }
                    DAT_CurrentlyRenderedSpriteID = _gmID;
                    if ((_blendStrength & 0x20) != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                            (GmID)_gmID, _imageID, _drawX, _drawY, (GmID)_gmID, (_blendStrength >> 16) + _imageID, 0);
                    } else if ((_blendStrength & 0xffff0000) != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            (GmID)_gmID, _imageID, _drawX, _drawY, _blendStrength >> 16);
                    } else {
                        DAT_TextureRenderCoreObject.renderGM((eGM)_gmID, _imageID, _drawX, _drawY);
                    }
                } else {
                    if ((_blendStrength & 0x20) != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(
                            (GmID)_gmID, _imageID, _drawX, _drawY, (GmID)_gmID, (_blendStrength >> 16) + _imageID, 0);
                    } else if ((_blendStrength & 0xffff0000) != 0) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            (GmID)_gmID, _imageID, _drawX, _drawY, _blendStrength >> 16);
                    } else {
                        DAT_TextureRenderCoreObject.renderGM((eGM)_gmID, _imageID, _drawX, _drawY);
                    }
                }
            }
            if (0 < _unitID) {
                if (DAT_UnitsState.units[_unitID].isSelected != 0 && DAT_UnitsState.units[_unitID].usingTeleport == 0) {
                    int const owner = DAT_UnitsState.units[_unitID].owner;
                    int const barOffsetX = (_imageID - 22) / 2;
                    if (DAT_UnitsState.units[_unitID].unitType == OpenSHC::Map::Units::UT_LORD) {
                        short const lordRating = DAT_UnitsState.units[_unitID].maxHealthRatingLord;
                        if (lordRating == 0) {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                DAT_UnitsState.units[_unitID].healthbar + 17, barOffsetX + _drawX,
                                DAT_UnitsState.units[_unitID].hitboxYOffset - 6 + _drawY);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                DAT_UnitsState.units[_unitID].healthbar + 228 + lordRating * 11, barOffsetX + _drawX,
                                DAT_UnitsState.units[_unitID].hitboxYOffset - 8 + _drawY);
                        }
                    } else {
                        int const fearFactor = DAT_GameState.playerDataArray[owner].fearFactorLevel;
                        if (fearFactor != 0) {
                            int fearImage;
                            if (fearFactor > 0) {
                                fearImage = fearFactor * 11 + 118;
                            } else {
                                fearImage = 173 - fearFactor * 11;
                            }
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                DAT_UnitsState.units[_unitID].healthbar + fearImage, barOffsetX + _drawX,
                                DAT_UnitsState.units[_unitID].hitboxYOffset - 8 + _drawY);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_FLOATS,
                                DAT_UnitsState.units[_unitID].healthbar + 17, barOffsetX + _drawX,
                                DAT_UnitsState.units[_unitID].hitboxYOffset - 6 + _drawY);
                        }
                    }
                    if (DAT_UnitsState.units[_unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN
                        && DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[_unitID].owner]
                            == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                        && (DAT_UnitsState.units[_unitID].assassinNearestEnemyMicroDistance <= 160
                            || DAT_UnitsState.units[_unitID].state.generic
                                == OpenSHC::Map::Units::States::US_MELEE_ATTACK
                            || DAT_UnitsState.units[_unitID].state.generic
                                == OpenSHC::Map::Units::States::US_MELEE_ATTACK_WALL)) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2,
                            447, barOffsetX + _drawX + 2, DAT_UnitsState.units[_unitID].hitboxYOffset - 27 + _drawY,
                            16);
                    }
                }
                short const floaterImage = DAT_UnitsState.units[_unitID].cursorDirectionOverlay;
                if (floaterImage != 0) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                        floaterImage + 212, DAT_UnitsState.units[_unitID].drawX,
                        DAT_UnitsState.units[_unitID].drawY - 54 + DAT_UnitsState.units[_unitID].hitboxYOffset,
                        OpenSHC::IO::Graphics::GID_FLOATS_NEW, floaterImage + 220, 0);
                    DAT_UnitsState.units[_unitID].cursorDirectionOverlay = 0;
                }
                short const siegeOverlay = DAT_UnitsState.units[_unitID].cursorOverlayType;
                if (siegeOverlay != 0) {
                    int offsetX = 0;
                    int offsetY = 0;
                    switch (siegeOverlay) {
                    case 1:
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState.cursorOverlayAnimationFrame + 32,
                            DAT_UnitsState.units[_unitID].spriteOriginX - 53 + DAT_UnitsState.units[_unitID].drawX,
                            DAT_UnitsState.units[_unitID].drawY - 70 + DAT_UnitsState.units[_unitID].hitboxYOffset,
                            OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 48,
                            0);
                        break;
                    case 2:
                        switch (DAT_UnitsState.units[_unitID].unitType) {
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
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState.cursorOverlayAnimationFrame + 116,
                            DAT_UnitsState.units[_unitID].drawX + offsetX,
                            (DAT_UnitsState.units[_unitID].drawY + DAT_UnitsState.units[_unitID].hitboxYOffset)
                                - offsetY,
                            OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 132,
                            0);
                        break;
                    case 3:
                        switch (DAT_UnitsState.units[_unitID].unitType) {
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
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_FLOATS_NEW,
                            DAT_TileMapState.cursorOverlayAnimationFrame + 148,
                            DAT_UnitsState.units[_unitID].drawX + offsetX,
                            (DAT_UnitsState.units[_unitID].drawY + DAT_UnitsState.units[_unitID].hitboxYOffset)
                                - offsetY,
                            OpenSHC::IO::Graphics::GID_FLOATS_NEW, DAT_TileMapState.cursorOverlayAnimationFrame + 164,
                            0);
                        break;
                    }
                    DAT_UnitsState.units[_unitID].cursorOverlayType = 0;
                }
            }
        }
    }

}
}
