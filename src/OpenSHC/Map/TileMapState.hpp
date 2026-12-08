/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/TileMapState.hpp'
*/

#pragma once

#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/Commands/MappersEnumShort.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnumInt.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailStateInt.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementWarningInt.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingTilePlacementResult.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Enums/EditorAffectTypeInt.hpp"
#include "OpenSHC/Map/Enums/HitSoundMaterialInt.hpp"
#include "OpenSHC/Map/Enums/LoweredViewTransition.hpp"
#include "OpenSHC/Map/Enums/LoweredViewTransitionInt.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/Enums/MapOrientationInt.hpp"
#include "OpenSHC/Map/Enums/MoatStageInt.hpp"
#include "OpenSHC/Map/Enums/TerrainHeightBrushModeShort.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/Moat.hpp"
#include "OpenSHC/Map/PitchDitch.hpp"
#include "OpenSHC/Map/Rocks/Enums/EditorRockType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Commands::MappersEnum;
    using OpenSHC::Commands::MappersEnumShort;
    using OpenSHC::IO::PackagedFileMagicNum;
    using OpenSHC::Map::Moat;
    using OpenSHC::Map::PitchDitch;
    using OpenSHC::Map::Buildings::BuildingFailReasonEnumInt;
    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::Map::Buildings::BuildingTypeShort;
    using OpenSHC::Map::Buildings::Enums::BuildingPlacementFailStateInt;
    using OpenSHC::Map::Buildings::Enums::BuildingPlacementWarningInt;
    using OpenSHC::Map::Buildings::Enums::BuildingTilePlacementResult;
    using OpenSHC::Map::Enums::CardinalDirection;
    using OpenSHC::Map::Enums::EditorAffectTypeInt;
    using OpenSHC::Map::Enums::HitSoundMaterialInt;
    using OpenSHC::Map::Enums::LoweredViewTransition;
    using OpenSHC::Map::Enums::LoweredViewTransitionInt;
    using OpenSHC::Map::Enums::MapOrientation;
    using OpenSHC::Map::Enums::MapOrientationInt;
    using OpenSHC::Map::Enums::MoatStageInt;
    using OpenSHC::Map::Enums::TerrainHeightBrushModeShort;
    using OpenSHC::Map::LogicHelpers::Logic1;
    using OpenSHC::Map::LogicHelpers::Logic2;
    using OpenSHC::Map::Rocks::Enums::EditorRockType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x00554A88
    class TileMapState {
    public:
        int directionTranslationMatrix[400][8]; // 0x00000000 length: 12800
        int yArray1[400]; // 0x00003200 length: 1600
        int heightBasedScreenYOffset[256]; // 0x00003840 length: 1024
        int unusedTileMap[80400]; // 0x00003C40 length: 321600
        ushort GfxLayer[80400]; // 0x00052480 length: 160800
        ushort AlphaGFXLayer[80400]; // 0x000798A0 length: 160800
        ushort ConstructionGFXLayer[80400]; // 0x000A0CC0 length: 160800
        ushort PillarGFXLayer[80400]; // 0x000C80E0 length: 160800
        ushort WallGFXLayer[80400]; // 0x000EF500 length: 160800
        ushort FloatingLayer[80400]; // 0x00116920 length: 160800
        short RandomLayer[80400]; // 0x0013DD40 length: 160800
        int LogicLayer[80400]; // 0x00165160 length: 321600
        byte unknownData1[1600]; // 0x001B39A0 length: 1600
        char Logic2Layer[80400]; // 0x001B3FE0 length: 80400
        byte unknownData2[400]; // 0x001C79F0 length: 400
        char ChangedLayer[80400]; // 0x001C7B80 length: 80400
        short OrganismLayer[80400]; // 0x001DB590 length: 160800
        short BuildingLayer[80400]; // 0x002029B0 length: 160800
        uchar BuildingWasLayer[80400]; // 0x00229DD0 length: 80400
        short UnitLayer[80400]; // 0x0023D7E0 length: 160800
        short EntityLayer[80400]; // 0x00264C00 length: 160800
        char EntityLayerLT25[80400]; // 0x0028C020 length: 80400
        byte HeightLayer[80400]; // 0x0029FA30 length: 80400
        byte DefaultHeightLayer[80400]; // 0x002B3440 length: 80400
        byte WallOwnerLayer[80400]; // 0x002C6E50 length: 80400
        uchar LuminesenceLayer[80400]; // 0x002DA860 length: 80400
        uchar ShowHiLayer[80400]; // 0x002EE270 length: 80400
        short MiscDisplayLayer[80400]; // 0x00301C80 length: 160800
        char DamageLayer[80400]; // 0x003290A0 length: 80400
        short MacroLayer[80400]; // 0x0033CAB0 length: 160800
        short PathConnectionLayer[80400]; // 0x00363ED0 length: 160800
        uchar PathLinkageLayer[80400]; // 0x0038B2F0 length: 80400
        uchar OccupancyLayer[80400]; // 0x0039ED00 length: 80400
        short CertainPathLayer[80400]; // 0x003B2710 length: 160800
        short WalkLayer[80400]; // 0x003D9B30 length: 160800
        char AIZoneLayer[80400]; // 0x00400F50 length: 80400
        uchar AIInfoLayer[80400]; // 0x00414960 length: 80400
        uchar unitDeathHeatMap[80400]; // 0x00428370 length: 80400
        uchar SEC_TileMap1104[80400]; // 0x0043BD80 length: 80400
        uchar SEC_PathfindingCostTileMap1105[9][80400]; // 0x0044F790 length: 723600
        int someIndex; // 0x00500220 length: 4
        int someLimit; // 0x00500224 length: 4
        int someYLike; // 0x00500228 length: 4
        int someYLikeLimit; // 0x0050022C length: 4
        char mapping40x40[40][40]; // 0x00500230 length: 1600
        Moat moats[16000]; // 0x00500870 length: 256000
        int currentMoatCount; // 0x0053F070 length: 4
        int moatTileCount; // 0x0053F074 length: 4
        undefined4 ALG_MoatXResult; // 0x0053F078 length: 4
        undefined4 ALG_MoatYResult; // 0x0053F07C length: 4
        int someMoatTile; // 0x0053F080 length: 4
        PitchDitch pitchDitches[4000]; // 0x0053F084 length: 80000
        int maxPitchDitchCount; // 0x00552904 length: 4
        undefined1 padding_0x552908[4]; // 0x00552908 length: 4
        short specialAreasArray[8]; // 0x0055290C length: 16
        int temporaryTerrainTypeIndex; // 0x0055291C length: 4
        int SEC_Section1052; // 0x00552920 length: 4
        int SEC_Section1053; // 0x00552924 length: 4
        int SEC_Section1054; // 0x00552928 length: 4
        int temporaryTerrainTypeArray[1000]; // 0x0055292C length: 4000
        int temporaryTerrainTypeBinaryArray[1000]; // 0x005538CC length: 4000
        BOOLEnum forceUpdateLogicalAndMiscDisplayLayers; // 0x0055486C length: 4
        BOOLEnum forceUpdateTextureTilemap; // 0x00554870 length: 4
        BOOLEnum forceUpdateGFXLayers; // 0x00554874 length: 4
        BOOLEnum forceUpdateMacroLayerFlag; // 0x00554878 length: 4
        undefined4 field_0x55487c; // 0x0055487C length: 4
        undefined1 padding_0x554880[8]; // 0x00554880 length: 8
        undefined4 placedBuildingID; // 0x00554888 length: 4
        undefined4 gateOrientationVariant; // 0x0055488C length: 4
        MapOrientation rockOrientation; // 0x00554890 length: 4
        EditorRockType editorRockType; // 0x00554894 length: 4
        int lastTime; // 0x00554898 length: 4
        MapOrientationInt mapOrientation; // 0x0055489C length: 4
        undefined4 DAT_FutureMapOrientation; // 0x005548A0 length: 4
        int screenSouthEastDirection; // 0x005548A4 length: 4
        int screenEastDirection; // 0x005548A8 length: 4
        int screenSouthDirection; // 0x005548AC length: 4
        int screenSouthWestDirection; // 0x005548B0 length: 4
        int orientedRowStep; // 0x005548B4 length: 4
        LoweredViewTransition refreshCertainTileMap; // 0x005548B8 length: 4
        LoweredViewTransition refreshCertainTileMap_old; // 0x005548BC length: 4
        undefined4 counter1; // 0x005548C0 length: 4
        undefined4 refreshRelatedOne; // 0x005548C4 length: 4
        BOOLEnum disableElevationRendering; // 0x005548C8 length: 4
        BOOLEnum flatViewToggleValue1; // 0x005548CC length: 4
        undefined4 field_0x5548d0; // 0x005548D0 length: 4
        BOOLEnum flatViewToggleValue2; // 0x005548D4 length: 4
        undefined4 refreshRelatedTwo; // 0x005548D8 length: 4
        int savedEditorActiveBrush; // 0x005548DC length: 4
        int editorActiveBrush; // 0x005548E0 length: 4
        MappersEnum currentMapperCommand; // 0x005548E4 length: 4
        undefined4 DAT_BuildingSize; // 0x005548E8 length: 4
        int unitPlacementCount; // 0x005548EC length: 4
        BOOLEnum mapperMax; // 0x005548F0 length: 4
        undefined4 rockFlagStartNumber; // 0x005548F4 length: 4
        int unknownBrushRelated; // 0x005548F8 length: 4
        undefined4 editorSnapToMode; // 0x005548FC length: 4
        undefined4 unknownZero_0x554900; // 0x00554900 length: 4
        EditorAffectTypeInt editorAffectType; // 0x00554904 length: 4
        undefined4 wallCornerRotation; // 0x00554908 length: 4
        int dragStartX; // 0x0055490C length: 4
        int dragStartY; // 0x00554910 length: 4
        int dragEndX; // 0x00554914 length: 4
        int dragEndY; // 0x00554918 length: 4
        BOOLEnum illegalBuild; // 0x0055491C length: 4
        undefined4 field_0x554920; // 0x00554920 length: 4
        undefined4 maxWallHeightInPath; // 0x00554924 length: 4
        undefined4 DAT_ClickedTileX; // 0x00554928 length: 4
        undefined4 DAT_ClickedTileY; // 0x0055492C length: 4
        undefined4 skipPlacementCheck; // 0x00554930 length: 4
        BuildingPlacementFailStateInt buildingPlacementFail; // 0x00554934 length: 4
        BuildingFailReasonEnumInt buildingPlacementFailReason; // 0x00554938 length: 4
        BuildingPlacementWarningInt placementWarning; // 0x0055493C length: 4
        undefined4 uiBuildingRotation; // 0x00554940 length: 4
        undefined4 field_0x554944; // 0x00554944 length: 4
        undefined4 buildingSpriteSheetID_1; // 0x00554948 length: 4
        undefined4 buildingSpriteID1; // 0x0055494C length: 4
        undefined4 buildingSpriteID2; // 0x00554950 length: 4
        undefined4 cursorTargetID; // 0x00554954 length: 4
        int buildingHeightLimit; // 0x00554958 length: 4
        int buildingMinHeight; // 0x0055495C length: 4
        int buildingMaxHeight; // 0x00554960 length: 4
        int buildingMaxHeightDifference; // 0x00554964 length: 4
        undefined4 buildingPlacementProperty_3; // 0x00554968 length: 4
        undefined4 buildingPlacementProperty_4; // 0x0055496C length: 4
        undefined4 buildingPlacementProperty_5; // 0x00554970 length: 4
        undefined4 buildingPlacementProperty_6; // 0x00554974 length: 4
        undefined4 buildingPlacementProperty_7; // 0x00554978 length: 4
        undefined1 padding_0x55497c[4]; // 0x0055497C length: 4
        BOOLEnum wallDragButtonUp; // 0x00554980 length: 4
        int constructionTileCount; // 0x00554984 length: 4
        int DAT_WallTileCountCurrentDrag; // 0x00554988 length: 4
        undefined4 buildingX; // 0x0055498C length: 4
        undefined4 buildingY; // 0x00554990 length: 4
        undefined4 buildingOrientedPartIndex; // 0x00554994 length: 4
        BOOLEnum placementOnWall; // 0x00554998 length: 4
        BOOLEnum placementOnMoat; // 0x0055499C length: 4
        undefined4 savedCursorTile; // 0x005549A0 length: 4
        int showNoRubbleWhenDestroyingBuilding; // 0x005549A4 length: 4
        int destinationNearTargetX; // 0x005549A8 length: 4
        int destinationNearTargetY; // 0x005549AC length: 4
        int wallPlacementCost; // 0x005549B0 length: 4
        int DAT_TempBuildingRotation; // 0x005549B4 length: 4
        int field_0x5549b8; // 0x005549B8 length: 4
        undefined4 cursorAnimationTime; // 0x005549BC length: 4
        int cursorOverlayAnimationFrame; // 0x005549C0 length: 4
        undefined4 cursorOverlayImageBase; // 0x005549C4 length: 4
        undefined4 cursorOverlayGmID; // 0x005549C8 length: 4
        undefined4 flagAnimationDivisor; // 0x005549CC length: 4
        undefined4 flagAnimationFrame; // 0x005549D0 length: 4
        undefined4 DAT_SelectionIconType; // 0x005549D4 length: 4
        undefined4 pendingUnitCommand; // 0x005549D8 length: 4
        undefined1 padding_0x5549dc[8]; // 0x005549DC length: 8
        int shiftRelated0or3; // 0x005549E4 length: 4
        undefined4 instructionTargetUnitID; // 0x005549E8 length: 4
        undefined4 activeTacticalPower; // 0x005549EC length: 4
        undefined4 instructionTargetX; // 0x005549F0 length: 4
        undefined4 instructionTargetY; // 0x005549F4 length: 4
        undefined4 uiSelectedUnitIDUnk; // 0x005549F8 length: 4
        undefined4 DAT_SomeUNitUIDUIRelated; // 0x005549FC length: 4
        undefined4 field_0x554a00; // 0x00554A00 length: 4
        undefined4 field_0x554a04; // 0x00554A04 length: 4
        undefined4 field_0x554a08; // 0x00554A08 length: 4
        int mapSize; // 0x00554A0C length: 4
        int field_0x554a10; // 0x00554A10 length: 4
        undefined4 skipPlacementFailChecks; // 0x00554A14 length: 4
        undefined1 padding_0x554a18[4]; // 0x00554A18 length: 4
        undefined4 decorationVariantIndex; // 0x00554A1C length: 4
        undefined4 demolishBlocked; // 0x00554A20 length: 4
        undefined4 clearKeepFootprintOnPlace; // 0x00554A24 length: 4
        undefined1 padding_0x554a28[8]; // 0x00554A28 length: 8
        int field_0x554a30; // 0x00554A30 length: 4
        int DAT_SomeX; // 0x00554A34 length: 4
        int DAT_SomeY; // 0x00554A38 length: 4
        int DAT_SomeTile; // 0x00554A3C length: 4
        undefined1 bitFlag; // 0x00554A40 length: 1
        undefined1 padding_0x554a41[3]; // 0x00554A41 length: 3
        int DAT_CardinalTilesAroundTile; // 0x00554A44 length: 4
        undefined4 field_0x554a48; // 0x00554A48 length: 4
        undefined1 padding_0x554a4c[4]; // 0x00554A4C length: 4
        short gfxTileHeight; // 0x00554A50 length: 2
        undefined1 padding_0x554a52[6]; // 0x00554A52 length: 6
        pointer ptr_LogicLayer; // 0x00554A58 length: 4
        pointer ptr_TerrainTypeTileMap; // 0x00554A5C length: 4
        pointer ptr_TerrainHeightTileMap; // 0x00554A60 length: 4
        pointer ptr_ChangedLayer; // 0x00554A64 length: 4
        pointer ptr_MovementDirectionTranslationMatrix; // 0x00554A68 length: 4
        pointer ptr_OccupancyLayer; // 0x00554A6C length: 4
        pointer ptr_DamageLayer; // 0x00554A70 length: 4
        pointer ptr_PathConnectionLayer; // 0x00554A74 length: 4
        pointer ptr_AIZoneLayer; // 0x00554A78 length: 4
        pointer ptr_SpecialAreasArray; // 0x00554A7C length: 4
        pointer ptr_MiscDisplayLayer; // 0x00554A80 length: 4
        undefined1 padding_0x554a84[4]; // 0x00554A84 length: 4

    private:
        TileMapState(TileMapState const&);
        void operator=(TileMapState const&);

    public:
        TileMapState() {};
        ~TileMapState() {};

        // Constructor
        TileMapState* Constructor_TileMapState();

        void processEntityDamageToBuildingCollateralThunk(
            int tile, uint x_2, uint y_2, int damage, int playerID, undefined4 unused);

        BOOLEnum processDamageToBuildingThunk(int targetedTile, uint targetedTileX, uint targetedTileY, int damage,
            int param_5, int playerID, BOOLEnum aiBuildDelayRelated);

        void setChangedLayerToThreeAndMapping0x40x40();

        void setupMovementDirectionTranslationMatrix();

        void setupLogicalMapBorders();

        void resetHeightAndMapBorders(int mapSize);

        void setMapSize(int size);

        void triggerLoweredView(LoweredViewTransitionInt param_1);

        void toggleFlatView(BOOLEnum flatView);

        void noop1(undefined4 param_1);

        void setMapRotation(undefined4 newRotation);

        void updateLogicalTileMapRelatedSections();

        void rebuildShowHiLayerFromHeights();

        void computeTileLuminescence(int tile, int param_2);

        void increaseHeightForTunnelSingleTile(int tile, int x, int y, int increment);

        int getNonFarmFieldBuildingHealthAtTileOr1000(int tile);

        void resetTileToDefaultState(int param_1, uint param_2, uint param_3);

        HitSoundMaterialInt getBuildingHurtSFXID(int int_);

        void rotateFearFactorBuildingVariations();

        void countLogicPropertyInSurroundingTiles(int tile, int y, uint logic1);

        BOOLEnum isTileEnclosedByWallsOrGates(int param_1, int param_2);

        BOOLEnum isTileEnclosedByWalls(int param_1, int param_2);

        BOOLEnum isWallCornerForCardinalDirection(int param_1, int param_2, int param_3);

        BOOLEnum isWallCornerForDiagonalDirection(int param_1, int param_2, int param_3);

        BOOLEnum isWallConnectionHeightValid(int tile, int y, int param_3);

        BOOLEnum hasOnlyTowerNeighborsNoWalls(int tile, int y);

        BOOLEnum getWallFlagForOrientedDirection(int tile, int y, int screenDirection);

        BOOLEnum hasHigherNeighborWithStairs(int tile, int y, int direction);

        BOOLEnum hasHigherPlainNeighborWithWallOrGatehouse(int param_1, int param_2, int param_3);

        CardinalDirection getOrientationThatIsWallTowerOrGatehouse(uint x, uint y);

        void renderWallDragPreview(int playerID, uint x1, uint y1, uint x2, uint y2, short command);

        void reassignWallOwnershipForPlayer(int param_1, int param_2);

        void swapWallOwnership(int param_1, int param_2);

        void destroyWallsOfPlayer(int playerID);

        void validateWallPlacementAtTile(int playerID, uint x, uint y, short param_4);

        void setupBuildingSizeIndexMappingForBuildingWithSize(int buildingSize);

        void getBuildingSizeIndexMappingData(int buildingSizeTileIndex, int buildingWidthOrHeight);

        BOOLEnum isFootprintIndexOnEdge(int counter, int size);

        void storeMinAndMaxHeightOfArea(uint x, uint y, int buildingWidthAndHeight);

        BuildingTilePlacementResult isBuildingPlacementAllowedAtTile(
            int tile, int playerID, MappersEnum commandBuildingType, BOOLEnum ignoreFarmland);

        void validateBuildingPlacementAtTile(int param_1, int param_2, int param_3);

        void spawnEraserTileEffect(undefined4 param_1, int param_2);

        void determineBuildingPlacementRotation(int x, int y);

        void checkDrawbridgePlacement(int x, int y);

        int getRubbleGraphicStageForDamageLevel(int fencePiece);

        int getBuildingSizeForCommandBuildingType(MappersEnum commandBuildingType);

        void demolishBuildingsInKeepsConstructionFootprint(
            int playerID, int x, int y, BuildingTypeShort buildingType, int size, int orientation, int height);

        void markBuildingFootprintFlag(int param_1, int param_2, int param_3);

        void updateAreaBasedOnSurrounding(int x, int y, int buildingSize);

        void clearBuildingTilesAndTrees(int buildingID, int surfaceArea);

        void clearBuildingFootprintAndResetUnits(int x, int y, int size);

        void clearBuildingFootprintAndRemoveSiegeTower(int x, int y, int size);

        void unmarkBuildingFootprintFlag(int param_1, int param_2, int param_3);

        void clearBuildingFootprintWithEdgeRubble(int x, int y, int param_3);

        void clearFixedSizeTwoBuildingFootprint(int param_1, int param_2);

        BOOLEnum isUnitBlockingSizeFiveFootprint(int buildingID);

        void clearStockpileFootprintTiles(int x, int y);

        void setMiscDisplayLayer(int buildingID);

        void clearBuildingDisplayFlagsAndEntities(int buildingID, int param_2);

        void spawnFloatingNumberAroundTile(int x, int y, int type);

        void placeRock(uint x, uint y, int kind);

        void applyRockGraphicsToFootprint(int rockID);

        void clearTreeFootprintFlags(int treeID);

        void clearRockFootprintFlags(int rockID);

        void renderWallPlacementPreview(uint x, uint y, short rockKind);

        int getCastleBuildRangeForMapSize();

        void getTileForBrush(BOOLEnum square, int index, int* tilePointer, int* yPointer, int baseTile, int y);

        BOOLEnum isTileSuitableForBrushPlacement(int tile, uint x, uint y);

        void computeTileCliffEdgeFlags(int tile, int param_2, int param_3);

        void propagateCliffEdgeFlagFromNeighbor(int param_1, int param_2, int param_3);

        void collectCliffEdgeTilesForClimbData();

        void generateDustClouds();

        int computeWallCornerRenderRotation(uint param_1);

        BOOLEnum isCliffDropInDirection(int tile, undefined4 param_2, int y);

        int computeClimbRampRotation(int tile, uint x, uint y);

        void updateGFXLayers();

        void updateMacroLayerRelated(uint param_1, uint param_2, int param_3);

        void updateMacroLayerRelated2();

        uint setBitFlagBasedOnWallTowerGatehouseOrKeep(int x, int y);

        uint returnSomeHeight(int tile, int param_2);

        int getTotalHeightAtTile(int tile);

        int getTotalHeightAt(int tile, int playerID);

        uint getHeightAtTileIncludingOwnersBuildings(int tile, int playerID);

        void recountTotalOwnedMoats();

        void countMoatsOwnedByEachPlayer();

        int countUnfinishedMoatTilesForPlayer(int playerID);

        int getUnownedMoatCount();

        int returnOwnedMoatAtTile(int targetedTile);

        int returnMoatIDForPlayerIDs(int playerID, int playerID2);

        void clearMoatData(uint moatID);

        void clearMoatDataAtTile(int x, int y);

        BOOLEnum findTileInSameAreaAndNoTooHeightDifference(int area, int tile, int yUnk);

        int setXYBasedOnMoatID(int tile, int param_2, uint x, uint y);

        BOOLEnum advanceMoatDigProgress(int moatID);

        void clearMoat(int tile);

        void updateMoatCountdownTimers();

        void resetMoatArray();

        void clearInvalidMoatEntries();

        void setMoatVisualStateAtTile(int tile, undefined4 zeroOrTwo);

        void setMoatOwnerForAllMatching(int param_1, undefined4 param_2);

        void swapMoatOwnership(int param_1, int param_2);

        void resetPitchDitchArray();

        int countUnownedPitchDitches();

        int getPitchDitchIDForTile(int tile);

        void destroyPitchDitch(int pitchDitchID);

        void swapPitchOwnership(int param_1, int param_2);

        BOOLEnum findNearestValidDigTileNearTarget(int x1, int y1, int x2, int y2);

        int computeTileAlongAxisOffset(int param_1, int param_2, int param_3);

        void setSignpostDistanceForCampaignMission();

        int spreadFlagPlacementAlgorithm(int param_1, uint param_2, uint param_3);

        void spreadBrazierPlacementAlgorithm(int playerID, uint x, uint y);

        void forceFullTileMapRedraw();

        void useEraserBrush(int x, int y, int brush);

        void updateShowHiLayerOrResetChangedLayer();

        void changeMapOrientation(MapOrientation mapOrientation);

        void increaseHeightForTunnelWithBrush(int tile, int x, int y, int increment);

        void raiseLand(int tile, int y, uint brush, int change);

        void createPlateau(int tile, int y, int brush, Logic2 plateauType);

        void useLevelBrush(int tile, int y, uint brush, int unused);

        void setLand(int tile, int y, uint brushType);

        BOOLEnum isValidCastleSiteLocation(int x, int y, MappersEnum commandBuildingType);

        void useTerrainHeightBrush(int tile, int y, uint brush, TerrainHeightBrushModeShort mode);

        int getMaxWallHeightInBrushArea(int param_1, int param_2);

        void validateWallBuildPath(int playerID, int x1, int y1, int x2, int y2, MappersEnumShort command);

        void placeWalls(int playerID, int x1, int y1, int x2, int y2, MappersEnumShort wallType, int tileCountUnk);

        void placeDefensiveStructureTile(int playerID, int x, int y, MappersEnum mapper);

        void setupBuildingSizeIndexMapping();

        void checkBuildingCanBePlacedHere(
            int playerID, uint x, uint y, MappersEnumShort commandBuildingType, int buildingSize);

        void evaluateBuildingPlacementAtCursor(int playerID, uint x, uint y);

        void updateBuildingPlacementRotationPreview(int param_1, int param_2);

        void setConstructionGFXLayerBasedOnPlacementChecks(int x, int y, MappersEnumShort command, int size);

        void updateBuildingGraphicsLayer(int buildingID);

        void updatePathLinkagesForBuilding(int buildingID);

        void placeWorkshopOrHovel(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeSiegetowerPlaced(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeSiegeTent(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placePositiveFearfactor(int playerID, uint x, uint y, BuildingTypeShort buildingType, short variation,
            uint buildingSize, int orientation, int averageHeight);

        void stampBuildingOntoTileMap(int playerID, uint x, uint y, BuildingTypeShort buildingType, short variation,
            uint buildingSize, int orientation, int averageHeight);

        void placeTower(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize, int variation,
            int averageHeight);

        void upgradeTowerLogicLayer(int param_1);

        void resetTileAndClearMoat(int tile);

        void placeGatehouseSmall(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeGatehouseLarge(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeBarracks(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int orientation, int averageHeight);

        void placeEngineersguild(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int orientation, int averageHeight);

        void placeTunnelersguild(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int orientation, int averageHeight);

        void placeOilsmelter(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int orientation, int averageHeight);

        void placeQuarry(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize, int variation,
            int averageHeight);

        void placeStockpile(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void clearSizeFiveBuildingFootprintAndMoats(int param_1, int param_2);

        void clearDrawBridgeWater(int x, int y);

        void floodMoatUnderRemovedBuilding(int param_1);

        void renderPreviewMapperWithBrush(uint x, uint y, MappersEnum mapper);

        void applyTreeBrushToLogicalLayer(int treeID, BOOLEnum noVariation);

        void eraseAreaWithBrush(int x, int y, uint brush);

        void updateGfxLayer();

        void updateMacroLayer();

        int createMoatData(undefined4 playerID, uint x, uint y, BOOLEnum filled);

        int findNearestFriendlyMoatTileForDigging(int playerID, int unitID, MoatStageInt stage);

        BOOLEnum removeMoat(uint moatID, int param_2);

        void updatePitchDitches();

        int placePitchDitch(int playerID, int x, int y);

        void updateGameRelatedValue();

        void upgradeMapFormatLogicLayer(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

        void setupTileMapSections();

        void setupAllMapSections();

        void prepareMap();

        void resetAreaBasedOnLogicalLayer();

        void processMapOrientationChange();

        void setTerrain(int playerID, int tile, uint yParam, uint brushType, Logic1 flags1, Logic2 flags2);

        void planMoat(undefined4 playerID, int tile, uint tileY);

        void placeKillingPit(
            int playerID, uint x, uint y, BuildingTypeShort buildingType, uint width, int variation, int height);

        void placeKeep(int playerID, uint x, uint y, BuildingType buildingType, uint buildingSize, int orientation,
            int averageHeight);

        void placeDrawbridge(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int orientation, int averageHeight);

        void placeWheatfarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeHopfarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeDairyfarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void placeApplefarm(int playerID, uint x, uint y, BuildingTypeShort buildingType, uint buildingSize,
            int variation, int averageHeight);

        void clearBuildingFromTerrain(int buildingID);

        void createWaterForDrawBridge(int buildingID);

        void placeTree(uint x, uint y, MappersEnumShort treeType);

        BOOLEnum prepareAreaForBuildingPlacement(
            int playerID, uint x, uint y, MappersEnumShort commandBuildingType, int buildingWidthOrHeight);

        void placeBuilding(int playerID, int x, int y, MappersEnum cbt, int buildingSize, int buildingOrientation);

        BOOLEnum processDamageToBuilding(int tile, uint xPosition, uint yPosition, int damageUnk, int suppressDamage,
            int playerID, BOOLEnum aiBuildDelayRelated, int unitID);

        void processEntityDamageToBuildingCollateral(
            int tile, uint x, int y, int damage, int playerID, undefined4 unused, int unitID);
    };

    static_assert_cpp98_obj(sizeof(TileMapState) == 5589640, TileMapState);

#pragma pack(pop)

} // namespace Map
} // namespace OpenSHC
