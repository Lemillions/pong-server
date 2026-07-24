#ifndef BALL_H
#define BALL_H

#include "Position.h"
#include "Size.h"
#include "Force.h"
#include "config.h" 

class Ball
{
private:
    Size size{50, 50};
    const Position initialPosition{
        config::SCREEN_WIDTH / 2 - size.getWidth() / 2,
        config::SCREEN_HEIGHT / 2 - size.getHeight() / 2};
    Position position;
    Force force{0, 0};

public:
    Ball() : position(initialPosition) {}

    void setPosition(const Position &pos)
    {
        position = pos;
    }
    void setForce(const Force &f)
    {
        force = f;
    }

    void resetPosition()
    {
        position = initialPosition;
        force = Force(0, 0);
    }

    Position getPosition() const
    {
        return position;
    }
    Size getSize() const
    {
        return size;
    }
    Force getForce() const
    {
        return force;
    }
    Force &getForceRef()
    {
        return force;
    }

    void move()
    {
        position.setX(position.getX() + force.getX());
        position.setY(position.getY() + force.getY());
    }
};

#endif
