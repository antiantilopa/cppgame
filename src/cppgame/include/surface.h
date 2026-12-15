#pragma once

#include "texture.h"
#include "FBO.h"
#include "RBO.h"


class Surface{
protected:
    Texture* texture;
    FBO* fbo;
    RBO* rbo; // Do not add rbo if surface is used for 2D.
    Shader* shader;

    bool created_texture;
    bool created_fbo;
public:
    
    // creates new texture.
    // creates new fbo. do not use this constructor for 3D.
    Surface(unsigned int width, unsigned int height);

    // fbo and rbo must be provided if using this for 3D.
    // do not provide rbo if using for 2D.
    Surface(Texture* texture, FBO* custom_fbo = nullptr, RBO* custom_rbo = nullptr); 
    
    // set shader with which blitting will occur
    // takes uv0 and uv1 normalized uniform vec2's
    void setShader(Shader* shader);

    // setups this surface to be drawn onto.
    void setup() const;

    // enables color blending
    void enableBlend() const;
    // enables depth testing (for 3D surfaces with RBO).
    void enableDepth() const;

    // disables color blending
    void disableBlend() const;
    // disables depth testing
    void disableDepth() const;


    void fill(char r, char g, char b, char a = -1);
    void clearRBO();

    // use this for 2D surface blitting. It is faster, but does not blend (alpha channel ignored).
    void overwrite(Surface& dest, int dest_x = 0, int dest_y = 0, int source_x = 0, int source_y = 0, int source_width = -1, int source_height = -1);
    
    // blits surface onto another surface. Uses provided shader for that.
    void blit(Surface& dest, int dest_x = 0, int dest_y = 0, int source_x = 0, int source_y = 0, int source_width = -1, int source_height = -1);

    // deletes texture and fbo (if they were created at surface construction)
    void Delete();
};