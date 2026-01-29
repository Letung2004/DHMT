#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec2 uvScale;  // Kích thước tòa nhà để scale UV

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    
    // Scale UV theo kích thước tòa nhà
    // Mỗi 1.5m (chiều cao 1 tầng) = 1 lần lặp texture
    // Điều này tạo hiệu ứng cửa sổ thẳng hàng theo tầng
    // uvScale.x = width, uvScale.y = height
    vec2 scaledUV = aTexCoord * uvScale * vec2(1.3, 0.7);
    // Điều chỉnh: width x1.3, height x0.7 để cửa sổ vuông vức hơn
    TexCoord = scaledUV;
    
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
