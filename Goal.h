#ifndef GOAL_H
#define GOAL_H

#include "Position.h"
#include "Size.h"

class Goal {
    private:
        Position position;
        Size size{10, 1080};
        Goal(const Position& pos) : position(pos) {}
    public:
        static Goal createBlueGoal() {
            return Goal(Position(-9, 0));
        }
        static Goal createRedGoal() {
            return Goal(Position(1910, 0));
        }
        Position getPosition() const {
            return position;
        }
        Size getSize() const {
            return size;
        }
};

#endif
