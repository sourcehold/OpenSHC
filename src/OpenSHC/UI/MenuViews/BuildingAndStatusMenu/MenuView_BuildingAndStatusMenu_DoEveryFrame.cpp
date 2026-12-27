#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/UI/BuildingMenus.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/UI/StatusMenus.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eInBuildingModes.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"

#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_00b96108.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

// The barracks and the mercenary post each have their own RenderBuildingMenu_RecruitingBuilding call in the
// original. MSVC merges two identical calls, so the mercenary post's goes through another name for the function,
// which the linker resolves to it.
namespace MatchAlias {
namespace MenuView_BuildingAndStatusMenu_DoEveryFrame {
    void RenderBuildingMenu_RecruitingBuilding();
}
}
#pragma comment(linker,                                                                                                \
    "/alternatename:?RenderBuildingMenu_RecruitingBuilding@MenuView_BuildingAndStatusMenu_DoEveryFrame@MatchAlias@@YAXXZ=?RenderBuildingMenu_RecruitingBuilding@BuildingMenus@UI@OpenSHC@@YAXXZ")

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace BuildingAndStatusMenu {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00449710
            // FUNCTION: STRONGHOLDCRUSADER 0x004494E0
            void MenuView_BuildingAndStatusMenu_DoEveryFrame()
            {
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_PANELS, 3, 0, DAT_MenuHandlerState.y + 472);
                } else if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM) {
                    DAT_PencilRenderCore.drawColorBox(DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 405,
                        DAT_MenuHandlerState.x + 799, DAT_MenuHandlerState.y + 471, COL_MAGENTA.shortValue);
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_PANELS, 4,
                        DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 405);
                } else if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_MERCENARYPOST) {
                    DAT_PencilRenderCore.drawColorBox(DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 405,
                        DAT_MenuHandlerState.x + 799, DAT_MenuHandlerState.y + 471, COL_MAGENTA.shortValue);
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_PANELS, 6,
                        DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 405);
                } else {
                    DAT_PencilRenderCore.drawColorBox(DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 406,
                        DAT_MenuHandlerState.x + 799, DAT_MenuHandlerState.y + 471, COL_MAGENTA.shortValue);
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_PANELS, 2,
                        DAT_MenuHandlerState.x, DAT_MenuHandlerState.y + 441);
                }
                if (DAT_00b96108 != 0) {
                    DAT_TextureRenderCoreObject.renderLoadedGfx(
                        0, DAT_MenuHandlerState.x + 14, DAT_MenuHandlerState.y + 489);
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                switch (DAT_GameCore.activeMenuTab.inBuildingTab) {
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BARRACKS:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_RecruitingBuilding();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_MERCPOST:
                    MatchAlias::MenuView_BuildingAndStatusMenu_DoEveryFrame::RenderBuildingMenu_RecruitingBuilding();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_KEEP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Keep();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_INN:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Inn();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_GRANARY:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Granary();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_OUTPOST:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Outpost();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_HOUSE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_House();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_WOODCUTTERS_HUT:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_WoodcutterShut();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_OXEN_BASE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_OxThether();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_IRON_MINE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Ironmine();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_PITCH_DIGGER:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_PitchRig();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_HUNTERS_HUT:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_HuntersHut();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_GOODS_YARD:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Stockpile();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_ARMOURY:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Armory();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_FLETCHERS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Fletcher();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BLACKSMITHS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Blacksmith();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_POLETURNERS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Poleturner();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_ARMOURERS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Armourer();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TANNERS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Tanner();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BAKERS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Bakery();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BREWERS_WORKSHOP:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Brewery();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_QUARRY:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Quarry();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_QUARRYPILE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Quarry_Stonepile();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_HEALERS:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Apothecary();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_ENGINEERS_GUILD:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Engineersguild();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TUNNELLERS_GUILD:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Tunnelersguild();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CATHEDRAL:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Cathedral();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TRADEPOST:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Marketplace();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TRADEPOST_PRICES:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Marketplace_Stonks();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TRADEPOST_DO_THE_TRADE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Marketplace_Trade();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TRADEPOST_FOOD:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Marketplace_Food();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TRADEPOST_BULK:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Marketplace_Resource();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TRADEPOST_ARMS:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Marketplace_Weapons();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_WELL:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Well();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_WATERPOT:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_WaterPot();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_OIL_SMELTER:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Oilsmelter();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_WHEATFARM:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Wheatfarm();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_HOPSFARM:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Hopfarm();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_APPLEFARM:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Applefarm();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CATTLEFARM:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Diaryfarm();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_MILL:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Mill();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_STABLES:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Stables();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CHURCH:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_ChapelAndChurch();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_GATEHOUSE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Gatehouse();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_DRAWBRIDGE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Drawbridge();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_POSTERN_GATE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Unused_PosternGate();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TUNNEL_ENTERANCE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_TunnelEntrance();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_SIGNPOST:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Signpost();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_KILLING_PIT:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_KillingPit();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CAMPGROUND:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Campfire();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TOWER:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Tower();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_GALLOWS:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Gallows();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_STOCKS:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Stocks();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_WITCH_HOIST:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Unused_Witchhoist();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_MAYPOLE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Maypole();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_GARDEN:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Gardens();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_PARADEGROUND:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_TrainingGrounds();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CATAPULT:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Siegetent_Catapult();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_ARAB_BALLISTA:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Siegetent_Fireballista();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_TREBUCHET:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Siegetent_Trebuchet();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_SIEGE_TOWER:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Siegetent_Siegetower();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BATTERING_RAM:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Siegetent_BatteringRam();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_PORTABLE_SHIELD:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Siegetent_Shield();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CESS_PIT:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_CessPit();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BURNING_STAKE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_BurningStake();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_GIBBET:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Gibbet();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_DUNGEON:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Dungeon();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_STRETCHING_RACK:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_StretchingRack();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_FLOGGING_RACK:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Unused_FloggingRack();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CHOPPING_BLOCK:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_ChoppingBlock();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_DUNKING_STOOL:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_DunkingStool();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_DOG_CAGE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_DogCage();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_STATUE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Statue();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_SHRINE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Shrine();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BEEHIVE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Unused_BeeHive();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_DANCING_BEAR:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_DancingBear();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_POND:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Unused_Pond();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_BEAR_CAVE:
                    OpenSHC::UI::BuildingMenus::RenderBuildingMenu_Unused_BearCave();
                    break;
                case OpenSHC::DE::SHCDE::IBM_INSIDE_CHIMP:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Chimp();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Overview();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_POPULARITY:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Popularity();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_FEARFACTOR:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_FearFactor();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_POPULATION:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Population();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_FOOD:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Food();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_ARMY:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Army();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_STORES:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Resources();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_RELIGION:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Religion();
                    break;
                case OpenSHC::DE::SHCDE::IBM_SUB_MODE_REPORTS_WEAPONS:
                    OpenSHC::UI::StatusMenus::RenderStatusMenu_Weapons();
                    break;
                }
                DAT_WindowAndDirectDraw.menuOverlayBltMode = 2;
                if (!DAT_GameCore.isBinkVideoPlaying && !DAT_BuildingsState.DAT_IsBuildingOrPeasantBinkPlaying
                    && DAT_WindowAndDirectDraw.currentGameResolution != OpenSHC::Rendering::SRE_640x480) {
                    DAT_MinimapViewState.needsRedraw = TRUE;
                    DAT_MinimapViewState.renderMinimapMain();
                }
            }

        }
    }
}
}
