#include "../DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_EAST;
        using OpenSHC::Map::Enums::CD_NORTH;
        using OpenSHC::Map::Enums::CD_NORTHEAST;
        using OpenSHC::Map::Enums::CD_NORTHWEST;
        using OpenSHC::Map::Enums::CD_SOUTH;
        using OpenSHC::Map::Enums::CD_SOUTHEAST;
        using OpenSHC::Map::Enums::CD_SOUTHWEST;
        using OpenSHC::Map::Enums::CD_UNSPECIFIED;
        using OpenSHC::Map::Enums::CD_WEST;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046CB40
        // FUNCTION: STRONGHOLDCRUSADER 0x0046C920
        void DirectionAlgorithmState::calculateOrientation(
            int currentXPosition, int currentYPosition, int destinationXPosition, int destinationYPosition)
        {
            if (currentYPosition > destinationYPosition) {
                if (currentXPosition > destinationXPosition) {
                    this->orientation = CD_NORTHWEST;
                } else if (currentXPosition < destinationXPosition) {
                    this->orientation = CD_NORTHEAST;
                } else {
                    this->orientation = CD_NORTH;
                }
            } else if (currentYPosition < destinationYPosition) {
                if (currentXPosition > destinationXPosition) {
                    this->orientation = CD_SOUTHWEST;
                } else if (currentXPosition < destinationXPosition) {
                    this->orientation = CD_SOUTHEAST;
                } else {
                    this->orientation = CD_SOUTH;
                }
            } else {
                if (currentXPosition > destinationXPosition) {
                    this->orientation = CD_WEST;
                } else if (currentXPosition < destinationXPosition) {
                    this->orientation = CD_EAST;
                } else {
                    this->orientation = CD_UNSPECIFIED;
                }
            }
        }

    }
}
}
