#include "../include/opengl/draw2d.h"
#include "GLFW/glfw3.h"
#include <iostream>
#include <vector>

std::vector<Vertex2d> vertices_square =
{
    Vertex2d{glm::vec2(-1.0f, -1.0f), glm::vec4(1.0f, 0.0f, 0.0f, 0.0f), glm::vec2(0.0f, 0.0f)},
    Vertex2d{glm::vec2(1.0f, -1.0f), glm::vec4(0.0f, 1.0f, 0.0f, 0.0f), glm::vec2(1.0f, 0.0f)},
    Vertex2d{glm::vec2(1.0f, 1.0f), glm::vec4(0.0f, 0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 1.0f)},
    Vertex2d{glm::vec2(-1.0f, 1.0f), glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 1.0f)},
};
std::vector<unsigned int> indices_square =
{
    0, 1, 2,
    0, 3, 2,
};
std::vector<unsigned int> indices_line2d =
{
    0, 2,
};

int const SQUARE_TYPE = 0;
int const LINE_TYPE = 1; 
int const TEXTURE_TYPE = 2; 

void CppGame::Draw2D::init(){
    Window::checkWindow();
    // (!) Here ordering is VERY important, first we make VAO, then VBO (!)

    VAO& vao = *new VAO();
    vao.bind();
    VBO& vbo = *new VBO(vertices_square, Vertex2d::POS_COLOR_TEXTURE);

    EBO& ebo_square = *new EBO(indices_square);
    EBO& ebo_line = *new EBO(indices_line2d);

    // Here GL_STATIC_DRAW says that we want them to be drawn, and we will not change verticies.
    vao.LinkVBO(vbo, Vertex2d::POS_COLOR_TEXTURE, (char)2);

    // clear up, so VBO and VAO are not used again
    // (!) The order is  important (!)
    vao.unbind();
    vbo.unbind();
    ebo_square.unbind();
    ebo_line.unbind();

    Shader& shader_program = *new Shader(
        CoreGeometry::PATH / "shaders/default2d.vert", 
        std::filesystem::path(),
        CoreGeometry::PATH / "shaders/default2d.frag"
    );
    if (!shader_program.compiled_correctly){
        std::cout << "(!!!) ERROR: shader compilation failed!\n";
        throw std::runtime_error("something gone wrong ahh error");
    }
    shader_program.activate();
    shader_program.setUniform("window_width", (float)Window::window_ptr->width);
    shader_program.setUniform("window_height", (float)Window::window_ptr->height);

    
    CoreGeometry::shader2d_ptr = &shader_program;
    CoreGeometry::vao2d_ptr = &vao;
    CoreGeometry::vbo2d_ptr = &vbo;
    CoreGeometry::ebo_square_ptr = &ebo_square;
    CoreGeometry::ebo_line2d_ptr = &ebo_line;
}

void CppGame::Draw2D::rect(int x, int y, int width, int height, char red, char green, char blue, int border_width, Shader* shader){
    glDisable(GL_DEPTH_TEST);
    if (border_width * 2 >= width || border_width * 2 >= height){
        border_width = -1;
    }
    if (border_width >= 0){
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    if (shader == nullptr) shader = CoreGeometry::shader2d_ptr;
    float color[3] = {(float)(unsigned char)red / 255.0f, (float)(unsigned char)green / 255.0f, (float)(unsigned char)blue / 255.0f};
    shader->activate();
    shader->setUniform("width", (float)width);
    shader->setUniform("height", (float)height);
    shader->setUniform("x", (float)(x + (Mode::ox - 1) * (Window::window_ptr->width) / 2) * Mode::x_sign - (Mode::ox - 1) * (width / 2));
    shader->setUniform("y", (float)(y - (Mode::oy - 1) * (Window::window_ptr->height) / 2) * Mode::y_sign + (Mode::oy - 1) * (height / 2));
    shader->setUniform("color", color, 3);
    // shader->setUniform("border_width", (float)border_width);
    shader->setUniform("shape_type", SQUARE_TYPE);

    CoreGeometry::vao2d_ptr->bind();
    CoreGeometry::vbo2d_ptr->bind();
    CoreGeometry::ebo_square_ptr->bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
    CoreGeometry::vao2d_ptr->unbind();
    CoreGeometry::vbo2d_ptr->unbind();
    CoreGeometry::ebo_square_ptr->unbind();
    if (border_width >= 0){
        glDisable(GL_BLEND);
    }
}

void CppGame::Draw2D::rect(int x, int y, int width, int height, char color[3], int border_width, Shader* shader){
    rect(x, y, width, height, color[0], color[1], color[2], border_width, shader);
}

void CppGame::Draw2D::rect(int rect_value[4], char red, char green, char blue, int border_width, Shader* shader){
    rect(rect_value[0], rect_value[1], rect_value[2], rect_value[3], red, green, blue, border_width, shader);
}

void CppGame::Draw2D::rect(int rect_value[4], char color[3], int border_width, Shader* shader){
    rect(rect_value[0], rect_value[1], rect_value[2], rect_value[3], color[0], color[1], color[2], border_width, shader);
}

void CppGame::Draw2D::line(int x1, int y1, int x2, int y2, char red, char green, char blue, int width, Shader* shader){
    glDisable(GL_DEPTH_TEST);
    float color[3] = {(float)(unsigned char)red / 255.0f, (float)(unsigned char)green / 255.0f, (float)(unsigned char)blue / 255.0f};
    if (shader == nullptr) shader = CoreGeometry::shader2d_ptr;
    shader->activate();
    shader->setUniform("x", (float)(x1 + (Mode::ox - 1) * (Window::window_ptr->width) / 2) * Mode::x_sign);
    shader->setUniform("y", (float)(y1 - (Mode::oy - 1) * (Window::window_ptr->height) / 2) * Mode::y_sign);
    shader->setUniform("x2", (float)(x2 + (Mode::ox - 1) * (Window::window_ptr->width) / 2) * Mode::x_sign);
    shader->setUniform("y2", (float)(y2 - (Mode::oy - 1) * (Window::window_ptr->height) / 2) * Mode::y_sign);
    shader->setUniform("color", color, 3);
    shader->setUniform("shape_type", LINE_TYPE);

    glLineWidth((float)width);

    CoreGeometry::vao2d_ptr->bind();
    CoreGeometry::vbo2d_ptr->bind();
    CoreGeometry::ebo_line2d_ptr->bind();
    glDrawElements(GL_LINES, 2, GL_UNSIGNED_INT, (void*)0);
    CoreGeometry::vao2d_ptr->unbind();
    CoreGeometry::vbo2d_ptr->unbind();
    CoreGeometry::ebo_line2d_ptr->unbind();
}

void CppGame::Draw2D::line(int x1, int y1, int x2, int y2, char color[3], int width, Shader* shader){
    line(x1, y1, x2, y2, color[0], color[1], color[2], width, shader);
}

void CppGame::Draw2D::line(int line_value[4], char red, char green, char blue, int width, Shader* shader){
    line(line_value[0], line_value[1], line_value[2], line_value[3], red, green, blue, width, shader);
}

void CppGame::Draw2D::line(int line_value[4], char color[3], int width, Shader* shader){
    line(line_value[0], line_value[1], line_value[2], line_value[3], color[0], color[1], color[2], width, shader);
}

void CppGame::Draw2D::texture(int x, int y, Texture& texture, char red, char green, char blue, int size, Shader* shader){
    glDisable(GL_DEPTH_TEST);
    float color[3] = {(float)(unsigned char)red / 255.0f, (float)(unsigned char)green / 255.0f, (float)(unsigned char)blue / 255.0f};
    if (texture.channel_num == 4){
        // glEnable(GL_BLEND);
        // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }    
    if (shader == nullptr) shader = CoreGeometry::shader2d_ptr;

    shader->activate();
    shader->setUniform("x", (float)(x + (Mode::ox - 1) * (Window::window_ptr->width) / 2) * Mode::x_sign - (Mode::ox - 1) * (texture.width * size / 2));
    shader->setUniform("y", (float)(y - (Mode::oy - 1) * (Window::window_ptr->height) / 2) * Mode::y_sign + (Mode::oy - 1) * (texture.height * size / 2));
    shader->setUniform("color", color, 3);
    shader->setUniform("width", (float)texture.width * size);
    shader->setUniform("height", (float)texture.height * size);
    shader->setUniform("texture1", 0);
    shader->setUniform("shape_type", TEXTURE_TYPE);

    
    texture.bind();

    CoreGeometry::vao2d_ptr->bind();
    CoreGeometry::vbo2d_ptr->bind();
    CoreGeometry::ebo_square_ptr->bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
    CoreGeometry::vao2d_ptr->unbind();
    CoreGeometry::vbo2d_ptr->unbind();
    CoreGeometry::ebo_square_ptr->unbind();
}

void CppGame::Draw2D::texture(int x, int y, Texture& texture, char color[3], int size, Shader* shader){
    if (color == nullptr){
        Draw2D::texture(x, y, texture, 255, 255, 255, size, shader);
        return;
    }
    Draw2D::texture(x, y, texture, color[0], color[1], color[2], size, shader);
}