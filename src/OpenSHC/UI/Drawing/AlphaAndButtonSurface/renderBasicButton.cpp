#include "../AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::Rendering::Enums::RenderTarget;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00463CA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00463A90
        void AlphaAndButtonSurface::renderBasicButton(int reverseOrBlendStrength, RenderTarget renderSurface)
        {
            int x = DAT_ButtonX;
            int const y = DAT_ButtonY;
            // -1 asks for a plain button of any width, tiled from 10 pixel wide images.
            BOOLEnum plainTiled = FALSE;
            if (reverseOrBlendStrength == 32) {
                return;
            }
            if (reverseOrBlendStrength == -1) {
                reverseOrBlendStrength = 0;
                plainTiled = TRUE;
            }
            RenderTargetInt savedRenderTarget;
            int const blendStrength = (reverseOrBlendStrength * 9 - 288) * 2 / 32 + 32;
            if (blendStrength == 32) {
                return;
            }
            if (plainTiled) {
                int width = DAT_ButtonW + 9 - (DAT_ButtonW + 9) % 10;
                x += (DAT_ButtonW - width) / 2;
                savedRenderTarget = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
                if (renderSurface == OpenSHC::Rendering::Enums::RT_CONTEXT_BASED) {
                    if (DAT_GameCore.getAreWeInAInGameMenu()) {
                        renderSurface = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    } else {
                        renderSurface = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    }
                }
                // Buttons taller than 30 pixels use the tall variant, 9 images earlier.
                int image;
                if (DAT_ButtonH > 30) {
                    image = 115;
                } else {
                    image = 124;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = renderSurface;
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image, x, y, blendStrength);
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        image + 6, x - 6, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image + 3,
                        reverseOrBlendStrength);
                }
                width -= 10;
                x += 10;
                ++image;
                for (; width > 10; width -= 10) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image, x, y, blendStrength);
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            image + 6, x, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image + 3,
                            reverseOrBlendStrength);
                    }
                    x += 10;
                }
                ++image;
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image, x, y, blendStrength);
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                        image + 6, x, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image + 3,
                        reverseOrBlendStrength);
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = savedRenderTarget;
                return;
            }
            // Buttons with a size of their own use one image; any other size is tiled, short or tall.
            int image;
            int imageWidth;
            if (DAT_ButtonW == 100 && DAT_ButtonH == 100) {
                image = 179;
                imageWidth = 100;
            } else if (DAT_ButtonW <= 30 && DAT_ButtonH < 20) {
                image = 27;
                imageWidth = 20;
            } else if (DAT_ButtonW <= 70 && DAT_ButtonH < 20) {
                image = 24;
                imageWidth = 60;
            } else if (DAT_ButtonW <= 90 && DAT_ButtonH < 20) {
                image = 42;
                imageWidth = 80;
            } else if (DAT_ButtonW <= 220 && DAT_ButtonH > 35) {
                image = 39;
                imageWidth = 200;
            } else if (DAT_ButtonW <= 310 && DAT_ButtonH >= 35) {
                image = 97;
                imageWidth = 300;
            } else if (DAT_ButtonH < 20) {
                int width = DAT_ButtonW + 9 - (DAT_ButtonW + 9) % 10;
                x += (DAT_ButtonW - width) / 2;
                savedRenderTarget = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
                if (renderSurface == OpenSHC::Rendering::Enums::RT_CONTEXT_BASED) {
                    if (DAT_GameCore.getAreWeInAInGameMenu()) {
                        renderSurface = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    } else {
                        renderSurface = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    }
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = renderSurface;
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 186, x, y, blendStrength);
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 192,
                        x - 5, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 189, reverseOrBlendStrength);
                }
                width -= 10;
                x += 10;
                for (; width > 10; width -= 10) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 187, x, y, blendStrength);
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            193, x, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 190, reverseOrBlendStrength);
                    }
                    x += 10;
                }
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 188, x, y, blendStrength);
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 194,
                        x, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 191, reverseOrBlendStrength);
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = savedRenderTarget;
                return;
            } else {
                int width = DAT_ButtonW + 9 - (DAT_ButtonW + 9) % 10;
                x += (DAT_ButtonW - width) / 2;
                savedRenderTarget = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
                if (renderSurface == OpenSHC::Rendering::Enums::RT_CONTEXT_BASED) {
                    if (DAT_GameCore.getAreWeInAInGameMenu()) {
                        renderSurface = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    } else {
                        renderSurface = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    }
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = renderSurface;
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 106, x, y, blendStrength);
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 112,
                        x - 5, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 109, reverseOrBlendStrength);
                }
                width -= 10;
                x += 10;
                for (; width > 10; width -= 10) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(
                        OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 107, x, y, blendStrength);
                    if (DAT_ButtonCurrentlyInteracting) {
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            113, x, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 110, reverseOrBlendStrength);
                    }
                    x += 10;
                }
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 108, x, y, blendStrength);
                if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 114,
                        x, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 111, reverseOrBlendStrength);
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = savedRenderTarget;
                return;
            }
            x += (DAT_ButtonW - imageWidth) / 2;
            savedRenderTarget = DAT_TextureRenderCoreObject.drawBufferChoiceValue;
            if (DAT_GameCore.getAreWeInAInGameMenu()) {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            } else {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            }
            DAT_TextureRenderCoreObject.renderGMWithBlending(
                OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image, x, y, blendStrength);
            if (DAT_ButtonCurrentlyInteracting) {
                DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                    image + 2, x - 5, y - 6, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, image + 1,
                    reverseOrBlendStrength);
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = savedRenderTarget;
        }

    }
}
}
