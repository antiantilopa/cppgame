#include "../include/opengl/surface.h"
#include "../include/opengl/draw2d.h"

// creates new texture.
// creates new fbo. do not use this constructor for 3D.
Surface::Surface(unsigned int width, unsigned int height){
    this->texture = new Texture(width, height);
    this->fbo = new FBO();
    this->rbo = nullptr;
    this->shader = nullptr;
    this->created_fbo = true;
    this->created_texture = true;
}

// fbo and rbo must be provided if using this for 3D.
// do not provide rbo if using for 2D.
Surface::Surface(Texture* texture, FBO* custom_fbo, RBO* custom_rbo){
    if (custom_fbo == nullptr){
        created_fbo = true;
        custom_fbo = new FBO();
    }
    this->texture = texture;
    this->fbo = custom_fbo;
    this->rbo = custom_rbo;
    this->shader = nullptr;

    this->fbo->bindTexture(*texture);
    if (custom_rbo != nullptr){
        if (custom_rbo->width == 0 && custom_rbo->height == 0){
            custom_rbo->setStorage(texture->width, texture->height);
        }
        else if (texture->width != custom_rbo->width || texture->height != custom_rbo->height){
            throw std::invalid_argument("texture and RBO of different dimentions");
        }
        this->fbo->bindRBO(*custom_rbo);
    }
}

void Surface::setShader(Shader* shader){
    this->shader = shader;
}

void Surface::fill(char r, char g, char b, char a){
    fbo->setup();
    glClearColor(
        (float)(unsigned char)r / 255.0f, 
        (float)(unsigned char)g / 255.0f, 
        (float)(unsigned char)b / 255.0f, 
        (float)(unsigned char)a / 255.0f
    );
    glClear(GL_COLOR_BUFFER_BIT);
}

void Surface::clearRBO(){
    fbo->setup();
    glClear(GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

void Surface::overwrite(Surface& dest, int dest_x, int dest_y, int source_x, int source_y, int source_width, int source_height){
    if (source_width < 0) source_width = texture->width;
    if (source_height < 0) source_height = texture->height;
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo->ID);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, dest.fbo->ID);
    glBlitFramebuffer(
        source_x, source_y,
        source_x + source_width, source_y + source_height,
        dest_x, dest_y,                                 
        dest_x + source_width, dest_y + source_height,
        GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT,
        GL_NEAREST // GL_LINEAR for not pixelated
    );
}

void Surface::setup() const {
    fbo->bind();
    glDrawBuffers(fbo->binded_textures.size(), FBO::attachments);
    glViewport(0, 0, texture->width, texture->height);
}

// enables color blending
void Surface::enableBlend() const {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}
// enables depth testing (for 3D surfaces with RBO).
void Surface::enableDepth() const {   
    glEnable(GL_DEPTH_TEST);
}

// disables color blending
void Surface::disableBlend() const {
    glDisable(GL_BLEND);
}
// disables depth testing
void Surface::disableDepth() const {
    glDisable(GL_DEPTH_TEST);
}

void Surface::blit(Surface& dest, int dest_x, int dest_y, int source_x, int source_y, int source_width, int source_height){
    if (shader == nullptr){
        throw std::runtime_error("no shader to the surface was provided");
    }
    if (source_width < 0) source_width = texture->width;
    if (source_height < 0) source_height = texture->height;
    dest.fbo->bind();
    glDrawBuffers(dest.fbo->binded_textures.size(), FBO::attachments);
    glViewport(dest_x, dest_y, source_width, source_height);

    shader->activate();
    shader->setUniform("uv0", glm::vec2((float) source_x / texture->width, (float) source_y / texture->height));
    shader->setUniform("uv1", glm::vec2((float) (source_x + source_width) / texture->width, (float) (source_y + source_height) / texture->height));
    texture->bind();

    // TODO!!!
    // reusing vao, vbo and ebo that were already created. it looks awful, so please redo that later
    CppGame::CoreGeometry::vao2d_ptr->bind();
    CppGame::CoreGeometry::vbo2d_ptr->bind();
    CppGame::CoreGeometry::ebo_square_ptr->bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)0);
    CppGame::CoreGeometry::vao2d_ptr->unbind();
    CppGame::CoreGeometry::vbo2d_ptr->unbind();
    CppGame::CoreGeometry::ebo_square_ptr->unbind();
}
// deletes texture and fbo (if they were created at surface construction)
void Surface::Delete(){
    if (created_fbo){
        delete fbo;
    }
    if (created_texture){
        delete texture;
    }
}