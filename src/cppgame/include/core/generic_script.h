#pragma once

namespace CppGame {
    
class Behaviour {
public:

    virtual ~Behaviour() = default;

    virtual void preupdate() {};
    virtual void update(float delta) {};
    virtual void postupdate() {};
    virtual void render() {};
};

}
