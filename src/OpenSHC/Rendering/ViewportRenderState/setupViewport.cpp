#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Rendering {

    using OpenSHC::Rendering::ScreenResolutionEnum;
    using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
    using OpenSHC::UI::Enums::MenuViewType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E6A80
    // FUNCTION: STRONGHOLDCRUSADER 0x004E66F0
    void ViewportRenderState::setupViewport(int windowX, int windowY, int screenPixelWidth, int screenPixelHeight)
    {
        this->windowX = windowX;
        // fixme: the original stores windowX into windowY as well
        this->windowY = windowX;
        this->screenPixelHeight = screenPixelHeight;
        this->screenPixelWidth = screenPixelWidth;
        if ((DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILD_MENU
                || DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_MAP_EDITOR_LANDSCAPING)
            && (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SIEGETOWER
                || DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_SIEGETENT_SHIELD)) {
            if (this->viewportState.isZoomedOut == 0) {
                if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    this->viewportState.viewportHeight = 30;
                    this->viewportState.viewportWidth = 79;
                    this->viewportState.screenCenterColumnOffset = 12;
                    this->viewportState.screenCenterRowOffset = 40;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 20;
                    DAT_ScrollingHandler.scrollDistanceLimit = 40;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 30;
                    this->viewportState.centerTileOffsetX = 8;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                    this->viewportState.viewportHeight = 37;
                    this->viewportState.viewportWidth = 100;
                    this->viewportState.screenCenterColumnOffset = 15;
                    this->viewportState.screenCenterRowOffset = 46;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 17;
                    DAT_ScrollingHandler.scrollDistanceLimit = 52;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 35;
                    this->viewportState.centerTileOffsetX = 10;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
                    this->viewportState.viewportHeight = 37;
                    this->viewportState.viewportWidth = 79;
                    this->viewportState.screenCenterColumnOffset = 15;
                    this->viewportState.screenCenterRowOffset = 40;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 17;
                    DAT_ScrollingHandler.scrollDistanceLimit = 52;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 35;
                    this->viewportState.centerTileOffsetX = 10;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                    this->viewportState.viewportHeight = 45;
                    this->viewportState.viewportWidth = 132;
                    this->viewportState.screenCenterColumnOffset = 19;
                    this->viewportState.screenCenterRowOffset = 52;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 40;
                    this->viewportState.centerTileOffsetX = 12;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                    this->viewportState.viewportHeight = 25;
                    this->viewportState.viewportWidth = 64;
                    this->viewportState.screenCenterColumnOffset = 10;
                    this->viewportState.screenCenterRowOffset = 30;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 40;
                    DAT_ScrollingHandler.scrollDistanceLimit = 20;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 30;
                    this->viewportState.centerTileOffsetX = 7;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                    this->viewportState.viewportWidth = 154;
                    this->viewportState.screenCenterRowOffset = 80;
                    this->viewportState.viewportHeight = 55;
                    this->viewportState.screenCenterColumnOffset = 24;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 14;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
                    this->viewportState.viewportHeight = 45;
                    this->viewportState.viewportWidth = 94;
                    this->viewportState.screenCenterColumnOffset = 19;
                    this->viewportState.screenCenterRowOffset = 48;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 52;
                    this->viewportState.centerTileOffsetX = 17;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                    this->viewportState.viewportHeight = 50;
                    this->viewportState.viewportWidth = 116;
                    this->viewportState.screenCenterColumnOffset = 22;
                    this->viewportState.screenCenterRowOffset = 60;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 10;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                    this->viewportState.viewportWidth = 139;
                    this->viewportState.viewportHeight = 65;
                    this->viewportState.screenCenterColumnOffset = 29;
                    this->viewportState.screenCenterRowOffset = 72;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 13;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
                    this->viewportState.viewportWidth = 154;
                    this->viewportState.viewportHeight = 65;
                    this->viewportState.screenCenterColumnOffset = 29;
                    this->viewportState.screenCenterRowOffset = 80;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 76;
                    this->viewportState.centerTileOffsetX = 14;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                    this->viewportState.viewportWidth = 184;
                    this->viewportState.screenCenterRowOffset = 96;
                    this->viewportState.viewportHeight = 85;
                    this->viewportState.screenCenterColumnOffset = 39;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 100;
                    this->viewportState.centerTileOffsetX = 16;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
                    this->viewportState.viewportWidth = 204;
                    this->viewportState.screenCenterRowOffset = 112;
                    this->viewportState.viewportHeight = 85;
                    this->viewportState.screenCenterColumnOffset = 39;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 100;
                    this->viewportState.centerTileOffsetX = 16;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                    this->viewportState.viewportHeight = 48;
                    this->viewportState.viewportWidth = 100;
                    this->viewportState.screenCenterColumnOffset = 22;
                    this->viewportState.screenCenterRowOffset = 46;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 10;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
                    this->viewportState.viewportHeight = 48;
                    this->viewportState.viewportWidth = 100;
                    this->viewportState.screenCenterColumnOffset = 22;
                    this->viewportState.screenCenterRowOffset = 46;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 10;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                    this->viewportState.viewportHeight = 58;
                    this->viewportState.viewportWidth = 135;
                    this->viewportState.screenCenterColumnOffset = 24;
                    this->viewportState.screenCenterRowOffset = 72;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 13;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
                    this->viewportState.viewportWidth = 116;
                    this->viewportState.viewportHeight = 55;
                    this->viewportState.screenCenterRowOffset = 60;
                    this->viewportState.screenCenterColumnOffset = 24;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 10;
                    this->viewportState.centerTileOffsetY = 64;
                }
            } else {
                if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    this->viewportState.viewportHeight = 60;
                    this->viewportState.viewportWidth = 158;
                    this->viewportState.screenCenterColumnOffset = 31;
                    this->viewportState.screenCenterRowOffset = 68;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 10;
                    DAT_ScrollingHandler.scrollDistanceLimit = 80;
                    DAT_ScrollingHandler.scrollDistanceMin = 2;
                    this->viewportState.centerTileOffsetY = 65;
                    this->viewportState.centerTileOffsetX = 6;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                    this->viewportState.viewportHeight = 74;
                    this->viewportState.viewportWidth = 200;
                    this->viewportState.screenCenterColumnOffset = 36;
                    this->viewportState.screenCenterRowOffset = 84;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 7;
                    DAT_ScrollingHandler.scrollDistanceLimit = 100;
                    DAT_ScrollingHandler.scrollDistanceMin = 3;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
                    this->viewportState.viewportHeight = 74;
                    this->viewportState.viewportWidth = 158;
                    this->viewportState.screenCenterColumnOffset = 36;
                    this->viewportState.screenCenterRowOffset = 68;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 7;
                    DAT_ScrollingHandler.scrollDistanceLimit = 100;
                    DAT_ScrollingHandler.scrollDistanceMin = 3;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                    this->viewportState.viewportHeight = 90;
                    this->viewportState.viewportWidth = 264;
                    this->viewportState.screenCenterColumnOffset = 41;
                    this->viewportState.screenCenterRowOffset = 94;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 5;
                    DAT_ScrollingHandler.scrollDistanceLimit = 100;
                    DAT_ScrollingHandler.scrollDistanceMin = 3;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                    this->viewportState.viewportWidth = 128;
                    this->viewportState.viewportHeight = 50;
                    this->viewportState.screenCenterColumnOffset = 25;
                    this->viewportState.screenCenterRowOffset = 50;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 20;
                    DAT_ScrollingHandler.scrollDistanceLimit = 40;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 30;
                    this->viewportState.centerTileOffsetX = 7;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                    this->viewportState.viewportWidth = 308;
                    this->viewportState.viewportHeight = 110;
                    this->viewportState.screenCenterColumnOffset = 50;
                    this->viewportState.screenCenterRowOffset = 110;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 6;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
                    this->viewportState.viewportHeight = 90;
                    this->viewportState.viewportWidth = 188;
                    this->viewportState.screenCenterColumnOffset = 41;
                    this->viewportState.screenCenterRowOffset = 80;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 52;
                    this->viewportState.centerTileOffsetX = 6;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                    this->viewportState.viewportHeight = 100;
                    this->viewportState.viewportWidth = 232;
                    this->viewportState.screenCenterColumnOffset = 47;
                    this->viewportState.screenCenterRowOffset = 90;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 6;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                    this->viewportState.viewportHeight = 130;
                    this->viewportState.viewportWidth = 278;
                    this->viewportState.screenCenterColumnOffset = 56;
                    this->viewportState.screenCenterRowOffset = 100;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 6;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
                    this->viewportState.viewportHeight = 130;
                    this->viewportState.viewportWidth = 308;
                    this->viewportState.screenCenterColumnOffset = 56;
                    this->viewportState.screenCenterRowOffset = 110;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 76;
                    this->viewportState.centerTileOffsetX = 6;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                    this->viewportState.viewportWidth = 368;
                    this->viewportState.viewportHeight = 170;
                    this->viewportState.screenCenterRowOffset = 120;
                    this->viewportState.screenCenterColumnOffset = 71;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 100;
                    this->viewportState.centerTileOffsetX = 6;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
                    this->viewportState.viewportWidth = 408;
                    this->viewportState.screenCenterRowOffset = 130;
                    this->viewportState.viewportHeight = 170;
                    this->viewportState.screenCenterColumnOffset = 71;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetY = 100;
                    this->viewportState.centerTileOffsetX = 6;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                    this->viewportState.viewportHeight = 96;
                    this->viewportState.viewportWidth = 200;
                    this->viewportState.screenCenterColumnOffset = 47;
                    this->viewportState.screenCenterRowOffset = 84;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 3;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
                    this->viewportState.viewportHeight = 96;
                    this->viewportState.viewportWidth = 200;
                    this->viewportState.screenCenterColumnOffset = 47;
                    this->viewportState.screenCenterRowOffset = 84;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 3;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                    this->viewportState.viewportHeight = 116;
                    this->viewportState.viewportWidth = 270;
                    this->viewportState.screenCenterRowOffset = 100;
                    this->viewportState.screenCenterColumnOffset = 50;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 6;
                    this->viewportState.centerTileOffsetY = 64;
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
                    this->viewportState.viewportWidth = 232;
                    this->viewportState.viewportHeight = 110;
                    this->viewportState.screenCenterRowOffset = 85;
                    this->viewportState.screenCenterColumnOffset = 50;
                    DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                    DAT_ScrollingHandler.scrollDistanceLimit = 60;
                    DAT_ScrollingHandler.scrollDistanceMin = 1;
                    this->viewportState.centerTileOffsetX = 6;
                    this->viewportState.centerTileOffsetY = 64;
                }
            }
        } else if (this->viewportState.isZoomedOut == 0) {
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                this->viewportState.viewportHeight = 30;
                this->viewportState.viewportWidth = 63;
                this->viewportState.screenCenterColumnOffset = 12;
                this->viewportState.screenCenterRowOffset = 40;
                DAT_ScrollingHandler.scrollAccelerationInterval = 20;
                DAT_ScrollingHandler.scrollDistanceLimit = 40;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 30;
                this->viewportState.centerTileOffsetX = 7;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                this->viewportState.viewportHeight = 37;
                this->viewportState.viewportWidth = 84;
                this->viewportState.screenCenterColumnOffset = 15;
                this->viewportState.screenCenterRowOffset = 46;
                DAT_ScrollingHandler.scrollAccelerationInterval = 17;
                DAT_ScrollingHandler.scrollDistanceLimit = 52;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 40;
                this->viewportState.centerTileOffsetX = 8;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
                this->viewportState.viewportHeight = 37;
                this->viewportState.viewportWidth = 63;
                this->viewportState.screenCenterColumnOffset = 15;
                this->viewportState.screenCenterRowOffset = 40;
                DAT_ScrollingHandler.scrollAccelerationInterval = 17;
                DAT_ScrollingHandler.scrollDistanceLimit = 52;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 40;
                this->viewportState.centerTileOffsetX = 8;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                this->viewportState.viewportHeight = 45;
                this->viewportState.viewportWidth = 116;
                this->viewportState.screenCenterColumnOffset = 19;
                this->viewportState.screenCenterRowOffset = 52;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 52;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 50;
                this->viewportState.centerTileOffsetX = 8;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                this->viewportState.viewportWidth = 48;
                this->viewportState.viewportHeight = 25;
                this->viewportState.screenCenterColumnOffset = 10;
                this->viewportState.screenCenterRowOffset = 30;
                DAT_ScrollingHandler.scrollAccelerationInterval = 40;
                DAT_ScrollingHandler.scrollDistanceLimit = 20;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 30;
                this->viewportState.centerTileOffsetX = 7;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                this->viewportState.viewportWidth = 138;
                this->viewportState.screenCenterRowOffset = 80;
                this->viewportState.viewportHeight = 55;
                this->viewportState.screenCenterColumnOffset = 24;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 14;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
                this->viewportState.viewportHeight = 45;
                this->viewportState.viewportWidth = 78;
                this->viewportState.screenCenterColumnOffset = 19;
                this->viewportState.screenCenterRowOffset = 48;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 52;
                this->viewportState.centerTileOffsetX = 17;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                this->viewportState.viewportWidth = 100;
                this->viewportState.viewportHeight = 50;
                this->viewportState.screenCenterColumnOffset = 22;
                this->viewportState.screenCenterRowOffset = 60;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 10;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                this->viewportState.viewportWidth = 123;
                this->viewportState.viewportHeight = 65;
                this->viewportState.screenCenterColumnOffset = 29;
                this->viewportState.screenCenterRowOffset = 72;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 13;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
                this->viewportState.viewportWidth = 138;
                this->viewportState.screenCenterColumnOffset = 39;
                this->viewportState.viewportHeight = 65;
                this->viewportState.screenCenterRowOffset = 80;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 76;
                this->viewportState.centerTileOffsetX = 14;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                this->viewportState.viewportWidth = 168;
                this->viewportState.screenCenterRowOffset = 90;
                this->viewportState.viewportHeight = 85;
                this->viewportState.screenCenterColumnOffset = 39;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 100;
                this->viewportState.centerTileOffsetX = 16;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
                this->viewportState.viewportHeight = 85;
                this->viewportState.viewportWidth = 188;
                this->viewportState.screenCenterColumnOffset = 29;
                this->viewportState.screenCenterRowOffset = 100;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 100;
                this->viewportState.centerTileOffsetX = 18;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                this->viewportState.viewportHeight = 48;
                this->viewportState.viewportWidth = 84;
                this->viewportState.screenCenterColumnOffset = 22;
                this->viewportState.screenCenterRowOffset = 46;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 8;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
                this->viewportState.viewportHeight = 48;
                this->viewportState.viewportWidth = 84;
                this->viewportState.screenCenterColumnOffset = 22;
                this->viewportState.screenCenterRowOffset = 46;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 8;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                this->viewportState.viewportHeight = 58;
                this->viewportState.viewportWidth = 119;
                this->viewportState.screenCenterColumnOffset = 24;
                this->viewportState.screenCenterRowOffset = 72;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 13;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
                this->viewportState.viewportWidth = 100;
                this->viewportState.screenCenterRowOffset = 60;
                this->viewportState.screenCenterColumnOffset = 24;
                this->viewportState.viewportHeight = 55;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 10;
                this->viewportState.centerTileOffsetY = 64;
            }
        } else {
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                this->viewportState.viewportHeight = 60;
                this->viewportState.viewportWidth = 126;
                this->viewportState.screenCenterColumnOffset = 31;
                this->viewportState.screenCenterRowOffset = 68;
                DAT_ScrollingHandler.scrollAccelerationInterval = 10;
                DAT_ScrollingHandler.scrollDistanceLimit = 80;
                DAT_ScrollingHandler.scrollDistanceMin = 2;
                this->viewportState.centerTileOffsetY = 65;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x768) {
                this->viewportState.viewportHeight = 74;
                this->viewportState.viewportWidth = 168;
                this->viewportState.screenCenterColumnOffset = 36;
                this->viewportState.screenCenterRowOffset = 84;
                DAT_ScrollingHandler.scrollAccelerationInterval = 7;
                DAT_ScrollingHandler.scrollDistanceLimit = 100;
                DAT_ScrollingHandler.scrollDistanceMin = 3;
                this->viewportState.centerTileOffsetY = 78;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1024x600) {
                this->viewportState.viewportHeight = 74;
                this->viewportState.viewportWidth = 126;
                this->viewportState.screenCenterColumnOffset = 36;
                this->viewportState.screenCenterRowOffset = 68;
                DAT_ScrollingHandler.scrollAccelerationInterval = 7;
                DAT_ScrollingHandler.scrollDistanceLimit = 100;
                DAT_ScrollingHandler.scrollDistanceMin = 3;
                this->viewportState.centerTileOffsetY = 78;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x1024) {
                this->viewportState.viewportHeight = 90;
                this->viewportState.viewportWidth = 232;
                this->viewportState.screenCenterColumnOffset = 41;
                this->viewportState.screenCenterRowOffset = 94;
                DAT_ScrollingHandler.scrollAccelerationInterval = 5;
                DAT_ScrollingHandler.scrollDistanceLimit = 100;
                DAT_ScrollingHandler.scrollDistanceMin = 3;
                this->viewportState.centerTileOffsetY = 91;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                this->viewportState.viewportWidth = 96;
                this->viewportState.viewportHeight = 50;
                this->viewportState.screenCenterColumnOffset = 25;
                this->viewportState.screenCenterRowOffset = 50;
                DAT_ScrollingHandler.scrollAccelerationInterval = 20;
                DAT_ScrollingHandler.scrollDistanceLimit = 40;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 30;
                this->viewportState.centerTileOffsetX = 7;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x1200) {
                this->viewportState.viewportWidth = 276;
                this->viewportState.viewportHeight = 110;
                this->viewportState.screenCenterColumnOffset = 50;
                this->viewportState.screenCenterRowOffset = 110;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1280x720) {
                this->viewportState.viewportHeight = 90;
                this->viewportState.viewportWidth = 156;
                this->viewportState.screenCenterColumnOffset = 41;
                this->viewportState.screenCenterRowOffset = 80;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 52;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1440x900) {
                this->viewportState.viewportHeight = 100;
                this->viewportState.viewportWidth = 200;
                this->viewportState.screenCenterColumnOffset = 47;
                this->viewportState.screenCenterRowOffset = 90;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1080) {
                this->viewportState.viewportHeight = 130;
                this->viewportState.viewportWidth = 246;
                this->viewportState.screenCenterColumnOffset = 56;
                this->viewportState.screenCenterRowOffset = 100;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1920x1200) {
                this->viewportState.viewportHeight = 130;
                this->viewportState.viewportWidth = 276;
                this->viewportState.screenCenterColumnOffset = 56;
                this->viewportState.screenCenterRowOffset = 110;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 76;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1440) {
                this->viewportState.viewportWidth = 336;
                this->viewportState.screenCenterRowOffset = 120;
                this->viewportState.viewportHeight = 170;
                this->viewportState.screenCenterColumnOffset = 71;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 100;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_2560x1600) {
                this->viewportState.viewportWidth = 376;
                this->viewportState.screenCenterRowOffset = 130;
                this->viewportState.viewportHeight = 170;
                this->viewportState.screenCenterColumnOffset = 71;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetY = 100;
                this->viewportState.centerTileOffsetX = 6;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1366x768) {
                this->viewportState.viewportHeight = 96;
                this->viewportState.viewportWidth = 168;
                this->viewportState.screenCenterColumnOffset = 47;
                this->viewportState.screenCenterRowOffset = 84;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1360x768) {
                this->viewportState.viewportHeight = 96;
                this->viewportState.viewportWidth = 168;
                this->viewportState.screenCenterColumnOffset = 47;
                this->viewportState.screenCenterRowOffset = 84;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1680x1050) {
                this->viewportState.viewportHeight = 116;
                this->viewportState.viewportWidth = 238;
                this->viewportState.screenCenterRowOffset = 100;
                this->viewportState.screenCenterColumnOffset = 50;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_1600x900) {
                this->viewportState.viewportWidth = 200;
                this->viewportState.screenCenterRowOffset = 85;
                this->viewportState.viewportHeight = 110;
                this->viewportState.screenCenterColumnOffset = 50;
                DAT_ScrollingHandler.scrollAccelerationInterval = 15;
                DAT_ScrollingHandler.scrollDistanceLimit = 60;
                DAT_ScrollingHandler.scrollDistanceMin = 1;
                this->viewportState.centerTileOffsetX = 6;
                this->viewportState.centerTileOffsetY = 64;
            }
        }
        this->setViewportBasedOnMapSize();
    }

}
}
