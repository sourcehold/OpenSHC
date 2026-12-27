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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046CC00
        // FUNCTION: STRONGHOLDCRUSADER 0x0046C9E0
        void DirectionAlgorithmState::calculatePreferredRelativeOrientation(int fromX, int fromY, int toX, int toY)
        {
            if (fromX > toX) {
                this->distanceX = fromX - toX;
            } else {
                this->distanceX = toX - fromX;
            }
            if (fromY > toY) {
                this->distanceY = fromY - toY;
            } else {
                this->distanceY = toY - fromY;
            }

            if (this->distanceX > this->distanceY * 2) {
                if (fromX > toX) {
                    this->orientation = CD_WEST;
                } else {
                    this->orientation = CD_EAST;
                }
            } else if (this->distanceY > this->distanceX * 2) {
                if (fromY > toY) {
                    this->orientation = CD_NORTH;
                } else {
                    this->orientation = CD_SOUTH;
                }
            } else if (fromY > toY) {
                if (fromX > toX) {
                    this->orientation = CD_NORTHWEST;
                } else {
                    this->orientation = CD_NORTHEAST;
                }
            } else if (fromY < toY) {
                if (fromX > toX) {
                    this->orientation = CD_SOUTHWEST;
                } else {
                    this->orientation = CD_SOUTHEAST;
                }
            } else {
                this->orientation = CD_UNSPECIFIED;
            }
        }

    }
}
}
