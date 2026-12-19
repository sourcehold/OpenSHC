/**
  Game balance constants used by EntityState (Map/Entities/EntityState/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // refreshPoisonCloudNearUnit, assignPoisonCloudTargetEntity, UpdateEntity_PoisonCloud,
        // findNearestDiseaseCloudForHealer: a healer clears the poison clouds within PCCU_RADIUS tiles of the cloud he
        // cures. Outside a solitary game a healer only goes to clouds within PCCU_HEALER_RANGE_FROM_WORKPLACE tiles of
        // his apothecary.
        typedef enum PoisonCloudCure { PCCU_RADIUS = 7, PCCU_HEALER_RANGE_FROM_WORKPLACE = 30 } PoisonCloudCure;

        // processEntityHitBuildingOrUnit: a landing poison cloud harms units on the surrounding tiles whose height
        // differs from the cloud's by less than this
        typedef enum PoisonCloudReach { PCR_MAX_HEIGHT_DIFFERENCE = 120 } PoisonCloudReach;

        // processEntityHitBuildingOrUnit: siege stones and missiles faster than this hit every unit on the tile they
        // pass, and large units on the diagonal neighbours
        typedef enum ProjectileUnitHit { PUH_FAST_VELOCITY_ABOVE = 80 } ProjectileUnitHit;

        // processEntityHitBuildingOrUnit: damage a missile deals to the building it hits; a building hit by a fire
        // ballista bolt is set on fire when its health drops below PBD_FIRE_BALLISTA_IGNITES_BELOW_HEALTH
        typedef enum ProjectileBuildingDamage {
            PBD_FIRE_BALLISTA_BOLT = 10,
            PBD_BALLISTA_BOLT = 2,
            PBD_OTHER_MISSILE = 1,
            PBD_FIRE_BALLISTA_IGNITES_BELOW_HEALTH = 50
        } ProjectileBuildingDamage;

        // processEntityHitBuildingOrUnit: damage a siege stone deals to the building or wall it hits, and the
        // collateral damage to the buildings around it (none to the owner's team)
        typedef enum SiegeStoneBuildingDamage {
            SSBD_DEFAULT = 10,
            SSBD_DEFAULT_COLLATERAL = 10,
            SSBD_TREBUCHET = 60,
            SSBD_TREBUCHET_COLLATERAL = 30,
            SSBD_CATAPULT = 20,
            SSBD_MANGONEL = 5,
            SSBD_MANGONEL_COLLATERAL = 0
        } SiegeStoneBuildingDamage;

        // processEntityHitBuildingOrUnit: added to DAT_GameCore.battleIntensityAccumulator when a flying cow lands
        typedef enum FlyingCowImpact { FCI_BATTLE_INTENSITY = 500 } FlyingCowImpact;

        // isBrazierNearby: a unit is near a brazier within BRR_TILES tiles and a height difference below
        // BRR_MAX_HEIGHT_DIFFERENCE
        typedef enum BrazierRange { BRR_TILES = 3, BRR_MAX_HEIGHT_DIFFERENCE = 45 } BrazierRange;

        // initializeProjectileVelocities: a projectile whose launch angle is solved for its speed is launched at
        // CLV_VELOCITY when its target is further than CLV_DISTANCE_ABOVE
        typedef enum CappedLaunchVelocity { CLV_DISTANCE_ABOVE = 150, CLV_VELOCITY = 125 } CappedLaunchVelocity;

    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
