#pragma once

namespace CppGame {
    
class GenericScript {
public:

    virtual ~GenericScript() = default;

    virtual void preupdate() {};
    virtual void update(float delta) {};
    virtual void postupdate() {};
    virtual void render() {};
};

}
