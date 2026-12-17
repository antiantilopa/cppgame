#include "../include/opengl/FBO.h"

FBO::FBO(){
    glGenFramebuffers(1, &ID);
    binded_textures = std::vector<Texture*>();
}

void FBO::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, ID);
}
void FBO::unbind() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FBO::bindTexture(Texture& output, int attachment) {
    if (attachment > binded_textures.size()) {
        throw std::invalid_argument("given attachment skipped some before");
    }
    if (binded_textures.size() != 0 &&
      !(binded_textures.size() == 1 && attachment == 0) && 
       (binded_textures[0]->width != output.width || binded_textures[0]->height != output.height)) {
        
        std::cout << "Got:" << output.width << " x " << output.height << "\n";
        std::cout << "Expected:" << binded_textures[0]->width << " x " << binded_textures[0]->height << "\n";
        throw std::invalid_argument("given texture has different dimantions");
    }
    glBindFramebuffer(GL_FRAMEBUFFER, ID);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + attachment, GL_TEXTURE_2D, output.ID, 0);
    if (attachment == binded_textures.size() || attachment < 0) {
        binded_textures.push_back(&output);
    }
    else {
        binded_textures[attachment] = &output;
    }
}

void FBO::bindRBO(RBO& RBO) {
    bind();
    RBO.bind();
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO.ID);
}

void FBO::setup() const {
    bind();
    glViewport(0, 0, binded_textures[0]->width, binded_textures[0]->height);
    glDrawBuffers(binded_textures.size(), FBO::attachments);
}

void FBO::clear() const {
    bind();
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void FBO::setup(Texture& output) {
    bindTexture(output, 0);
    setup();
}
