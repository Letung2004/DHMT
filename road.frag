#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D tex0;
uniform float uTime;

void main()
{
    vec4 texColor = texture(tex0, TexCoord);
    FragColor = texColor;
}