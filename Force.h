#ifndef FORCE_H
#define FORCE_H

class Force {
    private:
        int x;
        int y;
    public:
        Force(int x, int y) : x(x), y(y) {}
        int getX() const { return x; }
        int getY() const { return y; }
        void invertX() { x = -x; }
        void invertY() { y = -y; }
};

#endif
