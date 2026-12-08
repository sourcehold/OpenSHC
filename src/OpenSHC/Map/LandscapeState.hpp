/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/LandscapeState.hpp'
*/

#pragma once

#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"
#include "OpenSHC/Map/Rocks/Enums/RockType.hpp"
#include "OpenSHC/Map/Rocks/Rock.hpp"
#include "OpenSHC/Map/Trees/Tree.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"
#include "OpenSHC/Map/WindState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Commands::MappersEnum;
    using OpenSHC::IO::PackagedFileMagicNum;
    using OpenSHC::Map::WindState;
    using OpenSHC::Map::Rocks::Rock;
    using OpenSHC::Map::Rocks::Enums::RockType;
    using OpenSHC::Map::Trees::Tree;
    using OpenSHC::Map::Trees::TreeType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x0006B700
    class LandscapeState {
    public:
        undefined4 field_0x0; // 0x00000000 length: 4
        undefined4 field_0x4; // 0x00000004 length: 4
        undefined4 DAT_TotalOrganisms; // 0x00000008 length: 4
        int field_0xc; // 0x0000000C length: 4
        int maxTreeCount; // 0x00000010 length: 4
        undefined4 x; // 0x00000014 length: 4
        undefined4 y; // 0x00000018 length: 4
        Tree trees[2000]; // 0x0000001C length: 312000
        WindState wind; // 0x0004C2DC length: 28
        Rock rocks[4000]; // 0x0004C2F8 length: 128000
        DWORD creationTime; // 0x0006B6F8 length: 4
        undefined1 padding_0x6b6fc[4]; // 0x0006B6FC length: 4

    private:
        LandscapeState(LandscapeState const&);
        void operator=(LandscapeState const&);

    public:
        LandscapeState() {};
        ~LandscapeState() {};

        // Constructor
        LandscapeState* Construct_LandscapeState();

        TreeType mapUITreeTypeToLogicalTreeType(MappersEnum mapperType);

        undefined4 getValueFrom0UpTo3ForTreeTypeAndTreeStage(undefined4 treeType, int treeStage);

        void clearRocksAndTrees();

        int createTree(undefined4 x, undefined4 y, TreeType treeType, undefined4 size, int stageRelatedValue,
            undefined4 param_6, int stage);

        void setTreeStageRelatedValues(int treeID, int stage);

        void removeTree(int treeID);

        void setCurrentTimeOnSomeTrees();

        int createRock(int x, int y, RockType rockType, int size, int orientation);

        void removeRock(int rockID);

        BOOLEnum lightUpTree(int tile, int playerID);

        int getRandomRockImageOffset(int param_1);

        int getTreeGrowthTargetStage(int treeID);

        void setTreeSpreadInterval();

        void ageFourFifthsOfGrowingTrees();

        BOOLEnum setupBabyTreeLocation(uint treeID, int treeType, uint x, uint y);

        BOOLEnum isTreeAliveAndMatchingUID(int treeID, int param_2);

        BOOLEnum isTreeAdult(int treeID, int treeUID);

        BOOLEnum damageTreeAndTriggerDeathIfDepleted(int treeID, undefined4 param_2, int param_3);

        void advanceTreeDecayState(int treeID, int param_2);

        void markNearbyTreesAsCrowTargets(int x, int y);

        void spawnCrowFromNearbyTree(int unitID);

        void placeAppleTree(int buildingID, undefined4 treeX, undefined4 treeY);

        int selectClosestAppleTree(int xPosition, int yPosition, int param_3);

        void resetWind();

        void updateWind();

        void updateTreeStage(uint treeID, uint stageSlot);

        int findTree(int playerID, uint unitXPosition, uint unitYPosition);

        void upgradeTreesAndRocksForMapVersion(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

        void updateTrees();
    };

    static_assert_cpp98_obj(sizeof(LandscapeState) == 440064, LandscapeState);

#pragma pack(pop)

} // namespace Map
} // namespace OpenSHC
