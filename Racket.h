#ifndef RACKET_H
#define RACKET_H

#include "Position.h"
#include "Size.h"
#include "Force.h"
#include "config.h"

class Racket {
    private:
        Position position;
        Size size{20, 180};
        Force force{0, 0};
        int speed = 10;
        Racket(const Position& pos) : position(pos) {}
    public:
        static Racket createBlueRacket() {
            return Racket(Position(20, 450));
        }
        static Racket createRedRacket() {
            return Racket(Position(1880, 450));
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
        void move(int direction) {
            int newY = position.getY() + direction * speed;

            if (newY < 0) {
                newY = 0;
            } else if (newY > config::SCREEN_HEIGHT - size.getHeight()) {
                newY = 1080 - size.getHeight();
            }

            position.setY(newY);
        }
};

#endif
