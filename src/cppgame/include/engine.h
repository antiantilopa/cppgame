#pragma once

#include "cppgame.h"

#include <string>
#include <vector>
#include <functional>

namespace CppGame {

class Engine {
public:
    explicit Engine(Renderer& renderer);
    void init(int width, int height, std::string title);
    void add_script(GenericScript& obj);
    void add_updater(std::function<void(float)>);
    void add_render(std::function<void()>);
    void remove_script(GenericScript& obj);
    void run();
private:
    Renderer& renderer;
    std::vector<GenericScript*> scripts;
    std::vector<std::function<void(float)>> updaters;
    std::vector<std::function<void()>> renders;
};

}
