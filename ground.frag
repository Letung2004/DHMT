#version 330 core
out vec4 FragColor;

in vec2 TexCoord;
in vec3 FragPos;

uniform sampler2D tex0;

void main()
{
    vec3 grassColor = texture(tex0, TexCoord).rgb;
    
    // Add slight variation for realism
    float variation = sin(FragPos.x * 2.0) * cos(FragPos.z * 2.0) * 0.05 + 1.0;
    grassColor *= variation;
    
    FragColor = vec4(grassColor, 1.0);
}
