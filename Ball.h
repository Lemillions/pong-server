#ifndef BALL_H
#define BALL_H

#include "Position.h"
#include "Size.h"
#include "Force.h"

class Ball {
    private:
        Position position;
        Size size{50, 50};
        Force force{0, 0};
    public:
        Ball() : position(Position(935, 515)) {}

        void setPosition(const Position& pos) {
            position = pos;
        }
        void setForce(const Force& f) {
            force = f;
        }
        
        void resetPosition() {
            position = Position(935, 515);
        }

        Position getPosition() const {
            return position;
        }
        Size getSize() const {
            return size;
        }
        Force getForce() const {
            return force;
        }
        Force& getForceRef() {
            return force;
        }

        void move() {
            position = Position(position.getX() + force.getX(), position.getY() + force.getY());
        }
};

#endif
