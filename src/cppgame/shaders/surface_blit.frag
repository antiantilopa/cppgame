#version 330 core

in vec2 out_tex_coord;

uniform sampler2D texture1;

out vec4 FragColor;

void main()
{
    FragColor = texture(texture1, out_tex_coord);
}