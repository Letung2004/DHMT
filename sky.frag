#version 330 core
out vec4 FragColor;

in vec3 TexCoords;
in vec3 ViewDir;

uniform float uTime;

float hash(float n)
{
    return fract(sin(n) * 43758.5453123);
}

float circle(vec2 p, vec2 c, float r)
{
    return smoothstep(r, r - 0.02, length(p - c));
}

float cloudCluster(vec2 uv, float id)
{
    float xOffset = hash(id) * 0.4 - 0.2;
    float yOffset = hash(id + 13.7) * 0.1;
    
    vec2 c = vec2(xOffset, 0.3 + yOffset);
    
    float cloud = 0.0;
    cloud += circle(uv, c, 0.14);
    cloud += circle(uv, c + vec2(0.18, 0.02), 0.17);
    cloud += circle(uv, c + vec2(-0.18, 0.02), 0.14);
    
    return cloud;
}

void main()
{
    vec3 dir = normalize(ViewDir);
    
    // Sky gradient
    float t = clamp((dir.y + 0.1) / 1.1, 0.0, 1.0);
    vec3 skyBottom = vec3(0.5, 0.7, 0.9);
    vec3 skyTop = vec3(0.2, 0.4, 0.8);
    vec3 color = mix(skyBottom, skyTop, t);
    
    // Sun
    vec3 sunDir = normalize(vec3(0.6, 0.5, -0.5));
    float sun = pow(max(dot(dir, sunDir), 0.0), 256.0);
    sun += smoothstep(0.998, 1.0, dot(dir, sunDir)) * 0.8;
    vec3 sunColor = vec3(1.0, 0.95, 0.8);
    color += sun * sunColor;
    
    // Clouds (only in upper hemisphere)
    if (dir.y > 0.0)
    {
        vec2 cloudUV = dir.xz / (dir.y + 0.5);
        cloudUV.x += uTime * 0.02;
        
        float cellSize = 0.5;
        float cellID = floor(cloudUV.x / cellSize);
        
        vec2 localUV;
        localUV.x = fract(cloudUV.x / cellSize) * cellSize - cellSize * 0.5;
        localUV.y = cloudUV.y * 0.3;
        
        float cloud = 0.0;
        cloud += cloudCluster(localUV, cellID);
        cloud += cloudCluster(localUV, cellID - 1.0);
        cloud += cloudCluster(localUV, cellID + 1.0);
        
        cloud = clamp(cloud, 0.0, 1.0);
        cloud *= smoothstep(0.0, 0.2, dir.y); // Fade near horizon
        
        vec3 cloudColor = vec3(1.0);
        color = mix(color, cloudColor, cloud * 0.8);
    }
    
    FragColor = vec4(color, 1.0);
}
