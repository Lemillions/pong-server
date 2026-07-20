#ifndef SIZE_H
#define SIZE_H

class Size {
    private:
        int width;
        int height;
    public:
        Size(int w, int h) : width(w), height(h) {}
        int getWidth() const { return width; }
        int getHeight() const { return height; }
};

#endif
