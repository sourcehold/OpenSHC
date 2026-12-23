#include "../BuildingsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/PlayerDataBuildingCategoryEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState_CageDog.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using Map::MappersEnum;
        using OpenSHC::DE::SHCDE::eSFX;
        using OpenSHC::Game::GameMode;
        using OpenSHC::Game::GameMode2;
        using OpenSHC::Game::Player::PlayerDataBuildingCategoryEnum;
        using OpenSHC::Game::Resources::ResourceType;
        using OpenSHC::Map::MapType2;
        using OpenSHC::Map::Buildings::BuildingLogicalState;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Entities::EntityType;
        using OpenSHC::Map::Units::UnitInstructionType;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
        using OpenSHC::UI::Enums::MenuViewType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00420D20
        int BuildingsState::setupBuildingData(int playerID, uint x, uint y, int averageHeight,
            BuildingType buildingType, uint width, int playerID_dup, int variationIndex)
        {
            // Places a new building of the type at (x, y) and returns its ID, or 0 if it cannot be placed.
            //
            // Matching note: the original places the outpost case after the final return and jumps back to the
            // tail; we emit it in source order. Moving the case, a default label, an early break in the dog cage
            // case, wrapping it in a block, do/while or inner switch, splitting its two labels, a goto to a copy
            // after the return and a loop over the dogs all keep it inline. Ending only the outpost case with its
            // own copy of the tail and return does outline it, but also merges the tail into the category cases
            // (much worse).
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                playerID_dup = 0;
            }
            if (x > 399 || y > 399) {
                return 0;
            }
            if (DAT_ViewportRenderState.validTiles[y * 400 + x] == 0) {
                return 0;
            }

            // Find a free building slot (logicalState 0)
            int buildingID;
            for (buildingID = 1; buildingID < countof(this->buildings); ++buildingID) {
                if (this->buildings[buildingID].logicalState == 0) {
                    break;
                }
                if (buildingID >= 1999) {
                    return 0;
                }
            }
            if (buildingID >= this->maxBuildingsCount) {
                this->maxBuildingsCount = buildingID + 1;
            }
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Building), 0, &this->buildings[buildingID]);

            // New buildings are snoozed if the other buildings of the type are
            int const sameTypeID = this->findFirstBuildingIDForPlayerAndType(playerID, buildingType);
            if (sameTypeID != 0 && this->buildings[sameTypeID].sleeping) {
                this->buildings[buildingID].sleeping = true;
            }
            --this->freeBuildingSlots;
            this->buildings[buildingID].uid = DAT_GameCore.uniqueGameObjectTracker;
            ++DAT_GameCore.uniqueGameObjectTracker;
            this->buildings[buildingID].owner = playerID;
            this->buildings[buildingID].logicalState = BLS_INITIAL;
            this->buildings[buildingID].widthOrHeight = width;
            // y before x: the other order makes MSVC keep the field addresses for the cesspit case from here
            this->buildings[buildingID].y = y;
            this->buildings[buildingID].x = x;
            this->buildings[buildingID].buildingType = buildingType;
            this->buildings[buildingID].currentTilePositionAdjusted
                = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            this->buildings[buildingID].microX = x * 8;
            this->buildings[buildingID].microY = y * 8;
            this->buildings[buildingID].terrainHeight = averageHeight;

            // Decorations use their own sprite variations
            int variation;
            if (buildingType == BT_GARDEN) {
                this->buildings[buildingID].ffBuildingVariation
                    = DAT_BuildingDefinedData.GardenVariations[variationIndex];
                variation = 15;
            } else if (buildingType == BT_RUINS) {
                this->buildings[buildingID].ffBuildingVariation
                    = DAT_BuildingDefinedData.UnknownVariations[variationIndex];
                variation = 15;
            } else if (buildingType == BT_CESSPIT) {
                this->buildings[buildingID].ffBuildingVariation
                    = DAT_BuildingDefinedData.CesspitVariations[variationIndex];
                variation = 15;
            } else if (buildingType == BT_STATUE) {
                this->buildings[buildingID].ffBuildingVariation
                    = DAT_BuildingDefinedData.StatueVariations[variationIndex];
                variation = 15;
            } else if (buildingType == BT_SHRINE) {
                this->buildings[buildingID].ffBuildingVariation
                    = DAT_BuildingDefinedData.ShrineVariations[variationIndex];
                variation = 15;
            } else if (buildingType == BT_POND) {
                this->buildings[buildingID].ffBuildingVariation
                    = DAT_BuildingDefinedData.PondVariations[variationIndex];
                variation = 15;
            } else {
                variation = variationIndex;
                this->buildings[buildingID].ffBuildingVariation = 0;
            }
            this->buildings[buildingID].renderColorPlayerID = playerID_dup;
            this->buildings[buildingID].buildingVariation = variation;
            this->buildings[buildingID].oldVisualActiveState = -1;
            this->buildings[buildingID].randomSeed = SEC_RNG.currentNumber2;
            SEC_RNG.nextRandomNumber2();

            // Rendering data. The store through a short pointer is load-bearing: the plain field store (the
            // field is a short) changes register allocation, measured 0.98 -> 0.80
            *(short*)&this->buildings[buildingID].spriteSheetID
                = DAT_BuildingDefinedData.Building_SpriteSheet_ID_Array_1[buildingType].shortValue;
            this->buildings[buildingID].spriteID = DAT_BuildingDefinedData.Building_Sprite_ID_Array_1[buildingType]
                + this->buildings[buildingID].ffBuildingVariation;
            this->buildings[buildingID].visuallyActiveSpriteID
                = DAT_BuildingDefinedData.VisuallyActiveSpriteIDOffsets[buildingType];
            this->buildings[buildingID].gfxOffset = DAT_BuildingDefinedData.GFXOffsets[buildingType];
            this->buildings[buildingID].gfxOffset2 = DAT_BuildingDefinedData.Building_Sprite_ID_Array_2[buildingType];
            this->buildings[buildingID].gfxOffset3 = DAT_BuildingDefinedData.GFXOffsets3[buildingType];
            this->buildings[buildingID].spriteOffetX = DAT_BuildingDefinedData.SpriteOffsets1[buildingType][0][0];
            this->buildings[buildingID].spriteOffetY = DAT_BuildingDefinedData.SpriteOffsets1[buildingType][1][0];
            this->buildings[buildingID].animAdvanceThrottle
                = DAT_BuildingDefinedData.AnimAdvanceThrottles[buildingType];
            this->buildings[buildingID].animationFrame = 0;
            this->buildings[buildingID].stateAnimationFrame = 0;
            this->buildings[buildingID].extraAnimationFrame1 = 0;
            this->buildings[buildingID].extraAnimationFrame2 = 0;
            this->buildings[buildingID].extraAnimationFrame3 = 0;
            this->buildings[buildingID].spriteID2 = DAT_BuildingDefinedData.SpriteIDs2[buildingType].shortValue;
            this->buildings[buildingID].animStateCounterTracker = 0;
            this->buildings[buildingID].animStateCounter = 0;

            // Buildings of AI players in multiplayer cannot be set on fire for a longer time
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                || DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                || DAT_GameSynchronyState.currentAIArray[playerID] == 0) {
                this->buildings[buildingID].cooldownTimer = BFC_NEW_BUILDING;
            } else {
                this->buildings[buildingID].cooldownTimer = BFC_NEW_AI_BUILDING_IN_MULTIPLAYER;
            }
            this->buildings[buildingID].currentlyNeededEmployeeCount = 0;
            this->buildings[buildingID].renderAnimation = 0;
            this->buildings[buildingID].hasMiscDisplayAndAnimation = 1;
            this->buildings[buildingID].numberOfPopulationProvided
                = DAT_BuildingDefinedData.BuildingNumberOfPopulationProvided[buildingType].shortValue;
            this->buildings[buildingID].buildingTypeBasedEmployeeCount
                = DAT_BuildingDefinedData.EmployeeCountPerBuildingType[buildingType].shortValue;
            this->buildings[buildingID].castsNoShadow
                = DAT_BuildingDefinedData.BuildingCastsNoShadowDefaults[buildingType].shortValue;
            this->buildings[buildingID].flag1 = DAT_BuildingDefinedData.BuildingFlag1Defaults[buildingType].shortValue;
            this->buildings[buildingID].isFortification
                = DAT_BuildingDefinedData.BuildingIsFortificationDefaults[buildingType].byteValue;
            this->buildings[buildingID].flag2 = DAT_BuildingDefinedData.BuildingFlag2Defaults[buildingType].shortValue;
            this->buildings[buildingID].currentHealth = this->buildings[buildingID].maxHealth
                = DAT_BuildingDefinedData.BuildingHP[buildingType].shortValue;
            this->buildings[buildingID].buildMonthOrBuildOrder
                = DAT_GameState.mapAndTime.month + DAT_GameState.mapAndTime.year * 12;
            this->setBuildingInitialEntryTileTry(buildingID, 0);
            this->determineBuildingEntranceFromKeepArea(buildingID, 1, FALSE);

            // Building type specific setup
            switch (buildingType) {
            case BT_DAIRYFARM:
                this->tileGraphicsRefreshCountdown = 3;
                // fallthrough
            case BT_WHEATFARM:
            case BT_HOPFARM:
            case BT_APPLEFARM:
                this->setBuildingInitialEntryTileTry(buildingID, 0);
                this->determineBuildingEntranceFromKeepArea(buildingID, 1, FALSE);
                break;
            case BT_OXTETHER:
                this->buildings[buildingID].animationTickCounter = 50;
                break;
            case BT_SIGNPOST:
                this->buildings[buildingID].hasMiscDisplayAndAnimation = 0;
                DAT_GameState.addSignpostToBuildingEntryData(buildingID);
                break;
            case BT_MANORHOUSE:
            case BT_STONEKEEP:
            case BT_STRONGHOLD:
            case BT_KEEPFOUR:
            case BT_KEEPFIVE:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_KEEP);
                if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
                    && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT) {
                    DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = OpenSHC::UI::Enums::BASMTT_HUNTERSHUT;
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
                    DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
                }
                break;
            case BT_CAMPGROUND:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_CAMPGROUND);
                break;
            case BT_STOCKPILE:
                this->buildings[buildingID].hasMiscDisplayAndAnimation = 0;
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_STOCKPILE);
                break;
            case BT_GRANARY:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_GRANARY);
                break;
            case BT_ARMORY:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_ARMORY);
                break;
            case BT_MARKETPLACE:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_MARKETPLACE);
                break;
            case BT_ENGINEERSGUILD:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_ENGINEERSGUILD);
                break;
            case BT_TUNNELERSGUILD:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_TUNNELERSGUILD);
                break;
            case BT_MERCENARYPOST:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_MERCENARYPOST);
                break;
            case BT_BARRACKS:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_BARRACKS);
                break;
            case BT_BLACKSMITH:
                if (DAT_GameCore.swordProducible_logic != 0) {
                    this->buildings[buildingID].producedItemTypeNext = OpenSHC::Game::Resources::RT_SWORD;
                    this->buildings[buildingID].producedItemType = OpenSHC::Game::Resources::RT_SWORD;
                } else {
                    this->buildings[buildingID].producedItemTypeNext = OpenSHC::Game::Resources::RT_MACE;
                    this->buildings[buildingID].producedItemType = OpenSHC::Game::Resources::RT_MACE;
                }
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1
                    && DAT_GameCore.missionNumber1to20 == 36) {
                    this->buildings[buildingID].producedItemTypeNext = OpenSHC::Game::Resources::RT_MACE;
                    this->buildings[buildingID].producedItemType = OpenSHC::Game::Resources::RT_MACE;
                }
                break;
            case BT_POLETURNER:
                this->buildings[buildingID].producedItemTypeNext = OpenSHC::Game::Resources::RT_SPEAR;
                this->buildings[buildingID].producedItemType = OpenSHC::Game::Resources::RT_SPEAR;
                break;
            case BT_FLETCHER:
                this->buildings[buildingID].producedItemTypeNext = OpenSHC::Game::Resources::RT_BOW;
                this->buildings[buildingID].producedItemType = OpenSHC::Game::Resources::RT_BOW;
                break;
            case BT_FIREBALLISTA:
            case BT_CATAPULT:
            case BT_TREBUCHET:
            case BT_SIEGE_TOWER:
            case BT_BATTERING_RAM:
            case BT_SHIELD:
                this->buildings[buildingID].renderColorPlayerID = playerID;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                    DAT_UnitsState.relayTribeInstruction(this->DAT_DraggedTileCountVerified,
                        OpenSHC::Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING, buildingID,
                        this->buildings[buildingID].uid, 0);
                }
                break;
            case BT_TUNNEL_CONSTRUCTION:
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                    DAT_UnitsState.relayTribeInstruction(this->DAT_DraggedTileCountVerified, (UnitInstructionType)21,
                        buildingID, this->buildings[buildingID].uid, 0);
                }
                break;
            case BT_HOVEL:
            case BT_HOUSE:
                this->buildings[buildingID].maxOccupants = (this->buildings[buildingID].randomSeed >> 5) % 3 + 1;
                break;
            case BT_OILSMELTER:
                DAT_GameState.computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
                    buildingID, playerID, OpenSHC::Game::Player::PDBCE_OILSMELTER);
                // The oil smelters of siege maps start full
                if ((DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                        || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT)
                    && DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE) {
                    this->buildings[buildingID].resources[OpenSHC::Game::Resources::RT_PITCH]
                        = DAT_BuildingDefinedData.StorageLimitResourceTypeArray[OpenSHC::Game::Resources::RT_PITCH];
                }
                break;
            case BT_KILLINGPIT:
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    this->buildings[buildingID].state = -1;
                }
                break;
            case BT_CESSPIT: {
                // Flies and a poison cloud in the middle of the cesspit. The position is read from the fields; x
                // through a reference, which keeps its address in a temporary as the original does
                int const halfSize = (int)width / 2;
                short const& buildingX = this->buildings[buildingID].x;
                DAT_EntityState.spawnProjectileEntity(0, 0, 0, (buildingX + halfSize) * 8,
                    (this->buildings[buildingID].y + halfSize) * 8,
                    DAT_TileMapState.HeightLayer
                        [DAT_ViewportRenderState.translationMatrix[this->buildings[buildingID].y + halfSize].addXgetTile
                            + buildingX + halfSize],
                    0, 0, 0, OpenSHC::Map::Entities::ET_COW_POISON_CLOUD, 0);
                DAT_SFXState.playSFXAtLocation(
                    buildingX + halfSize, this->buildings[buildingID].y + halfSize, OpenSHC::DE::SHCDE::FX_FLIES);
                break;
            }
            case BT_DOGCAGE:
                this->setBuildingInitialEntryTileTry(buildingID, 0);
                this->determineBuildingEntranceFromKeepArea(buildingID, 1, FALSE);
                for (int i = 0; i < 4; ++i) {
                    this->buildings[buildingID].insideUnitID[i] = 0;
                    this->buildings[buildingID].insideUnitUID[i] = 0;
                }
                // Every cage holds four dogs. Written out because the copies differ (dogs 3 and 4 read the height
                // through the global instance, only the last sets unitRef); a loop measured 0.98 -> 0.45
                {
                    int const dogID = DAT_UnitsState.spawnUnit(0, playerID,
                        this->buildings[buildingID].buildingEntryX * 8, this->buildings[buildingID].buildingEntryY * 8,
                        this->buildings[buildingID].terrainHeight, OpenSHC::Map::Units::UT_CAGEDOG);
                    if (dogID != 0) {
                        DAT_UnitsState.units[dogID].workplaceBuildingID_1 = buildingID;
                        DAT_UnitsState.units[dogID].workplaceBuildingUID = this->buildings[buildingID].uid;
                        DAT_UnitsState.commitUnitLocation(dogID);
                        DAT_UnitsState.units[dogID].state.cageDog = OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL;
                        DAT_UnitsState.units[dogID].cagedogReleaseCheckMoment = 0;
                        this->buildings[buildingID].insideUnitID[0] = dogID;
                        this->buildings[buildingID].insideUnitUID[0] = DAT_UnitsState.units[dogID].uid;
                    }
                }
                {
                    int const dogID = DAT_UnitsState.spawnUnit(0, playerID,
                        this->buildings[buildingID].buildingEntryX * 8, this->buildings[buildingID].buildingEntryY * 8,
                        this->buildings[buildingID].terrainHeight, OpenSHC::Map::Units::UT_CAGEDOG);
                    if (dogID != 0) {
                        DAT_UnitsState.units[dogID].workplaceBuildingID_1 = buildingID;
                        DAT_UnitsState.units[dogID].workplaceBuildingUID = this->buildings[buildingID].uid;
                        DAT_UnitsState.commitUnitLocation(dogID);
                        DAT_UnitsState.units[dogID].state.cageDog = OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL;
                        DAT_UnitsState.units[dogID].cagedogReleaseCheckMoment = 1;
                        this->buildings[buildingID].insideUnitID[1] = dogID;
                        this->buildings[buildingID].insideUnitUID[1] = DAT_UnitsState.units[dogID].uid;
                    }
                }
                {
                    int const dogID = DAT_UnitsState.spawnUnit(0, playerID,
                        this->buildings[buildingID].buildingEntryX * 8, this->buildings[buildingID].buildingEntryY * 8,
                        DAT_BuildingsState.buildings[buildingID].terrainHeight, OpenSHC::Map::Units::UT_CAGEDOG);
                    if (dogID != 0) {
                        DAT_UnitsState.units[dogID].workplaceBuildingID_1 = buildingID;
                        DAT_UnitsState.units[dogID].workplaceBuildingUID = this->buildings[buildingID].uid;
                        DAT_UnitsState.commitUnitLocation(dogID);
                        DAT_UnitsState.units[dogID].state.cageDog = OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL;
                        DAT_UnitsState.units[dogID].cagedogReleaseCheckMoment = 2;
                        this->buildings[buildingID].insideUnitID[2] = dogID;
                        this->buildings[buildingID].insideUnitUID[2] = DAT_UnitsState.units[dogID].uid;
                    }
                }
                {
                    // the fourth dog's ID lives in the variation index parameter: the original keeps it in that
                    // parameter's stack slot, the first three in another one
                    variationIndex = DAT_UnitsState.spawnUnit(0, playerID,
                        this->buildings[buildingID].buildingEntryX * 8, this->buildings[buildingID].buildingEntryY * 8,
                        DAT_BuildingsState.buildings[buildingID].terrainHeight, OpenSHC::Map::Units::UT_CAGEDOG);
                    if (variationIndex != 0) {
                        DAT_UnitsState.units[variationIndex].workplaceBuildingID_1 = buildingID;
                        DAT_UnitsState.units[variationIndex].workplaceBuildingUID = this->buildings[buildingID].uid;
                        DAT_UnitsState.commitUnitLocation(variationIndex);
                        DAT_UnitsState.units[variationIndex].state.cageDog
                            = OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL;
                        DAT_UnitsState.units[variationIndex].cagedogReleaseCheckMoment = 3;
                        this->buildings[buildingID].insideUnitID[3] = variationIndex;
                        this->buildings[buildingID].insideUnitUID[3] = DAT_UnitsState.units[variationIndex].uid;
                        // UID first: the original stores the ID first, but that order gives the UID copy eax instead of
                        // ecx
                        this->buildings[buildingID].unitRefUID = DAT_UnitsState.units[variationIndex].uid;
                        this->buildings[buildingID].unitRefID = variationIndex;
                    }
                }
                break;
            case BT_OUTPOST_EUROPEAN:
            case BT_OUTPOST_ARABIAN:
                this->buildings[buildingID].enabledUnitGroupMask = 255;
                this->buildings[buildingID].sizeSetting = 1;
                this->buildings[buildingID].delaySetting = 0;
                this->buildings[buildingID].garrisonTarget_OR_tetheredUnitCount
                    = SEC_RNG.currentNumber2 % OPG_RANDOM_RANGE + OPG_MIN_SIZE;
                SEC_RNG.nextRandomNumber2();
                this->buildings[buildingID].actionTimer = OPG_TICKS_BETWEEN_CHECKS;
                break;
            }

            DAT_BuildingsState.miscDisplayLayersRebuilt = 1;
            if (this->isFearFactorBuilding(buildingID)) {
                DAT_BuildingsState.recomputeAllFearFactors();
            }
            if (this->isReligiousBuilding(buildingID)) {
                DAT_GameState.recomputeReligionBonuses();
            }
            return buildingID;
        }

    }
}
}
