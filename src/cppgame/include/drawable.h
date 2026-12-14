#pragma once

namespace CppGame {

class Drawable {
public:

    virtual ~Drawable() = default;

    virtual void predraw() {};
    virtual void draw() {};
    virtual void postdraw() {};
};

}