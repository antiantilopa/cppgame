#pragma once

#include <glad/glad.h>
#include <iostream>
#include <vector>
#include "texture.h"
#include "RBO.h"

class FBO{
public:
    unsigned int ID;
    std::vector<Texture*> binded_textures;

    FBO();
    void bind() const; // do not use unknowingly !
    static void unbind(); // do not use unknowingly !
    void bindTexture(Texture& output, int attachment = 0);
    void bindRBO(RBO& RBO); // binds RBO to the FBO
    void setup() const; // setup FBO before drawing on it
    void clear() const; // clears fbo
    void setup(Texture& output); //setup FBO before drawing on it

    static inline const unsigned int attachments[] = {
        GL_COLOR_ATTACHMENT0,
        GL_COLOR_ATTACHMENT1,
        GL_COLOR_ATTACHMENT2,
        GL_COLOR_ATTACHMENT3,
        GL_COLOR_ATTACHMENT4,
        GL_COLOR_ATTACHMENT5,
        GL_COLOR_ATTACHMENT6,
        GL_COLOR_ATTACHMENT7,
        GL_COLOR_ATTACHMENT8,
        GL_COLOR_ATTACHMENT9,
        GL_COLOR_ATTACHMENT10,
        GL_COLOR_ATTACHMENT11,
        GL_COLOR_ATTACHMENT12,
        GL_COLOR_ATTACHMENT13,
        GL_COLOR_ATTACHMENT14,
        GL_COLOR_ATTACHMENT15,
        GL_COLOR_ATTACHMENT16,
        GL_COLOR_ATTACHMENT17,
        GL_COLOR_ATTACHMENT18,
        GL_COLOR_ATTACHMENT19,
        GL_COLOR_ATTACHMENT20,
        GL_COLOR_ATTACHMENT21,
        GL_COLOR_ATTACHMENT22,
        GL_COLOR_ATTACHMENT23,
        GL_COLOR_ATTACHMENT24,
        GL_COLOR_ATTACHMENT25,
        GL_COLOR_ATTACHMENT26,
        GL_COLOR_ATTACHMENT27,
        GL_COLOR_ATTACHMENT28,
        GL_COLOR_ATTACHMENT29,
        GL_COLOR_ATTACHMENT30,
        GL_COLOR_ATTACHMENT31
    };
};

