#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 buildingColor;
uniform sampler2D tex0;

void main()
{
    // Lấy màu từ texture
    vec3 texColor = texture(tex0, TexCoord).rgb;
    
    // Kết hợp texture với buildingColor (tint rất nhẹ)
    vec3 objectColor = texColor * buildingColor;
    
    // === REALISTIC LIGHTING ===
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    // 1. Ambient Occlusion đơn giản (dựa vào hướng normal)
    // Các mặt hướng xuống sẽ tối hơn (bóng tự nhiên)
    float ao = 0.5 + 0.5 * norm.y;  // Mặt dưới tối hơn
    ao = clamp(ao, 0.3, 1.0);
    
    // 2. Ambient (ánh sáng môi trường với AO)
    float ambientStrength = 0.6;
    vec3 ambient = ambientStrength * objectColor * ao;
    
    // 3. Diffuse (ánh sáng khuếch tán - thực tế)
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = 0.8 * diff * objectColor;
    
    // 4. Specular (chỉ áp dụng nhẹ cho kính)
    float specularStrength = 0.08;
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfDir), 0.0), 8.0);
    vec3 specular = specularStrength * spec * vec3(1.0);
    
    // 5. Sky light (ánh sáng trời - quan trọng cho tòa nhà)
    vec3 skyLightDir = vec3(0.0, 1.0, 0.0);
    float skyDiff = max(dot(norm, skyLightDir), 0.0);
    vec3 skyLight = 0.3 * skyDiff * objectColor;
    
    // 6. Rim light (ánh sáng viền - tạo depth)
    float rim = 1.0 - max(dot(viewDir, norm), 0.0);
    rim = pow(rim, 3.0);
    vec3 rimLight = 0.1 * rim * vec3(1.0);
    
    // Tổng hợp
    vec3 result = ambient + diffuse + specular + skyLight + rimLight;
    
    // Gamma correction để màu tự nhiên hơn
    result = pow(result, vec3(0.95));
    
    FragColor = vec4(result, 1.0);
}
