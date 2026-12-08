#include "include/engine.h"
#include "GLFW/glfw3.h"
#include <iostream>
#include <chrono>

namespace CppGame {

Engine::Engine(Renderer& renderer) : renderer(renderer) {}

void Engine::init(int width, int height, std::string title) {
    renderer.init(width, height, title);
    
    Mode::setOrigin(Mode::ORIGIN_CENTER);
    Mode::setDirection(Mode::DIRECTION_DOWN_RIGHT);

    Mouse::init();
    Mouse::setMinimalHoldTicks(10);
    Mouse::setMaximalTicksBetweenDoubleClick(20);

    Key::init();

    TextInput::init();

    Font::init();

    CppGame::Draw3D::init();
    CppGame::Draw2D::init();
}

void Engine::run() {
    auto last_time = std::chrono::steady_clock::now();
    double fps;
    while (!renderer.is_exit_pressed()) {
        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<float> elapsed = current_time - last_time;
        last_time = current_time;

        Mouse::update();

        glfwPollEvents();
        
        for (GenericScript* script : scripts) {
            script->preupdate();
        }

        for (auto updater : updaters) {
            updater(elapsed.count());
        }

        for (GenericScript* script : scripts) {
            script->update(elapsed.count());
        }

        for (GenericScript* script : scripts) {
            script->postupdate();
        }

        renderer.predraw();
        for(GenericScript* script : scripts) {
            script->render();
        }

        for (auto render : renders) {
            render();
        }
        renderer.postdraw();

        if (glGetError() == GL_INVALID_OPERATION) {
            std::cout << "OpenGL Error: Invalid Operation" << "\n";
        }
        fps = (double) 1 / elapsed.count();
    }
    glfwTerminate();
}

void Engine::add_script(GenericScript& obj) {
    scripts.push_back(&obj);
}

void Engine::remove_script(GenericScript& obj) {
    scripts.erase(std::remove(scripts.begin(), scripts.end(), &obj), scripts.end());
}

void Engine::add_updater(std::function<void(float)> func) {
    updaters.push_back(func);
}

void Engine::add_render(std::function<void()> func) {
    renders.push_back(func);
}

}
