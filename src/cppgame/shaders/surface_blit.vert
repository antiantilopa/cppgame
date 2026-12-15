#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTexture;

out vec2 out_tex_coord;

uniform vec2 uv0;
uniform vec2 uv1;

void main(){
    out_tex_coord = aTexture * (uv1 - uv0) + uv0;
    vec4 outputpos = vec4(aPos.x, aPos.y, 0.0, 1.0);
    gl_Position = outputpos;
    return;
}