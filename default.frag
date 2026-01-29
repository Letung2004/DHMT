#version 330 core
out vec4 FragColor;

in float vY;
in vec2 TexCoord;

uniform sampler2D tex0;
uniform vec3  uColor;
uniform int   uMode;     
uniform float uTime;
uniform vec2 uSunDir;

vec2 sdfNormal(float d, vec2 p)
{
    float eps = 0.002;
    float dx = length(p + vec2(eps, 0.0)) - length(p - vec2(eps, 0.0));
    float dy = length(p + vec2(0.0, eps)) - length(p - vec2(0.0, eps));
    return normalize(vec2(dx, dy));
}

float hash(float n)
{
    return fract(sin(n) * 43758.5453123);
}

float roadLine(vec2 uv, float y, float timeOffset)
{
    // độ dày vạch
    float thickness = 0.015;

    // mask theo trục y
    float lineY = smoothstep(thickness, 0.0, abs(uv.y - y));

    // đứt đoạn theo trục x
    float dash = step(0.5, fract(uv.x * 2.0 + timeOffset));

    return lineY * dash;
}

// ===============================
// SDF hình tròn m?m
// ===============================
float circle(vec2 p, vec2 c, float r)
{
    return smoothstep(r, r - 0.02, length(p - c));
}

// ===============================
// 1 C?M MÂY TRONG 1 Ô
// ===============================
float cloudCluster(vec2 uv, float id)
{
    float xOffset = hash(id) * 0.4 - 0.2;
    float yOffset = hash(id + 13.7) * 0.1;

    vec2 c = vec2(xOffset, 1.65 + yOffset);

    float cloud = 0.0;
    cloud += circle(uv, c,                     0.14);
    cloud += circle(uv, c + vec2( 0.18, 0.02), 0.17);
    cloud += circle(uv, c + vec2(-0.18, 0.02), 0.14);

    return cloud;
}

vec3 carColorFromID(float id)
{
    return vec3(
        0.4 + 0.6 * hash(id + 1.0),
        0.4 + 0.6 * hash(id + 2.0),
        0.4 + 0.6 * hash(id + 3.0)
    );
}

float box(vec2 p, vec2 b)
{
    vec2 d = abs(p) - b;
    return smoothstep(0.02, 0.0, max(d.x, d.y));
}

float rect(vec2 p, vec2 c, vec2 b)
{
    vec2 d = abs(p - c) - b;
    return smoothstep(0.02, 0.0, max(d.x, d.y));
}

float triangle(vec2 p, float w, float h)
{
    // p: tọa độ local, gốc ở tâm đáy tam giác
    p.x = abs(p.x);
    float k = w / h;
    float d = max(p.x - (h - p.y) * k, abs(p.y) - h);
    return smoothstep(0.02, 0.0, d);
}

float trapezoid(vec2 p, float top, float bottom, float h)
{
    p.y += h * 0.5;
    float k = (bottom - top) / h;
    float w = top + k * p.y;
    return smoothstep(0.02, 0.0, max(abs(p.x) - w, abs(p.y) - h * 0.5));
}

vec2 rotate(vec2 p, float a)
{
    float s = sin(a);
    float c = cos(a);
    return vec2(c * p.x - s * p.y,
                s * p.x + c * p.y);
}

void wheel(vec2 uv, vec2 center, float angle,
           out float tire, out float rim)
{
    vec2 p = rotate(uv - center, angle);
    float r = length(p);

    tire = smoothstep(0.06, 0.055, r);
    rim  = smoothstep(0.035, 0.030, r);
}

void car(vec2 uv, float speed,
         out float body,
         out float tire,
         out float rim,
         out float window)
{
    float w1 = box(uv - vec2(-0.06, 0.07), vec2(0.035, 0.03));
    float w2 = box(uv - vec2( 0.06, 0.07), vec2(0.035, 0.03));

    window = clamp(w1 + w2, 0.0, 1.0);
    float bodyBase = box(uv, vec2(0.18, 0.06));
    float roof = trapezoid(uv - vec2(0.0, 0.12), 0.12, 0.06, 0.06);

    body = clamp(bodyBase + roof, 0.0, 1.0);

    float angle = uTime * speed * 8.0;

    float t1, r1, t2, r2;
    wheel(uv, vec2(-0.12, -0.06), angle, t1, r1);
    wheel(uv, vec2( 0.12, -0.06), angle, t2, r2);

    tire = clamp(t1 + t2, 0.0, 1.0);
    rim  = clamp(r1 + r2, 0.0, 1.0);
}

float carShadow(vec2 uv, vec2 carPos, float scale)
{
    vec2 p = (uv - carPos) / scale;

    // bóng nằm NGAY DƯỚI bánh
    p.y += 0.09;

    // ép dẹt
    p.y *= 3.5;

    float d = length(p);
    return smoothstep(0.25, 0.0, d);
}

float circleLocal(vec2 p, float r)
{
    return smoothstep(r, r - 0.02, length(p));
}

float treeShape(vec2 p)
{
    float trunk = rect(
        p,
        vec2(0.0, -0.12),
        vec2(0.02, 0.1)
    );

    float leaf1 = circleLocal(p - vec2(0.0, 0.05), 0.09);
    float leaf2 = circleLocal(p - vec2(-0.05, 0.02), 0.07);
    float leaf3 = circleLocal(p - vec2( 0.05, 0.02), 0.07);

    float leaves = max(leaf1, max(leaf2, leaf3));

    // GỘP thân + tán
    return max(trunk, leaves);
}

float treeShadowUnified(vec2 p, vec2 shadowDir)
{
    // đẩy bóng theo hướng ngược mặt trời
    p += shadowDir * 0.18;

    // ép dẹt theo trục y (nằm trên mặt đất)
    p.y *= 3.8;

    float shadow = treeShape(p);

    // làm mềm + giảm độ đậm
    return shadow * 0.45;
}

void main()
{
    // ===============================
    // PH?N D??I – GI? NGUYÊN MÀU
    // ===============================
    if (uMode == 0)
    {
        FragColor = vec4(uColor, 1.0);
        return;
    }

    if (uMode == 1)
    {
        float t = clamp((vY - 0.5) / 0.5, 0.0, 1.0);
        vec3 skyBottom = vec3(0.4, 0.7, 1.0);
        vec3 skyTop    = vec3(0.1, 0.3, 0.8);
        vec3 color     = mix(skyBottom, skyTop, t);

        vec2 uv = vec2(
            (gl_FragCoord.x / 1000.0) * 2.0 - 1.0,
            (gl_FragCoord.y / 800.0)  * 2.0 - 1.0
        );

        vec2 sunPos = vec2(0.6, 0.8);
        float sunRadius = 0.12;

        float sun = smoothstep(
            sunRadius,
            sunRadius - 0.02,
            distance(uv, sunPos)
        );

        vec3 sunColor = vec3(1.0, 0.9, 0.25);

        // v? m?t tr?i LÊN b?u tr?i
        color = mix(color, sunColor, sun);

        float speed = 0.18;
        vec2 cloudUV = uv;
        cloudUV.x += uTime * speed;

        float cellSize = 0.9;
        float cellID = floor(cloudUV.x / cellSize);
        float yRand = (hash(cellID + 17.3) - 0.5) * 0.3 - 0.15;

        vec2 localUV;
        localUV.x = fract(cloudUV.x / cellSize) * cellSize - cellSize * 0.5;
        localUV.y = cloudUV.y + yRand;
        float cloudScale = 0.4; 

        vec2 scaledUV = localUV / cloudScale;

        float cloud = 0.0;
        cloud += cloudCluster(scaledUV, cellID);
        cloud += cloudCluster(scaledUV, cellID - 1.0);
        cloud += cloudCluster(scaledUV, cellID + 1.0);

        cloud = clamp(cloud, 0.0, 1.0);

        vec3 cloudColor = vec3(1.0);

        color = mix(color, cloudColor, cloud);

        FragColor = vec4(color, 1.0);
    }

    if (uMode == 2)
    {
        vec2 uv = vec2(
            (gl_FragCoord.x / 1000.0) * 2.0 - 1.0,
            (gl_FragCoord.y / 800.0)  * 2.0 - 1.0
        );

        vec3 road = vec3(0.45);
        vec3 color = road;

        // ===============================
        // VẠCH KẺ ĐƯỜNG
        // ===============================
        float lineSpeed = uTime * 0.4;

        // vạch giữa 2 làn
        float midLine = roadLine(uv, -0.75, lineSpeed);


        vec3 lineColor = vec3(0.9);

        color = mix(color, lineColor, midLine);

        // ===============================
        // LÀN TRÊN – TRÁI → PHẢI
        // ===============================
        for (int i = 0; i < 3; i++)
        {
            float id = float(i) + 10.0;
            float speed = 0.25 + hash(id) * 0.2;

            float x = fract(uTime * speed + hash(id)) * 2.4 - 1.2;
            float laneOffset = (hash(id + 50.0) - 0.5) * 0.06;
            float y = -0.6 + laneOffset;

            vec2 carPos = vec2(x, y);

            float scale = 0.5;

            // ---- BÓNG ----
            float shadow = carShadow(uv, carPos, scale);
            color *= (1.0 - 0.35 * shadow);

            // ---- XE ----
            vec2 carUV = (uv - carPos) / scale;

            float body, tire, rim, window;
            car(carUV, speed, body, tire, rim, window);

            vec3 carCol = carColorFromID(id);

            if (body > 0.0)
            {
                // ================= LIGHT SETUP =================
                vec3 base = carCol * 0.55;   // ambient nhẹ

                // Tọa độ local thân xe
                vec2 p = carUV;

                // Hai vị trí đèn giả lập ở 2 góc trên nóc
                vec2 lightPos1 = vec2(-0.12, 0.18);
                vec2 lightPos2 = vec2( 0.12, 0.18);

                // khoảng cách tới đèn
                float d1 = length(p - lightPos1);
                float d2 = length(p - lightPos2);

                // vùng ảnh hưởng highlight
                float h1 = smoothstep(0.25, 0.0, d1);
                float h2 = smoothstep(0.25, 0.0, d2);

                // gom lại
                float highlight = clamp(h1 + h2, 0.0, 1.0);

                // làm sắc nét vùng bóng
                highlight = pow(highlight, 0.5);

                // tạo gradient sáng trên nóc
                float roofMask = smoothstep(0.02, 0.15, p.y);

                // màu cuối
                vec3 litCar = base + carCol * 0.8 * roofMask + vec3(1.0) * highlight;

                color = mix(color, litCar, body);
            }

            color = mix(color, vec3(0.0), tire);   // lốp đen
            color = mix(color, vec3(1.0), rim);    // mâm trắng
            color = mix(color, vec3(1.0), window); // cửa sổ trắng
        }

        // ===============================
        // LÀN DƯỚI – PHẢI → TRÁI
        // ===============================
        for (int i = 0; i < 3; i++)
        {
            float id = float(i) + 10.0;
            float speed = 0.25 + hash(id) * 0.2;

            float x = 1.2 - fract(uTime * speed + hash(id)) * 2.4;
            float laneOffset = (hash(id + 80.0) - 0.5) * 0.06;
            float y = -0.9 + laneOffset;

            vec2 carPos = vec2(x, y);

            float scale = 0.5;

            // ---- BÓNG ----
            float shadow = carShadow(uv, carPos, scale);
            color *= (1.0 - 0.35 * shadow);

            // ---- XE ----
            vec2 carUV = (uv - carPos) / scale;

            float body, tire, rim, window;
            car(carUV, speed, body, tire, rim, window);

            vec3 carCol = carColorFromID(id);

            color = mix(color, carCol, body);      // thân xe
            color = mix(color, vec3(0.0), tire);   // lốp đen
            color = mix(color, vec3(1.0), rim);    // mâm trắng
            color = mix(color, vec3(1.0), window); // cửa sổ trắng
        }

        FragColor = vec4(color, 1.0);
        return;
    }

    if (uMode == 3)
    {
        // UV local trong HCN (8,4)
        vec2 uv = vec2(
            (gl_FragCoord.x / 1000.0) * 2.0 - 1.0,
            vY                      // 0 → 1 trong HCN
        );

        vec3 color = vec3(0.9, 0.9, 0.85); // nền khu nhà

        float houseScale = 0.5;

        for (int i = 0; i < 6; i++)
        {
            float id = float(i);

            float w = 0.20 + 0.04 * hash(id);
            float h = 0.30 + 0.25 * hash(id + 5.0);

            float x = -0.9 + id * 0.35;
            float y = 0.05;

            // UV local cho từng nhà (đã scale)
            vec2 huv = (uv - vec2(x, y)) / houseScale;

            // ===== THÂN NHÀ =====
            float body = box(
                vec2(huv.x, huv.y - h * 0.5),
                vec2(w, h * 0.5)
            );

            vec3 houseColor = vec3(
                0.45 + 0.3 * hash(id + 2.0),
                0.4  + 0.3 * hash(id + 3.0),
                0.35 + 0.3 * hash(id + 4.0)
            );

            color = mix(color, houseColor, body);

            // ===== NÓC TAM GIÁC =====
            float roof = trapezoid(
                vec2(huv.x, huv.y - (h + 0.1)),
                w * 1.05,   // đỉnh mái
                w * 0.75,   // đáy mái
                h * 0.25
            );

            color = mix(color, houseColor * 0.8, roof);

            // ===== CỬA CHÍNH =====
            float door = box(
                vec2(huv.x, huv.y - h * 0.15),
                vec2(w * 0.18, h * 0.15)
            );

            color = mix(color, vec3(0.65, 0.15, 0.15), door);

            // ===== CỬA SỔ =====
            float winL = box(
                vec2(huv.x - w * 0.4, huv.y - h * 0.65),
                vec2(w * 0.18, h * 0.15)
            );

            float winR = box(
                vec2(huv.x + w * 0.4, huv.y - h * 0.65),
                vec2(w * 0.18, h * 0.15)
            );

            float window = clamp(winL + winR, 0.0, 1.0);
            color = mix(color, vec3(0.6, 0.8, 0.95), window);
        }

        FragColor = vec4(color, 1.0);
        return;
    }

    if (uMode == 4)
    {
        // ===============================
        // BASE TEXTURE
        // ===============================
        vec4 tex = texture(tex0, TexCoord);

        // UV chuẩn cho SDF
        vec2 uv = TexCoord * 2.0 - 1.0;

        vec3 color = tex.rgb;

        const int TREE_COUNT = 5;

        for (int i = 0; i < TREE_COUNT; i++)
        {
            float id = float(i);

            // vị trí cây theo UV texture
            float x = -0.8 + id * 0.4;
            float y = 0.0;

            vec2 p = uv - vec2(x, y);
            p.y /= 5;

            // ===== BÓNG CÂY =====
            vec2 shadowDir = normalize(vec2(-uSunDir.x, abs(uSunDir.y)));
            float shadow = treeShadowUnified(p, shadowDir);
            color = mix(color, vec3(0.0), shadow);

            // ===== THÂN CÂY =====
            float trunk = rect(
                p,
                vec2(0.0, -0.12),
                vec2(0.025, 0.15)
            );

            color = mix(color, vec3(0.45, 0.25, 0.1), trunk);

            // ===== TÁN CÂY =====
            float leaf1 = circleLocal(p - vec2(0.0, 0.05), 0.09);
            float leaf2 = circleLocal(p - vec2(-0.05, 0.02), 0.07);
            float leaf3 = circleLocal(p - vec2( 0.05, 0.02), 0.07);

            float leaves = max(leaf1, max(leaf2, leaf3));
            color = mix(color, vec3(0.15, 0.55, 0.2), leaves);
        }

        FragColor = vec4(color, tex.a);
        return;
    }

}

