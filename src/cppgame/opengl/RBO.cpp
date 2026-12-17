#include <stdexcept>
#include "../include/opengl/RBO.h"


RBO::RBO(){
    glGenRenderbuffers(1, &ID);
    width = 0;
    height = 0;
    format = 0;
}

void RBO::bind(){
    glBindRenderbuffer(GL_RENDERBUFFER, ID);
}

void RBO::unbind(){
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
}

void RBO::setStorage(int width, int height, int format){
    if (width == 0 || height == 0){
        throw std::invalid_argument("width or heigth is 0");
    }
    bind();
    glRenderbufferStorage(GL_RENDERBUFFER, format, width, height);
    this->width = width;
    this->height = height;
    this->format = format;
}

void RBO::Delete(){
    glDeleteRenderbuffers(1, &ID);
    ID = 0;
}