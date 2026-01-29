// ============================================================
// THÊM VÀO main3d.cpp - PHẦN XE ĐỘNG 3D
// ============================================================

// Thêm vào đầu file, sau các include:
struct Car {
    glm::vec3 position;
    glm::vec3 color;
    float speed;
    float lane; // -1 or 1 (left or right lane)
    float size;
    float wheelRotation;
};

std::vector<Car> cars;

// Thêm vào phần init (trước main loop):
void initCars() {
    // Lane -1: moving forward (z direction)
    // Lane 1: moving backward (-z direction)
    
    for (int i = 0; i < 6; i++) {
        Car car;
        car.lane = (i % 2 == 0) ? -2.5f : 2.5f; // x position (left/right)
        car.position = glm::vec3(car.lane, 0.3f, (float)(i * 5 - 10));
        car.color = glm::vec3(
            0.4f + (rand() % 100) / 166.0f,
            0.4f + (rand() % 100) / 166.0f,
            0.4f + (rand() % 100) / 166.0f
        );
        car.speed = 2.0f + (rand() % 100) / 100.0f;
        car.size = 0.8f + (rand() % 50) / 100.0f;
        car.wheelRotation = 0.0f;
        
        // Cars in right lane move opposite direction
        if (car.lane > 0) car.speed *= -1.0f;
        
        cars.push_back(car);
    }
}

// Thêm vào main loop (trước hoặc sau vẽ buildings):
void updateAndDrawCars(float deltaTime, Shader& carShader, VAO& carVAO, 
                       glm::mat4 projection, glm::mat4 view, glm::vec3 cameraPos) 
{
    carShader.Activate();
    glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniform3f(glGetUniformLocation(carShader.ID, "lightPos"), 10.0f, 15.0f, 10.0f);
    glUniform3f(glGetUniformLocation(carShader.ID, "viewPos"), cameraPos.x, cameraPos.y, cameraPos.z);
    
    carVAO.Bind();
    
    for (auto& car : cars) {
        // Update position
        car.position.z += car.speed * deltaTime;
        car.wheelRotation += car.speed * deltaTime * 5.0f;
        
        // Wrap around
        if (car.speed > 0 && car.position.z > 15.0f) car.position.z = -15.0f;
        if (car.speed < 0 && car.position.z < -15.0f) car.position.z = 15.0f;
        
        // Draw car body
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, car.position);
        model = glm::scale(model, glm::vec3(car.size * 0.8f, car.size * 0.5f, car.size * 1.5f));
        
        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "objectColor"), car.color.x, car.color.y, car.color.z);
        
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        
        // Draw car roof (smaller cube on top)
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(0.0f, car.size * 0.35f, -car.size * 0.2f));
        model = glm::scale(model, glm::vec3(car.size * 0.6f, car.size * 0.3f, car.size * 0.8f));
        
        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "objectColor"), 
                   car.color.x * 0.8f, car.color.y * 0.8f, car.color.z * 0.8f);
        
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        
        // Draw wheels (4 small dark cubes)
        glm::vec3 wheelPositions[] = {
            glm::vec3(-car.size * 0.6f, -car.size * 0.3f,  car.size * 0.6f),
            glm::vec3( car.size * 0.6f, -car.size * 0.3f,  car.size * 0.6f),
            glm::vec3(-car.size * 0.6f, -car.size * 0.3f, -car.size * 0.6f),
            glm::vec3( car.size * 0.6f, -car.size * 0.3f, -car.size * 0.6f),
        };
        
        for (int i = 0; i < 4; i++) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, car.position + wheelPositions[i]);
            model = glm::rotate(model, car.wheelRotation, glm::vec3(1.0f, 0.0f, 0.0f));
            model = glm::scale(model, glm::vec3(car.size * 0.2f, car.size * 0.2f, car.size * 0.2f));
            
            glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(glGetUniformLocation(carShader.ID, "objectColor"), 0.1f, 0.1f, 0.1f);
            
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }
        
        // Draw headlights (2 small bright cubes at front)
        if (car.speed > 0) { // Forward moving cars
            glm::vec3 lightPositions[] = {
                glm::vec3(-car.size * 0.5f, 0.0f, car.size * 0.75f),
                glm::vec3( car.size * 0.5f, 0.0f, car.size * 0.75f),
            };
            
            for (int i = 0; i < 2; i++) {
                model = glm::mat4(1.0f);
                model = glm::translate(model, car.position + lightPositions[i]);
                model = glm::scale(model, glm::vec3(car.size * 0.15f, car.size * 0.15f, car.size * 0.1f));
                
                glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
                glUniform3f(glGetUniformLocation(carShader.ID, "objectColor"), 1.0f, 1.0f, 0.9f);
                
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
            }
        } else { // Backward moving cars - lights at back
            glm::vec3 lightPositions[] = {
                glm::vec3(-car.size * 0.5f, 0.0f, -car.size * 0.75f),
                glm::vec3( car.size * 0.5f, 0.0f, -car.size * 0.75f),
            };
            
            for (int i = 0; i < 2; i++) {
                model = glm::mat4(1.0f);
                model = glm::translate(model, car.position + lightPositions[i]);
                model = glm::scale(model, glm::vec3(car.size * 0.15f, car.size * 0.15f, car.size * 0.1f));
                
                glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
                glUniform3f(glGetUniformLocation(carShader.ID, "objectColor"), 1.0f, 1.0f, 0.9f);
                
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
            }
        }
    }
}

// ============================================================
// CÁCH SỬ DỤNG:
// ============================================================

/*
1. Thêm include ở đầu main3d.cpp:
   #include <vector>
   #include <cstdlib>
   #include <ctime>

2. Trong main(), trước main loop:
   srand(time(NULL));
   initCars();

3. Trong main loop, sau phần vẽ buildings:
   updateAndDrawCars(deltaTime, buildingShader, buildingVAO, 
                     projection, view, cameraPos);

4. Shader có thể dùng chung với buildings (buildingShader)
   hoặc tạo shader riêng nếu muốn hiệu ứng khác.

Note: Code này sử dụng buildingShader và buildingVAO, nhưng bạn
có thể tạo carShader riêng nếu muốn thêm hiệu ứng đặc biệt
như phản chiếu, metallic, etc.
*/

// ============================================================
// CẢI TIẾN NÂNG CAO:
// ============================================================

// 1. Thêm bóng cho xe (simple shadow):
void drawCarShadow(glm::vec3 position, float size, Shader& shadowShader, VAO& shadowVAO) {
    shadowShader.Activate();
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position.x, 0.02f, position.z));
    model = glm::scale(model, glm::vec3(size * 1.2f, 0.01f, size * 1.8f));
    
    // Set shader uniforms...
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

// 2. Thêm đèn pha chiếu sáng (spot light):
/*
Trong car fragment shader, thêm:
uniform vec3 spotlightPos;
uniform vec3 spotlightDir;
uniform float spotlightCutoff;

// Trong fragment shader:
vec3 lightDir = normalize(spotlightPos - FragPos);
float theta = dot(lightDir, normalize(-spotlightDir));
if (theta > spotlightCutoff) {
    // Apply spotlight
}
*/

// 3. Particle system cho exhaust (khói):
struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;
    float life;
    float size;
};

std::vector<Particle> particles;

void updateParticles(float deltaTime) {
    for (auto it = particles.begin(); it != particles.end();) {
        it->life -= deltaTime;
        if (it->life <= 0.0f) {
            it = particles.erase(it);
        } else {
            it->position += it->velocity * deltaTime;
            it->velocity.y += 0.5f * deltaTime; // Gravity
            ++it;
        }
    }
}

void emitParticle(glm::vec3 position) {
    Particle p;
    p.position = position;
    p.velocity = glm::vec3(
        ((rand() % 100) - 50) / 100.0f,
        0.5f,
        -1.0f
    );
    p.life = 1.0f;
    p.size = 0.1f;
    particles.push_back(p);
}
