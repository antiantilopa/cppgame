#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <stb/stb_image.h>
#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <cmath>
#include <vector>
#include <chrono>
#include <stdexcept>

#include "cppgame/include/cppgame.h"
#include "cppgame/include/opengl/VAO.h"
#include "cppgame/include/opengl/VBO.h"
#include "cppgame/include/opengl/EBO.h"
#include "cppgame/include/opengl/window.h"
#include "cppgame/include/opengl/shader.h"
#include "cppgame/include/opengl/camera.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtx/string_cast.hpp"
#include "glm/gtx/rotate_vector.hpp"
#include "glm/gtx/vector_angle.hpp"

using namespace CppGame;

int WIDTH = 1000;
int HEIGHT = 800;
int x, y;
float rotx = 0, roty = 0, rotz = 0;
float sensitivity = 2.0f;
bool releasemouse = true;

glm::vec3 velocity{};

using namespace std;

void onrightclick() {
    std::cout << "iprem losum\n";
}

void onleftclick() {
    Mouse::hid();
    Mouse::setPosition(0, 0);
}


void onlefthold(unsigned long long t) {
    Mouse::getPosition(&x, &y);
    Mouse::setPosition(0, 0);
    rotx += -sensitivity * y / 144.0f;
    roty += -sensitivity * x / 144.0f;
}

void onleftrelease() {
    if (releasemouse){
        Mouse::enable();
    }
}

void onleftdouble(unsigned long long t) {
    if (releasemouse){
        Mouse::hid();
    }
    releasemouse = !releasemouse;
}

std::string written_text = std::string();

void ontextinput(unsigned int key) {
    if (key > 0xFF){
        return;
    }
    written_text.push_back(key);
}
void onenter() {
    written_text.push_back('\r');
    written_text.push_back('\n');
}
void onbackspace() {
    if (written_text.size() != 0)
        written_text.pop_back();
}
void onclick(int a) {
    if (a == GLFW_KEY_ENTER) onenter();
    else if (a == GLFW_KEY_BACKSPACE) onbackspace();
}

int main() {

    CppGame::OpenGLRenderer renderer = CppGame::OpenGLRenderer();

    Engine* engine = new Engine(renderer);
    engine->init(WIDTH, HEIGHT, "title");

    Camera camera = Camera();
    camera.const_up = false;
    camera.setPosition(glm::vec3(0.0f, -0.5f, -2.0f));

    Mode::setDirection(Mode::DIRECTION_DOWN_RIGHT);

    Texture image("deleteme/image.png");
    Texture texture("deleteme/texture.png");
    Texture background("deleteme/background.png");
    Texture text_input_texture = Texture(WIDTH, HEIGHT);
    Texture white_pixel = Texture(1, 1);
    Font font("deleteme/font.bin");

    Shader text_render_shader = Shader(
        CoreGeometry::PATH / "shaders/text_render2d.vert", 
        std::filesystem::path(),
        CoreGeometry::PATH / "shaders/text_render2d.frag"
    );
    text_render_shader.setUniform("window_width", (float) WIDTH);
    text_render_shader.setUniform("window_height", (float) HEIGHT);
    
    std::string text = "Test";
    Texture& text_tex = font.render(text, text_render_shader);

    float speed = 5.0f;
    float acceleration = 3.0f;
    float friction = 0.98f;

    Model scroll = Model("deleteme/scroll/scene.gltf");
    Model plane = Model("deleteme/plane/scene.gltf");
    Model checker_queen = Model("deleteme/checker_queen/scene.gltf");
    Model checker = Model("deleteme/checker/scene.gltf");
    
    Mouse::setOnRightClick(onrightclick);
    Mouse::setOnLeftClick(onleftclick);
    Mouse::setOnLeftRelease(onleftrelease);
    Mouse::setOnLeftDoubleClick(onleftdouble);
    Mouse::setOnLeftHold(onlefthold);

    TextInput::setOnCharCallback(ontextinput);
    Key::setOnClick(onclick);
    int tick = 0;
    Texture main3dsurftex = Texture(WIDTH, HEIGHT);
    RBO main3drbo = RBO();
    Surface main3dsurf = Surface(&main3dsurftex, nullptr, &main3drbo);
    main3dsurf.setShader(CoreGeometry::surface_blit_shader);
    auto update = [&camera, speed, friction, acceleration, &tick](float elapsed) {
        CoreGeometry::shader3d_ptr->activate();
        CoreGeometry::shader3d_ptr->setUniform("light_color", glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
        CoreGeometry::shader3d_ptr->setUniform("light_pos", camera.getPos());
        
        camera.updatePosition(velocity * speed * elapsed);
        
        if (Key::isPressed(GLFW_KEY_W)) {
            velocity += camera.getForward() * acceleration * elapsed;
        }
        if (Key::isPressed(GLFW_KEY_S)) {
            velocity -= camera.getForward() * acceleration * elapsed;
        }
        if (Key::isPressed(GLFW_KEY_D)) {
            velocity += camera.getRight() * acceleration * elapsed;
        }
        if (Key::isPressed(GLFW_KEY_A)) {
            velocity -= camera.getRight() * acceleration * elapsed;
        }
        if (Key::isPressed(GLFW_KEY_SPACE)) {
            velocity += camera.getUp() * acceleration * elapsed;
        }
        if (Key::isPressed(GLFW_KEY_LEFT_SHIFT)) {
            velocity -= camera.getUp() * acceleration * elapsed;
        }

        velocity *= friction;
        if (Key::isPressed(GLFW_KEY_Q)) {
            rotz = -sensitivity * elapsed * 21.5f;
        }
        if (Key::isPressed(GLFW_KEY_E)) {
            rotz = sensitivity * elapsed * 21.5f;
        }
        if (!releasemouse) {
            Mouse::getPosition(&x, &y);
            Mouse::setPosition(0, 0);
            rotx += -sensitivity * y * elapsed;
            roty += -sensitivity * x * elapsed;
        }

        camera.updateOrientation(rotx, roty, rotz);
        rotx *= friction;
        roty *= friction;
        rotz *= friction;
    };

    auto render_func = [&checker_queen, &checker, &main3dsurftex, &text_input_texture, &background, &text_render_shader, &font, &text_tex, &plane, &scroll, &image, &tick, &main3dsurf, &camera]() {
        
        font.render((tick % 200 < 100) ? written_text + '|' : written_text, text_input_texture, 0, 0, text_render_shader, 1);

        Window::window_ptr->fill(100, 0, 0, 100);
        
        CppGame::Draw2D::texture(0, 0, background, tick / 16, tick / 16, camera.getPos().x);
        CppGame::Draw2D::texture(0, 0, text_input_texture, 255, 255, camera.getPos().x);
        
        tick++;
        main3dsurf.setup();
        main3dsurf.clearRBO();
        main3dsurf.fill(0, 0, 0, 0);
        
        text_tex.unbind(); // VERY BAD THING!!! DO NOT BIND/UNBIND RANDOM TEXTURES IN RANDOM PLACES!!!
        CppGame::Draw3D::piramid(4, 4, 0, 1, 1, 1, 200, 10, 20);
        CppGame::Draw3D::cube(4, 2, 0, 1, 1, 1, 200, 10, 100);
        CppGame::Draw3D::cube(4, 0, 0, 1, 1, 1, 10, 10, 200);
        CppGame::Draw3D::cube(4, -2, 0, 100, 1, 100, 200, 200, 200);
        background.bind();
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                CppGame::Draw3D::cube(i * 2 + 5, 0, j * 2, 1, 1, 1, 200 * ((i + j) % 2), 200 * ((i + j) % 2), 200 * ((i + j) % 2));
            }
        }
        CppGame::Draw3D::billboard(glm::vec3(0.0f, 5.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec2(1.0f, 2.0f), image);
        plane.draw(*CoreGeometry::shader3d_ptr, camera, glm::vec3(0.0f, 2.0f, 0.0f), glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.2f, 0.2f, 0.2f));
        scroll.draw(*CoreGeometry::shader3d_ptr, camera, glm::vec3(0.0f, 2.0f, 4.0f), glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(-0.01f, -0.01f, -0.01f));
        checker.draw(*CoreGeometry::shader3d_ptr, camera, glm::vec3(5.5f, 0.5f, 5.0f), glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.1f, 0.1f, 0.1f));
        checker.draw(*CoreGeometry::shader3d_ptr, camera, glm::vec3(6.5f, 0.5f, 6.0f), glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.1f, 0.1f, 0.1f));
        checker_queen.draw(*CoreGeometry::shader3d_ptr, camera, glm::vec3(7.5f, 0.5f, 5.0f), glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(0.1f, 0.1f, 0.1f));
        main3dsurf.enableBlend();
        main3dsurf.disableDepth();
        main3dsurf.blit(*CoreGeometry::screen);
        // CppGame::Draw2D::texture(0, 0, main3dsurftex, 255, 255, 255);
    };

    engine->add_updater(update);
    engine->add_render(render_func);

    for (char i = 32; i > 0; i++)
        written_text.push_back(i);
    engine->run();
    return 0;
}