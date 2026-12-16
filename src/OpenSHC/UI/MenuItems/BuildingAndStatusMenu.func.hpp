/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp'
*/

#pragma once

#include "OpenSHC/Game/Player/Enums/StorageMarketFailStateEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/Enums/GateCommand.hpp"
#include "OpenSHC/Map/Units/EuroRecruitableState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu_Func {

            using OpenSHC::Game::Player::Enums::StorageMarketFailStateEnum;
            using OpenSHC::Game::Resources::ResourceType;
            using OpenSHC::Map::Buildings::Enums::GateCommand;
            using OpenSHC::Map::Units::EuroRecruitableState;
            using OpenSHC::Map::Units::UnitType;
            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00439890,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_StopBuildingOrPeasantBinkPlayback)
            MenuItemActionHandler_BuildingAndStatusMenu_StopBuildingOrPeasantBinkPlayback;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0043A850,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_Unknown_Countdown)
            MenuItemActionHandler_BuildingAndStatusMenu_Unknown_Countdown;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0043A860,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_BuildingHelpTextButton)
            MenuItemActionHandler_BuildingAndStatusMenu_BuildingHelpTextButton;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043A880,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_BuildingHelpTextButton)
            MenuItemRenderFunction_BuildingAndStatusMenu_BuildingHelpTextButton;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043A8C0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_BarracksAndMercenaryPostHelpText)
            MenuItemRenderFunction_BuildingAndStatusMenu_BarracksAndMercenaryPostHelpText;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043A8E0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextUpperRight)
            MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextUpperRight;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043A960,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextDownRight)
            MenuItemRenderFunction_BuildingAndStatusMenu_AvailablePeasantsTextDownRight;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043E490,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_StatusMenuButtons)
            MenuItemActionHandler_BuildingAndStatusMenu_StatusMenuButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043E4E0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_StatusMainMenuButtons)
            MenuItemRenderFunction_BuildingAndStatusMenu_StatusMainMenuButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0043F2B0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_PopularityMenuSwitchButtonUnk)
            MenuItemActionHandler_BuildingAndStatusMenu_PopularityMenuSwitchButtonUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043F2C0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_PopularityMenuSwitchButton)
            MenuItemRenderFunction_BuildingAndStatusMenu_PopularityMenuSwitchButton;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043FBB0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_DisableFoodType)
            MenuItemActionHandler_BuildingAndStatusMenu_DisableFoodType;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int foodType, ...), false, Address::SHC_3BB0A8C1_0x0043FBF0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_DisableFoodType)
            MenuItemRenderFunction_BuildingAndStatusMenu_DisableFoodType;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0043FC80,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_ArmySwitchButton)
            MenuItemActionHandler_BuildingAndStatusMenu_ArmySwitchButton;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0043FCA0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusSwitchButton)
            MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusSwitchButton;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x0043FCB0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusReturn)
            MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusReturn;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00440280,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_ReturnToBuildMenu)
            MenuItemActionHandler_BuildingAndStatusMenu_ReturnToBuildMenu;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004476B0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus)
            MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004649C0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_Unknown_Min1)
            MenuItemActionHandler_BuildingAndStatusMenu_Unknown_Min1;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004649D0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_BarracksWeaponAvailability)
            MenuItemRenderFunction_BuildingAndStatusMenu_BarracksWeaponAvailability;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00464D90,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_UnknownMin1Unk)
            MenuItemActionHandler_BuildingAndStatusMenu_UnknownMin1Unk;

            MACRO_FUNCTION_RESOLVER(EuroRecruitableState(__cdecl*)(int barrackUnitIdUnk), false,
                Address::SHC_3BB0A8C1_0x00464DA0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::IsEuroUnitRecruitableUnk)
            IsEuroUnitRecruitableUnk;

            MACRO_FUNCTION_RESOLVER(EuroRecruitableState(__cdecl*)(UnitType unitType), false,
                Address::SHC_3BB0A8C1_0x00464E80,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::GetUnitRecruitPermission)
            GetUnitRecruitPermission;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int playerID, int unitType, undefined4 recruitmentBuildingID), false,
                Address::SHC_3BB0A8C1_0x00464EF0, &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionRecruitUnit)
            ActionRecruitUnit;

            MACRO_FUNCTION_RESOLVER(BOOLEnum(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x00465040,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::HasEnoughGold)
            HasEnoughGold;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00465080,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForLadderman)
            CheckIfEnoughGoldForLadderman;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004650A0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForMonk)
            CheckIfEnoughGoldForMonk;

            MACRO_FUNCTION_RESOLVER(BOOLEnum(__cdecl*)(UnitType param_1), false, Address::SHC_3BB0A8C1_0x004650C0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckGoldResource)
            CheckGoldResource;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004650F0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForTunneler)
            CheckIfEnoughGoldForTunneler;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(ResourceType _weapon, ...), false, Address::SHC_3BB0A8C1_0x00465110,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_WorkshopWeaponSelection)
            MenuItemRenderFunction_BuildingAndStatusMenu_WorkshopWeaponSelection;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(ResourceType weapon, ...), false, Address::SHC_3BB0A8C1_0x00465200,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_WorkshopWeaponSelection)
            MenuItemActionHandler_BuildingAndStatusMenu_WorkshopWeaponSelection;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(undefined4 playerID, int buildingID, int producedItemType, int buildingUID), false,
                Address::SHC_3BB0A8C1_0x004652A0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionSetBuildingProductionType)
            ActionSetBuildingProductionType;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004652D0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_DrawbridgeOpenClose)
            MenuItemRenderFunction_BuildingAndStatusMenu_DrawbridgeOpenClose;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00465360,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_DrawbridgeOpenClose)
            MenuItemActionHandler_BuildingAndStatusMenu_DrawbridgeOpenClose;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(undefined4 param_1, int buildingID, int value, int buildingUID),
                false, Address::SHC_3BB0A8C1_0x004653B0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionOpenOrCloseDrawbridge)
            ActionOpenOrCloseDrawbridge;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004653F0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_GatehouseOpenClose)
            MenuItemRenderFunction_BuildingAndStatusMenu_GatehouseOpenClose;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00465480,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_GatehouseOpenClose)
            MenuItemActionHandler_BuildingAndStatusMenu_GatehouseOpenClose;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(undefined4 playerID, int buildingID, GateCommand newGateState, int buildingUID), false,
                Address::SHC_3BB0A8C1_0x004654F0, &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionGateOpenOrClose)
            ActionGateOpenOrClose;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int param_2, int* minValue, int* maxValue, int* currentValue), false,
                Address::SHC_3BB0A8C1_0x00465560,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_TaxSlider)
            MenuItemActionHandler_BuildingAndStatusMenu_TaxSlider;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int thumbYPos, int param_3, int thumbHeight, BOOL isDragged), false,
                Address::SHC_3BB0A8C1_0x00465630,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_HorizontalSlider)
            MenuItemRenderFunction_BuildingAndStatusMenu_HorizontalSlider;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004656A0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_TaxArrowButtons)
            MenuItemActionHandler_BuildingAndStatusMenu_TaxArrowButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00465700,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionQueueChangeTaxes)
            ActionQueueChangeTaxes;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004657B0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_TaxArrowButtons)
            MenuItemRenderFunction_BuildingAndStatusMenu_TaxArrowButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int playerID, int taxesSetting), false,
                Address::SHC_3BB0A8C1_0x00465800, &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionChangeTaxes)
            ActionChangeTaxes;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00465820,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_ChangeRations)
            MenuItemActionHandler_BuildingAndStatusMenu_ChangeRations;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int playerID, int rationsSetting), false,
                Address::SHC_3BB0A8C1_0x00465890, &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionChangeRations)
            ActionChangeRations;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004658B0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_GeneralButtonRender)
            MenuItemRenderFunction_BuildingAndStatusMenu_GeneralButtonRender;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00465920,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_MarketMenuChangeButtons)
            MenuItemActionHandler_BuildingAndStatusMenu_MarketMenuChangeButtons;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00465950,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_SelectBuySellGoods)
            MenuItemRenderFunction_BuildingAndStatusMenu_SelectBuySellGoods;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004659E0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_SelectBuySellGoods)
            MenuItemActionHandler_BuildingAndStatusMenu_SelectBuySellGoods;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00465A20,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_BuySellMenuButtonsAndHands)
            MenuItemRenderFunction_BuildingAndStatusMenu_BuySellMenuButtonsAndHands;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(StorageMarketFailStateEnum state, ResourceType resource), false,
                Address::SHC_3BB0A8C1_0x00465DB0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetStorageMarketFailState)
            SetStorageMarketFailState;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int playerID, int buyOrSell, ResourceType resourceType), false,
                Address::SHC_3BB0A8C1_0x00465E60, &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionBuyOrSell)
            ActionBuyOrSell;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, int param_2), false, Address::SHC_3BB0A8C1_0x00465F20,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionAcquireAmmunitionOrPlanToBuyStone)
            ActionAcquireAmmunitionOrPlanToBuyStone;

            MACRO_FUNCTION_RESOLVER(short*(__cdecl*)(int playerID, int param_2), false,
                Address::SHC_3BB0A8C1_0x00465F90,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionSelectionReplenishAmmo)
            ActionSelectionReplenishAmmo;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004660B0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_BuildingSleep)
            MenuItemActionHandler_BuildingAndStatusMenu_BuildingSleep;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int playerID, int buildingType), false,
                Address::SHC_3BB0A8C1_0x004660F0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionSetBuildingSleepState)
            ActionSetBuildingSleepState;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00466160,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_RepairBuildingButton)
            MenuItemActionHandler_BuildingAndStatusMenu_RepairBuildingButton;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int playerID, int buildingID, int requiredWood, int requiredStone, int gameObjectID),
                false, Address::SHC_3BB0A8C1_0x00466260,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionRepairTower)
            ActionRepairTower;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466320,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_RepairBuildingButton)
            MenuItemRenderFunction_BuildingAndStatusMenu_RepairBuildingButton;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int displayColor, int buildingID, int buildingUID), false,
                Address::SHC_3BB0A8C1_0x00466430, &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionReleaseDogs)
            ActionReleaseDogs;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466620,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_OutpostUnitSelection)
            MenuItemRenderFunction_BuildingAndStatusMenu_OutpostUnitSelection;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466710,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_OutpostUnitSelection)
            MenuItemActionHandler_BuildingAndStatusMenu_OutpostUnitSelection;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int param_2, int* minValue, int* maxValue, int* currentValue), false,
                Address::SHC_3BB0A8C1_0x00466730,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_OutpostSliderSize)
            MenuItemActionHandler_BuildingAndStatusMenu_OutpostSliderSize;

            MACRO_FUNCTION_RESOLVER(
                void(__cdecl*)(int param_1, int param_2, int* minValue, int* maxValue, int* currentValue), false,
                Address::SHC_3BB0A8C1_0x00466810,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_OutpostSliderDelay)
            MenuItemActionHandler_BuildingAndStatusMenu_OutpostSliderDelay;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466950,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_BarrackUnitPortraits)
            MenuItemActionHandler_BuildingAndStatusMenu_BarrackUnitPortraits;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466AB0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_MercenaryPostPortraits)
            MenuItemRenderFunction_BuildingAndStatusMenu_MercenaryPostPortraits;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466C20,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_EngineerAndMonkPortraits)
            MenuItemRenderFunction_BuildingAndStatusMenu_EngineerAndMonkPortraits;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466D10,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemRenderFunction_BuildingAndStatusMenu_TunnelerPortrait)
            MenuItemRenderFunction_BuildingAndStatusMenu_TunnelerPortrait;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00466E00,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetEnoughGoldForRequestedUnitToTrueUnk)
            SetEnoughGoldForRequestedUnitToTrueUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00466E10,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::DisableMercPostPortraits)
            DisableMercPostPortraits;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466E20,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_EngineerAndMonkPortraits)
            MenuItemActionHandler_BuildingAndStatusMenu_EngineerAndMonkPortraits;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00466F60,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_TunnelerPortrait)
            MenuItemActionHandler_BuildingAndStatusMenu_TunnelerPortrait;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x00467040,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_BuySellMenuButtonsAndHands)
            MenuItemActionHandler_BuildingAndStatusMenu_BuySellMenuButtonsAndHands;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int barrackUnitIdUnk, ...), false, Address::SHC_3BB0A8C1_0x004672F0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_BarrackMenuClick)
            MenuItemActionHandler_BuildingAndStatusMenu_BarrackMenuClick;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1, ...), false, Address::SHC_3BB0A8C1_0x004674C0,
                &OpenSHC::UI::MenuItems::BuildingAndStatusMenu::
                    MenuItemActionHandler_BuildingAndStatusMenu_MercenaryPostPortraits)
            MenuItemActionHandler_BuildingAndStatusMenu_MercenaryPostPortraits;

        } // namespace BuildingAndStatusMenu_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
