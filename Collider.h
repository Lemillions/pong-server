#ifndef COLLIDER_H
#define COLLIDER_H

#include "Position.h"
#include "Size.h"

class Collider {
    public:
        static bool hasCollision(
            const Position& posA,
            const Size& sizeA,
            const Position& posB,
            const Size& sizeB
        ) {
            return posA.getX() < posB.getX() + sizeB.getWidth() &&
                posA.getX() + sizeA.getWidth() > posB.getX() &&
                posA.getY() < posB.getY() + sizeB.getHeight() &&
                posA.getY() + sizeA.getHeight() > posB.getY();
        }
};

#endif
