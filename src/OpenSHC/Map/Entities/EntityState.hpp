/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/EntityState.hpp'
*/

#pragma once

#include "OpenSHC/IO/PackagedFileMagicNum.hpp"
#include "OpenSHC/Map/Entities/Entity.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/ExtraEntityInfo.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using OpenSHC::IO::PackagedFileMagicNum;
        using OpenSHC::Map::Entities::Entity;
        using OpenSHC::Map::Entities::EntityType;
        using OpenSHC::Map::Entities::ExtraEntityInfo;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

        // SIZE: 0x000AC5E8 with the original's limits (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are theirs
        class EntityState {
        public:
            int totalEntityCount; // 0x00000000 length: 4
            int maxEntityCount; // 0x00000004 length: 4
            int everyTenTicks; // 0x00000008 length: 4
            int lineOfSightClearanceSteps; // 0x0000000C length: 4
            int fireCount; // 0x00000010 length: 4
            Entity entityArray[OPENSHC_MAX_ENTITIES]; // 0x00000014 length: 696000
            ExtraEntityInfo seagullArray[100]; // 0x000A9ED4 length: 10000
            DWORD classConstructionTime; // 0x000AC5E4 length: 4

        private:
            EntityState(EntityState const&);
            void operator=(EntityState const&);

        public:
            ~EntityState();

            EntityState();

            void clearEntityArrayAndSeagullArray();

            BOOLEnum playerHasEntityOfType(int playerID, EntityType entityType);

            void setProjectileTypeParameters(int entityID, EntityType entityType);

            void setEntityParameters(int entityID, undefined4 entityType, int gmLookupValue);

            void setArrowTrailEntityParameters(int entityID, undefined4 entityType, int graphicType1, int graphicType2);

            void markEntityDestroyed(int param_1);

            void tickEntityDecayCounter(int param_1);

            void unlinkEntityFromTile(uint entityID);

            int getFireEntityIDAtTile(int tile);

            BOOLEnum updateAllFireEntitiesAtTile(int tile);

            void processFireDamageToUnitsAtTile(int tile, int playerID, int fireLowIntensity);

            void recountActiveFires();

            void flagUnitsWithActiveEntity();

            int findNearestDiseaseCloudForHealer(int unitID);

            void refreshPoisonCloudNearUnit(int param_1);

            void assignPoisonCloudTargetEntity(int param_1);

            void destroyEntitiesOnTile(int tile);

            BOOLEnum isBrazierNearby(int unitX, int unitY, int unitZ);

            void reassignEntitiesOwner(int param_1, undefined4 param_2);

            void swapEntityOwnership(int param_1, int param_2);

            void destroyEntitiesOfPlayer(int param_1);

            void updateEntityMicroMovement(int param_1);

            int angleToRotationFrameIndex(int param_1);

            int computeLaunchAngle(int entityType, double speed, int distance, int heightDifference);

            int computeVelocity(int param_2, double param_3, int param_4, int param_5);

            uint computeLineOfSightDistance(
                int x, int y, int height, int targetX, int targetY, int targetHeight, int param_7);

            void calculateEntityDrawOffset(int entityID);

            void initializeSeagullMovementVector(int seagullID, int param_2, int param_3, int param_4, int param_5);

            void removeEntityFromTileLinkedList(int param_1);

            int activateProjectileEntity(int entityID);

            void deleteEntity(uint entityID);

            void initializeProjectileVelocities(
                int entityID, int x, int y, int height, int targetX, int targetY, int targetZ);

            void handleProjectileWallBounce(int param_1);

            int computeLineOfSightDistanceEitherDirection(
                int microX, int microY, int height, int destMicroX, int destMicroY, int destHeight);

            uint spawnProjectileEntity(int unitID, undefined4 ownerPlayerID, uint ownerColorUnk, int microX, int microY,
                int totalHeight, int targetX, int targetY, int targetZUnk, EntityType entityType, int variant);

            void setProjectileTargetPosition(
                int entityID, int x, int y, int height, int targetX, int targetY, int targetZ);

            void spawnProjectileImpactDebris(int param_1);

            int createSeagull(int x, int y);

            void processSeaGulls(int seagullID);

            undefined4 processEntityHitBuildingOrUnit(int entityID);

            void updateProjectileHeightAndCollision(int entityID, int heightOffset, int angle, BOOLEnum skipCollision);

            int spawnProjectileTrailEntity(
                int microX, int microY, int height, EntityType entityType, int gmLookupValue);

            int spawnArrowTrailEntity(
                int microX, int microY, int height, EntityType entityType, int graphicType1, int graphicType2);

            BOOLEnum moveProjectileEntity(int entityID);

            void handleMapVersionUpgrade(
                PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion);

            void updateEntities();
        };

        static_assert_cpp98_obj(!OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(EntityState) == 706024, EntityState);

#pragma pack(pop)

    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
