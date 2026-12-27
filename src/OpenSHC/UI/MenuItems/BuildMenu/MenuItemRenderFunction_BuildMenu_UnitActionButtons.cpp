#include "../BuildMenu.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/GmDataIndex.hpp"

#include "OpenSHC/Globals/DAT_00ee1090.hpp"
#include "OpenSHC/Globals/DAT_00ee1094.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_CurrentButtonGmDataIndex.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00438E20
        // FUNCTION: STRONGHOLDCRUSADER 0x00438BE0
        void BuildMenu::MenuItemRenderFunction_BuildMenu_UnitActionButtons(int mapperValue)
        {
            if (!DAT_MapPropertiesState.isMapperAvailable((Map::MappersEnum)mapperValue)) {
                DAT_ButtonUnknownZero = TRUE;
                return;
            }
            DAT_ButtonUnknownZero = FALSE;
            // A shown button breaks to the one render behind the switch, except where the render is written out.
            switch ((int)DAT_CurrentButtonGmDataIndex) {
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_376_PIC_325:
                // == TRUE: a truth test loses the match
                if (DAT_UnitsState.hasEngineerSelected == TRUE) {
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                    return;
                }
                DAT_ButtonUnknownZero = TRUE;
                return;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_374_PIC_315:
                DAT_00ee1094 = 291;
                if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR || DAT_UnitsState.hasEngineerSelected) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (DAT_UnitsState.returnFirstSelectedEngineer() != 0) {
                    break;
                }
                if (DAT_UnitsState.countSelectedCatapultsAndTrebuchets() == 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                DAT_00ee1094 = 308;
                DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_377_PIC_414;
                break;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_218_PIC_321:
                if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR || DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT
                    || DAT_UnitsState.hasEngineerSelected || DAT_UnitsState.getTunnelerIDOnlyIfFirstSelected() == 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                // written out behind one || test: a break or separate ifs lose the match
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                DAT_ButtonUnknownZero = FALSE;
                return;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_220_PIC_305:
                if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR || DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT
                    || (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                        && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
                        && DAT_GameState.mapAndTime.skirmishNoCowThrowing != 0)
                    || DAT_UnitsState.hasEngineerSelected
                    || DAT_UnitsState.getFirstSelectedUnitOfEitherType(
                           Map::Units::UT_S_CATAPULT, Map::Units::UT_S_TREBUCHET)
                        == 0
                    || DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].availableCows <= 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                DAT_TextManagerObject.renderNumber(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].availableCows,
                    DAT_ButtonX + 2, DAT_ButtonY + 2, OpenSHC::Rendering::Colors::COL_FFFFFF,
                    OpenSHC::Rendering::Colors::COL_000000, 19, FALSE);
                DAT_ButtonUnknownZero = FALSE;
                return;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_219_PIC_317:
                DAT_00ee1090 = 202;
                if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR || DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT
                    || DAT_UnitsState.hasEngineerSelected) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (DAT_UnitsState.selectionContainsEngineersOnly()) {
                    if (DAT_UnitsState.getSelectedEngineerCarryingResource() == 0) {
                        DAT_ButtonUnknownZero = TRUE;
                        return;
                    }
                    DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_210_PIC_319;
                    DAT_00ee1090 = 198;
                    break;
                }
                if (DAT_UnitsState.selectionContainsTunnelersOnly()) {
                    DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_218_PIC_321;
                    DAT_00ee1090 = 201;
                    break;
                }
                if (DAT_UnitsState.getFirstSelectedUnitOfEitherType(
                        Map::Units::UT_S_CATAPULT, Map::Units::UT_S_TREBUCHET)
                    != 0) {
                    DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_375_PIC_323;
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                    DAT_TextManagerObject.renderNumber(DAT_UnitsState.getMaxStoneAmmoInSelectedSiegeEngines(),
                        DAT_ButtonX + 2, DAT_ButtonY + 2, OpenSHC::Rendering::Colors::COL_FFFFFF,
                        OpenSHC::Rendering::Colors::COL_000000, 19, FALSE);
                    DAT_ButtonUnknownZero = FALSE;
                    return;
                }
                if (DAT_UnitsState.selectionContainsRangedOnlyUnits()) {
                    DAT_CurrentButtonGmDataIndex = OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_375_PIC_323;
                    // written out, not a break: a break here loses the match
                    OpenSHC::UI::MenuItems::ButtonRenderers::
                        MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                    DAT_ButtonUnknownZero = FALSE;
                    return;
                }
                if (DAT_UnitsState.selectionContainsLaddermenOnly()
                    || DAT_UnitsState.selectionContainsShieldmenOnly()) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                // written out behind one || test, as in 218: a break or separate ifs lose the match
                OpenSHC::UI::MenuItems::ButtonRenderers::
                    MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
                DAT_ButtonUnknownZero = FALSE;
                return;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_370_PIC_309:
                if (DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == Map::Units::UT_INVALID) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (DAT_TribesState.tribes[DAT_TribesState.DAT_CurrentTribeID].unitStance
                    == Map::Units::Behavior::USE_STAND_GROUND) {
                    DAT_ButtonY -= 5;
                    DAT_ButtonCurrentlyInteracting = TRUE;
                } else {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                }
                break;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_371_PIC_311:
                if (DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == Map::Units::UT_INVALID) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (DAT_TribesState.tribes[DAT_TribesState.DAT_CurrentTribeID].unitStance
                    == Map::Units::Behavior::USE_DEFENSIVE) {
                    --DAT_ButtonY;
                    DAT_ButtonCurrentlyInteracting = TRUE;
                } else {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                }
                break;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_372_PIC_313:
                if (DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == Map::Units::UT_INVALID) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (DAT_TribesState.tribes[DAT_TribesState.DAT_CurrentTribeID].unitStance
                    == Map::Units::Behavior::USE_AGGRESSIVE) {
                    --DAT_ButtonY;
                    DAT_ButtonCurrentlyInteracting = TRUE;
                } else {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                }
                break;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_216_PIC_301:
                if (DAT_UnitsState.hasEngineerSelected
                    || DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == Map::Units::UT_INVALID) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                if (DAT_TribesState.patrolButtonPressed) {
                    DAT_ButtonCurrentlyInteracting = TRUE;
                }
                break;
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_211_PIC_327:
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_212_PIC_329:
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_213_PIC_331:
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_214_PIC_333:
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_215_PIC_335:
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_558_PIC_465:
                // != TRUE, as in 376: a truth test loses the match
                if (DAT_UnitsState.hasEngineerSelected != TRUE || DAT_UnitsState.returnFirstSelectedEngineer() == 0) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                break;
            // default's body again: "case 217: default:" drops 217's own jump table entry
            case OpenSHC::Rendering::Enums::GDI_INTERFACE_ICONS_2_217_PIC_303:
                if (DAT_UnitsState.hasEngineerSelected
                    || DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == Map::Units::UT_INVALID) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                break;
            default:
                // one || test: as two ifs the match is lost
                if (DAT_UnitsState.hasEngineerSelected
                    || DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == Map::Units::UT_INVALID) {
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                break;
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
            DAT_ButtonUnknownZero = FALSE;
        }

    }
}
}
