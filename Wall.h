#ifndef WALL_H
#define WALL_H

#include "Position.h"
#include "Size.h"

class Wall {
    private:
        Position position;
        Size size{1920, 10};
        Wall(const Position& pos) : position(pos) {}
    public:
        static Wall createTopWall() {
            return Wall(Position(0, -10));
        }
        static Wall createBottomWall() {
            return Wall(Position(0, 1080));
        }

        Position getPosition() const {
            return position;
        }
        Size getSize() const {
            return size;
        }
};

#endif
