#pragma once

#include "../cppgame.h"

#include <string>

namespace CppGame {

class OpenGLRenderer : public Renderer {
public:
    ~OpenGLRenderer() override = default;
    OpenGLRenderer();

    Window* window;
    Texture* screen;
    Shader* post_process;
    
    void init(int width, int height, std::string title) override;
    void init_screen() override;
    void setPostProcessingShader(Shader* post_process);
    void preupdate() override;
    void postupdate() override;
    void predraw() override;
    void postdraw() override;
    bool is_exit_pressed() override;
};

}
