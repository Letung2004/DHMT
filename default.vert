#version 330 core
layout (location = 0) in vec2 aPos;
// Texture Coordinates
layout (location = 1) in vec2 aTex;
out float vY;

// Outputs the texture coordinates to the fragment shader
out vec2 TexCoord;

// Controls the scale of the vertices
uniform float scale;

void main()
{
    gl_Position = vec4(aPos, 0.0, 1.0);
    vY = aPos.y; 
    TexCoord = aTex;
}