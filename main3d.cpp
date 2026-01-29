#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Texture.h"
const int WIDTH = 1200;
const int HEIGHT = 900;
// Car structure
struct Car
{
    glm::vec3 position;
    glm::vec3 bodyColor;   // Mau than xe
    glm::vec3 roofColor;   // Mau noc xe (thuong toi hon)
    glm::vec3 windowColor; // Mau kinh cua so
    float speed;
    float lane;          // Vi tri lan duong (-2.5f hoac 2.5f)
    float bodyWidth;     // Chieu rong than xe
    float bodyHeight;    // Chieu cao than xe
    float bodyLength;    // Chieu dai than xe
    float roofWidth;     // Chieu rong noc xe (nho hon than)
    float roofHeight;    // Chieu cao noc xe
    float roofLength;    // Chieu dai noc xe (nho hon than)
    float wheelRadius;   // Ban kinh banh xe
    float wheelRotation; // Goc quay banh xe
};
std::vector<Car> cars;
// Initialize cars with varied properties
void initCars()
{
    srand(time(NULL));
    for (int i = 0; i < 6; i++)
    {
        Car car;
        // Vi tri lan duong
        car.lane = (i % 2 == 0) ? -2.5f : 2.5f;
        car.position = glm::vec3(car.lane, 0.0f, (float)(i * 6 - 15));
        // Mau sac ngau nhien
        float r = 0.3f + (rand() % 100) / 150.0f;
        float g = 0.3f + (rand() % 100) / 150.0f;
        float b = 0.3f + (rand() % 100) / 150.0f;
        car.bodyColor = glm::vec3(r, g, b);
        car.roofColor = car.bodyColor * 1.0f;          // Noc toi hon than
        car.windowColor = glm::vec3(0.5f, 0.7f, 0.9f); // Mau kinh xanh nhat
        // Kich thuoc than xe
        car.bodyWidth = 0.9f;
        car.bodyHeight = 0.5f;
        car.bodyLength = 1.8f;
        // Kich thuoc noc xe (nho hon than)
        car.roofWidth = 0.7f;
        car.roofHeight = 0.4f;
        car.roofLength = 1.0f;
        // Banh xe
        car.wheelRadius = 0.25f;
        car.wheelRotation = 0.0f;
        // Toc do
        car.speed = 2.5f + (rand() % 150) / 100.0f;
        if (car.lane > 0)
            car.speed *= -1.0f; // Lan phai di nguoc chieu
        cars.push_back(car);
    }
}

void updateAndDrawCars(float deltaTime, Shader &carShader, VAO &cubeVAO, VAO &wheelVAO,
                       int wheelIndexCount, glm::mat4 projection, glm::mat4 view, glm::vec3 cameraPos)
{
    carShader.Activate();
    glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniform3f(glGetUniformLocation(carShader.ID, "lightPos"), 10.0f, 15.0f, 10.0f);
    glUniform3f(glGetUniformLocation(carShader.ID, "viewPos"), cameraPos.x, cameraPos.y, cameraPos.z);

    for (auto &car : cars)
    {
        // Cap nhat vi tri va goc quay banh xe
        car.position.z += car.speed * deltaTime;
        car.wheelRotation += car.speed * deltaTime * 8.0f;

        // Wrap around khi xe ra ngoai man hinh
        if (car.speed > 0 && car.position.z > 20.0f)
            car.position.z = -20.0f;
        if (car.speed < 0 && car.position.z < -20.0f)
            car.position.z = 20.0f;

        float carBaseY = car.wheelRadius * 0.8f; // Do cao tu mat dat

        // ===== 1. VE THAN XE (hinh hop to) =====
        cubeVAO.Bind();
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(0.0f, carBaseY + car.bodyHeight / 2.0f, 0.0f));
        model = glm::scale(model, glm::vec3(car.bodyWidth, car.bodyHeight, car.bodyLength));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.bodyColor.x, car.bodyColor.y, car.bodyColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // ===== 2. VE NOC XE (hinh hop nho o tren) =====
        model = glm::mat4(1.0f);
        float roofY = carBaseY + car.bodyHeight + car.roofHeight / 2.0f;
        float roofZ = car.roofLength * 0.1f; // Lui ve phia sau mot chut
        model = glm::translate(model, car.position + glm::vec3(0.0f, roofY, roofZ));
        model = glm::scale(model, glm::vec3(car.roofWidth, car.roofHeight, car.roofLength));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.roofColor.x, car.roofColor.y, car.roofColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // ===== 3. VE CUA SO 2 BEN (trai va phai) =====
        // Cua so ben trai truoc
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(
                                                         -car.roofWidth * 0.52f, // Ra ngoai mot chut de thay ro
                                                         roofY,
                                                         car.roofLength * 0.25f));
        model = glm::scale(model, glm::vec3(0.05f, car.roofHeight * 0.6f, car.roofLength * 0.35f));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.windowColor.x, car.windowColor.y, car.windowColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // Cua so ben phai truoc
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(
                                                         car.roofWidth * 0.52f,
                                                         roofY,
                                                         car.roofLength * 0.25f));
        model = glm::scale(model, glm::vec3(0.05f, car.roofHeight * 0.6f, car.roofLength * 0.35f));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.windowColor.x, car.windowColor.y, car.windowColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // Cua so ben trai sau
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(
                                                         -car.roofWidth * 0.52f,
                                                         roofY,
                                                         -car.roofLength * 0.25f));
        model = glm::scale(model, glm::vec3(0.05f, car.roofHeight * 0.6f, car.roofLength * 0.3f));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.windowColor.x, car.windowColor.y, car.windowColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // Cua so ben phai sau
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(
                                                         car.roofWidth * 0.52f,
                                                         roofY,
                                                         -car.roofLength * 0.25f));
        model = glm::scale(model, glm::vec3(0.05f, car.roofHeight * 0.6f, car.roofLength * 0.3f));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.windowColor.x, car.windowColor.y, car.windowColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // ===== 4. VE CUA SO PHIA TRUOC (windshield) =====
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(
                                                         0.0f,
                                                         roofY,
                                                         car.roofLength * 0.6f // Phia truoc noc xe
                                                         ));
        model = glm::scale(model, glm::vec3(car.roofWidth * 0.9f, car.roofHeight * 0.6f, 0.05f));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.windowColor.x, car.windowColor.y, car.windowColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // ===== 5. VE CUA SO PHIA SAU (rear window) =====
        model = glm::mat4(1.0f);
        model = glm::translate(model, car.position + glm::vec3(
                                                         0.0f,
                                                         roofY,
                                                         -car.roofLength * 0.4f // Phia sau noc xe
                                                         ));
        model = glm::scale(model, glm::vec3(car.roofWidth * 0.8f, car.roofHeight * 0.55f, 0.05f));

        glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"),
                    car.windowColor.x, car.windowColor.y, car.windowColor.z);

        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

        // ===== 6. VE 4 BANH XE =====
        wheelVAO.Bind();

        glm::vec3 wheelPositions[] = {
            glm::vec3(-car.bodyWidth * 0.5f, car.wheelRadius, car.bodyLength * 0.5f),  // Truoc trai
            glm::vec3(car.bodyWidth * 0.5f, car.wheelRadius, car.bodyLength * 0.5f),   // Truoc phai
            glm::vec3(-car.bodyWidth * 0.5f, car.wheelRadius, -car.bodyLength * 0.5f), // Sau trai
            glm::vec3(car.bodyWidth * 0.5f, car.wheelRadius, -car.bodyLength * 0.5f),  // Sau phai
        };

        for (int i = 0; i < 4; i++)
        {
            // VE VANH NGOAI (mau den - lop xe)
            model = glm::mat4(1.0f);
            model = glm::translate(model, car.position + wheelPositions[i]);
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
            model = glm::rotate(model, car.wheelRotation, glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(car.wheelRadius, car.wheelRadius * 0.5f, car.wheelRadius));

            glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"), 0.1f, 0.1f, 0.1f);

            glDrawElements(GL_TRIANGLES, wheelIndexCount, GL_UNSIGNED_INT, 0);

            // VE VANH TRONG (mau trang - mam xe)
            model = glm::mat4(1.0f);
            model = glm::translate(model, car.position + wheelPositions[i]);
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
            model = glm::rotate(model, car.wheelRotation, glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(car.wheelRadius * 0.5f, car.wheelRadius * 0.52f, car.wheelRadius * 0.5f));

            glUniformMatrix4fv(glGetUniformLocation(carShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(glGetUniformLocation(carShader.ID, "buildingColor"), 0.9f, 0.9f, 0.9f);

            glDrawElements(GL_TRIANGLES, wheelIndexCount, GL_UNSIGNED_INT, 0);
        }
    }
}

// Tree structure with L-System approach
struct ProceduralTree
{
    glm::vec3 position;
    float trunkHeight;
    float trunkRadius;
    glm::vec3 trunkColor;
    glm::vec3 leafColor;
    int depth;       // Độ sâu đệ quy (số lần phân nhánh)
    int seed;        // Seed để tạo cây nhất quán
    int canopyShape; // Hình dạng tán: 0=tròn, 1=ellipsoid cao, 2=ellipsoid rộng
    float windPhase; // Pha dao động gió (mỗi cây khác nhau)
};

std::vector<ProceduralTree> proceduralTrees;

// Hàm khởi tạo cây theo L-System - REALISTIC
void initProceduralTrees()
{
    srand(time(NULL));
    int baseSeed = time(NULL) + 200;

    // Cây bên trái đường - đa dạng hơn
    for (int i = 0; i < 10; i++)
    {
        ProceduralTree tree;
        tree.position = glm::vec3(-6.5f, 0.0f, -18.0f + i * 4.0f);

        // Kích thước thực tế hơn - cây cao 2-3m
        tree.trunkHeight = 1.8f + (rand() % 60) / 100.0f; // 1.8 - 2.4m
        tree.trunkRadius = 0.15f + (rand() % 8) / 200.0f; // 0.15 - 0.19m

        // Màu vỏ cây realistic - nâu đật tự nhiên
        float brownVariation = (rand() % 15) / 100.0f;
        tree.trunkColor = glm::vec3(0.35f + brownVariation, 0.22f + brownVariation * 0.5f, 0.12f);

        // Màu lá xanh tự nhiên - variation từ xanh đậm đến xanh sáng
        float greenBase = 0.45f + (rand() % 30) / 100.0f; // 0.45 - 0.75
        float greenVariation = (rand() % 20) / 100.0f;
        tree.leafColor = glm::vec3(0.15f + greenVariation * 0.3f, greenBase, 0.15f + greenVariation * 0.2f);

        tree.depth = 3 + (i % 2); // 3-4 cấp phân nhánh (cây có variation)
        tree.seed = baseSeed + i;
        tree.canopyShape = rand() % 3;           // 0, 1, hoặc 2
        tree.windPhase = (rand() % 100) / 10.0f; // 0-10

        proceduralTrees.push_back(tree);
    }

    // Cây bên phải đường
    for (int i = 0; i < 10; i++)
    {
        ProceduralTree tree;
        tree.position = glm::vec3(6.5f, 0.0f, -18.0f + i * 4.0f);

        tree.trunkHeight = 1.8f + (rand() % 60) / 100.0f;
        tree.trunkRadius = 0.15f + (rand() % 8) / 200.0f;

        float brownVariation = (rand() % 15) / 100.0f;
        tree.trunkColor = glm::vec3(0.35f + brownVariation, 0.22f + brownVariation * 0.5f, 0.12f);

        float greenBase = 0.45f + (rand() % 30) / 100.0f;
        float greenVariation = (rand() % 20) / 100.0f;
        tree.leafColor = glm::vec3(0.15f + greenVariation * 0.3f, greenBase, 0.15f + greenVariation * 0.2f);

        tree.depth = 3 + (i % 2);
        tree.seed = baseSeed + i + 10;
        tree.canopyShape = rand() % 3;
        tree.windPhase = (rand() % 100) / 10.0f;

        proceduralTrees.push_back(tree);
    }
}
// Hàm đệ quy vẽ nhánh cây - REALISTIC
void drawBranch(Shader &shader, VAO &cylinderVAO, VAO &sphereVAO,
                int cylinderIndexCount, int sphereIndexCount,
                glm::vec3 startPos, glm::vec3 direction,
                float length, float radius, int depth,
                glm::vec3 trunkColor, glm::vec3 leafColor)
{
    if (depth <= 0)
    {
        // Điều kiện dừng: vẽ nhiều lá tạo cụm dày
        sphereVAO.Bind();

        // Vẽ cụm lá chính (to hơn)
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, startPos);
        model = glm::scale(model, glm::vec3(radius * 8.0f)); // Lá dày hơn

        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
        // Màu lá sáng hơn ở ngoài
        glm::vec3 brightLeaf = leafColor * 1.2f;
        glUniform3f(glGetUniformLocation(shader.ID, "buildingColor"),
                    brightLeaf.x, brightLeaf.y, brightLeaf.z);
        glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);

        // Thêm các cụm lá nhỏ xung quanh (tạo độ dày)
        for (int i = 0; i < 3; i++)
        {
            float offsetAngle = i * 2.0f * 3.14159f / 3.0f;
            float offsetDist = radius * 3.0f;
            glm::vec3 offset = glm::vec3(
                cos(offsetAngle) * offsetDist,
                (rand() % 100 - 50) / 200.0f,
                sin(offsetAngle) * offsetDist);

            glm::mat4 leafModel = glm::mat4(1.0f);
            leafModel = glm::translate(leafModel, startPos + offset);
            leafModel = glm::scale(leafModel, glm::vec3(radius * 5.0f));

            glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(leafModel));
            glUniform3f(glGetUniformLocation(shader.ID, "buildingColor"),
                        leafColor.x, leafColor.y, leafColor.z);
            glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
        }
        return;
    }

    // Tính điểm kết thúc của nhánh
    glm::vec3 endPos = startPos + direction * length;

    // Vẽ nhánh hiện tại (cylinder) với texture vỏ cây
    cylinderVAO.Bind();

    // Tính toán ma trận xoay để cylinder hướng theo direction
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 right = glm::normalize(glm::cross(up, direction));
    if (glm::length(right) < 0.001f)
    {
        right = glm::vec3(1.0f, 0.0f, 0.0f);
    }
    glm::vec3 forward = glm::normalize(glm::cross(right, direction));

    glm::mat4 rotMatrix = glm::mat4(1.0f);
    rotMatrix[0] = glm::vec4(right, 0.0f);
    rotMatrix[1] = glm::vec4(glm::normalize(direction), 0.0f);
    rotMatrix[2] = glm::vec4(forward, 0.0f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, (startPos + endPos) * 0.5f);
    model = model * rotMatrix;
    model = glm::scale(model, glm::vec3(radius, length, radius));

    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));

    // Màu vỏ tối dần theo độ sâu (nhá nhỏ sáng hơn)
    float depthFactor = 1.0f - (depth * 0.1f);
    glm::vec3 branchColor = trunkColor * (0.8f + depthFactor * 0.4f);
    glUniform3f(glGetUniformLocation(shader.ID, "buildingColor"),
                branchColor.x, branchColor.y, branchColor.z);

    glDrawElements(GL_TRIANGLES, cylinderIndexCount, GL_UNSIGNED_INT, 0);

    // Tham số cho nhánh con - realistic hơn
    float branchAngleBase = 0.6f + (rand() % 20) / 100.0f;       // 0.6-0.8 rad (~35-45 độ)
    float newLength = length * (0.65f + (rand() % 15) / 100.0f); // 0.65-0.8
    float newRadius = radius * 0.7f;                             // Nhỏ dần

    int numBranches = 2 + (rand() % 2); // 2-3 nhánh

    // Vẽ các nhánh con
    for (int i = 0; i < numBranches; i++)
    {
        // Góc xoay quanh trục chính (phân bố đều)
        float rotationAngle = (float)i / numBranches * 2.0f * 3.14159f + (rand() % 100) / 100.0f;

        // Góc nghiêng ra ngoài - tự nhiên hơn
        float tiltAngle = branchAngleBase + (rand() % 30 - 15) / 100.0f;

        // Tạo vector hướng mới
        glm::vec3 newDir = direction;

        // Tạo vector vuông góc với direction để làm trục xoay nghiêng
        glm::vec3 perpAxis = glm::vec3(1.0f, 0.0f, 0.0f);
        if (abs(glm::dot(direction, perpAxis)) > 0.9f)
        {
            perpAxis = glm::vec3(0.0f, 0.0f, 1.0f);
        }
        perpAxis = glm::normalize(glm::cross(direction, perpAxis));

        // Xoay nghiêng ra ngoài
        glm::mat4 tiltMat = glm::rotate(glm::mat4(1.0f), tiltAngle, perpAxis);
        newDir = glm::vec3(tiltMat * glm::vec4(newDir, 0.0f));

        // Bước 2: Xoay quanh trục direction để phân bố tròn
        glm::mat4 rotMat = glm::rotate(glm::mat4(1.0f), rotationAngle, direction);
        newDir = glm::vec3(rotMat * glm::vec4(newDir, 0.0f));
        newDir = glm::normalize(newDir);

        // Đệ quy vẽ nhánh con
        drawBranch(shader, cylinderVAO, sphereVAO, cylinderIndexCount, sphereIndexCount,
                   endPos, newDir, newLength, newRadius, depth - 1, trunkColor, leafColor);
    }
}
// Hàm vẽ tất cả cây theo L-System - VỚI ANIMATION
void drawProceduralTrees(Shader &shader, VAO &cylinderVAO, VAO &sphereVAO,
                         int cylinderIndexCount, int sphereIndexCount,
                         glm::mat4 projection, glm::mat4 view, glm::vec3 cameraPos)
{
    shader.Activate();
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniform3f(glGetUniformLocation(shader.ID, "lightPos"), 10.0f, 15.0f, 10.0f);
    glUniform3f(glGetUniformLocation(shader.ID, "viewPos"), cameraPos.x, cameraPos.y, cameraPos.z);

    float time = glfwGetTime(); // Để tạo animation

    for (auto &tree : proceduralTrees)
    {
        // Đặt seed cho cây để nhất quán
        srand(tree.seed);

        // === VẼ THÂN CÂY CHÍNH VỚI GIÓ NHẾ ===
        cylinderVAO.Bind();

        // Hiệu ứng gió nhẹ - cây hơi nghiêng
        float windStrength = 0.015f;
        float windOffset = sin(time * 1.5f + tree.windPhase) * windStrength;

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, tree.position + glm::vec3(windOffset, tree.trunkHeight / 2.0f, 0.0f));
        model = glm::scale(model, glm::vec3(tree.trunkRadius, tree.trunkHeight, tree.trunkRadius));

        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));

        // Màu thân cây với gradient nhẹ (tối hơn ở gốc)
        glm::vec3 darkTrunk = tree.trunkColor * 0.8f;
        glUniform3f(glGetUniformLocation(shader.ID, "buildingColor"),
                    darkTrunk.x, darkTrunk.y, darkTrunk.z);

        glDrawElements(GL_TRIANGLES, cylinderIndexCount, GL_UNSIGNED_INT, 0);

        // Bắt đầu vẽ từ gốc cây, hướng lên trên
        glm::vec3 startPos = tree.position + glm::vec3(windOffset * 0.5f, 0.0f, 0.0f);
        glm::vec3 direction = glm::vec3(0.0f, 1.0f, 0.0f); // Hướng lên

        drawBranch(shader, cylinderVAO, sphereVAO,
                   cylinderIndexCount, sphereIndexCount,
                   startPos, direction,
                   tree.trunkHeight, tree.trunkRadius, tree.depth,
                   tree.trunkColor, tree.leafColor);

        // === THÊM TÁN LÁ TỔNG THỂ Ở ĐỈNH (canopy) ===
        sphereVAO.Bind();

        float canopyY = tree.trunkHeight * 1.3f; // Cao hơn một chút
        float windSway = sin(time * 2.0f + tree.windPhase) * windStrength * 2.0f;

        glm::mat4 canopyModel = glm::mat4(1.0f);
        canopyModel = glm::translate(canopyModel, tree.position + glm::vec3(windSway, canopyY, 0.0f));

        // Hình dạng tán khác nhau
        if (tree.canopyShape == 0)
        {
            // Hình cầu
            canopyModel = glm::scale(canopyModel, glm::vec3(0.8f));
        }
        else if (tree.canopyShape == 1)
        {
            // Ellipsoid cao (hình trứng đứng)
            canopyModel = glm::scale(canopyModel, glm::vec3(0.7f, 1.0f, 0.7f));
        }
        else
        {
            // Ellipsoid rộng (hình trứng nằm)
            canopyModel = glm::scale(canopyModel, glm::vec3(0.9f, 0.7f, 0.9f));
        }

        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(canopyModel));

        // Màu lá tổng thể - sáng hơn một chút
        glm::vec3 brightCanopy = tree.leafColor * 1.3f;
        glUniform3f(glGetUniformLocation(shader.ID, "buildingColor"),
                    brightCanopy.x, brightCanopy.y, brightCanopy.z);

        glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
    }
}

// Function to generate sphere vertices for tree canopy
std::vector<float> generateSphereVertices(float radius, int sectors, int stacks)
{
    std::vector<float> vertices;

    for (int i = 0; i <= stacks; i++)
    {
        float stackAngle = 3.14159f / 2.0f - i * 3.14159f / stacks;
        float xy = radius * cos(stackAngle);
        float z = radius * sin(stackAngle);

        for (int j = 0; j <= sectors; j++)
        {
            float sectorAngle = j * 2.0f * 3.14159f / sectors;

            float x = xy * cos(sectorAngle);
            float y = xy * sin(sectorAngle);

            // Position
            vertices.push_back(x);
            vertices.push_back(z);
            vertices.push_back(y);

            // Normal
            vertices.push_back(x / radius);
            vertices.push_back(z / radius);
            vertices.push_back(y / radius);

            // Texture coords
            vertices.push_back((float)j / sectors);
            vertices.push_back((float)i / stacks);
        }
    }

    return vertices;
}

std::vector<unsigned int> generateSphereIndices(int sectors, int stacks)
{
    std::vector<unsigned int> indices;

    for (int i = 0; i < stacks; i++)
    {
        int k1 = i * (sectors + 1);
        int k2 = k1 + sectors + 1;

        for (int j = 0; j < sectors; j++, k1++, k2++)
        {
            if (i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if (i != (stacks - 1))
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    return indices;
}

// Camera variables
glm::vec3 cameraPos = glm::vec3(0.0f, 2.0f, 8.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float yaw = -90.0f;
float pitch = -15.0f;
float lastX = WIDTH / 2.0f;
float lastY = HEIGHT / 2.0f;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;
// Mouse callback
void mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;
    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    yaw += xoffset;
    pitch += yoffset;
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}
// Process input
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    float cameraSpeed = 5.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraUp;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraUp;
}
// Ground plane vertices
float groundVertices[] = {
    -20.0f, 0.0f, -20.0f, 0.0f, 0.0f,
    -20.0f, 0.0f, 20.0f, 10.0f, 0.0f,
    20.0f, 0.0f, 20.0f, 10.0f, 10.0f,
    20.0f, 0.0f, -20.0f, 0.0f, 10.0f};
unsigned int groundIndices[] = {
    0, 1, 2,
    2, 3, 0};
// Road plane vertices
float roadVertices[] = {
    -5.0f, 0.01f, -20.0f, 0.0f, 0.0f,
    -5.0f, 0.01f, 20.0f, 2.0f, 0.0f,
    5.0f, 0.01f, 20.0f, 2.0f, 2.0f,
    5.0f, 0.01f, -20.0f, 0.0f, 2.0f};
unsigned int roadIndices[] = {
    0, 1, 2,
    2, 3, 0};
// Cube vertices for buildings and car body
float cubeVertices[] = {
    // positions // normals // texture coords
    // Back face
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
    // Front face
    -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
    // Left face
    -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    // Right face
    0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    // Bottom face
    -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
    // Top face
    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
    -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f};
unsigned int cubeIndices[] = {
    0, 1, 2, 2, 3, 0,       // back
    4, 5, 6, 6, 7, 4,       // front
    8, 9, 10, 10, 11, 8,    // left
    12, 13, 14, 14, 15, 12, // right
    16, 17, 18, 18, 19, 16, // bottom
    20, 21, 22, 22, 23, 20  // top
};
// Sky box vertices
float skyboxVertices[] = {
    -1.0f, 1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f, 1.0f, -1.0f,
    -1.0f, 1.0f, -1.0f,
    -1.0f, -1.0f, 1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f, 1.0f, -1.0f,
    -1.0f, 1.0f, -1.0f,
    -1.0f, 1.0f, 1.0f,
    -1.0f, -1.0f, 1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f, 1.0f,
    -1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, -1.0f, 1.0f,
    -1.0f, -1.0f, 1.0f,
    -1.0f, 1.0f, -1.0f,
    1.0f, 1.0f, -1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    -1.0f, 1.0f, 1.0f,
    -1.0f, 1.0f, -1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f, 1.0f,
    1.0f, -1.0f, -1.0f,
    1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f, 1.0f,
    1.0f, -1.0f, 1.0f};
// Function to generate cylinder vertices for wheels (them center de ve caps)
std::vector<float> generateCylinderVertices(float radius, float height, int segments)
{
    std::vector<float> vertices;
    // Them center top
    vertices.push_back(0.0f);
    vertices.push_back(height / 2.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f); // normal x
    vertices.push_back(1.0f); // normal y (len tren)
    vertices.push_back(0.0f); // normal z
    vertices.push_back(0.5f); // tex u
    vertices.push_back(0.5f); // tex v
    // Them center bottom
    vertices.push_back(0.0f);
    vertices.push_back(-height / 2.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);  // normal x
    vertices.push_back(-1.0f); // normal y (xuong duoi)
    vertices.push_back(0.0f);  // normal z
    vertices.push_back(0.5f);  // tex u
    vertices.push_back(0.5f);  // tex v
    // Vong tron top va bottom
    for (int i = 0; i <= segments; i++)
    {
        float angle = (float)i / segments * 2.0f * 3.14159f;
        float x = cos(angle) * radius;
        float z = sin(angle) * radius;
        // Top circle
        vertices.push_back(x);
        vertices.push_back(height / 2.0f);
        vertices.push_back(z);
        vertices.push_back(x / radius);          // normal x
        vertices.push_back(0.0f);                // normal y
        vertices.push_back(z / radius);          // normal z
        vertices.push_back((float)i / segments); // tex u
        vertices.push_back(1.0f);                // tex v
        // Bottom circle
        vertices.push_back(x);
        vertices.push_back(-height / 2.0f);
        vertices.push_back(z);
        vertices.push_back(x / radius);          // normal x
        vertices.push_back(0.0f);                // normal y
        vertices.push_back(z / radius);          // normal z
        vertices.push_back((float)i / segments); // tex u
        vertices.push_back(0.0f);                // tex v
    }
    return vertices;
}
std::vector<unsigned int> generateCylinderIndices(int segments)
{
    std::vector<unsigned int> indices;
    int centerTop = 0;
    int centerBottom = 1;
    int baseIndex = 2; // Diem bat dau vong tron
    // Ve side (mantle)
    for (int i = 0; i < segments; i++)
    {
        int top1 = baseIndex + i * 2;
        int bottom1 = baseIndex + i * 2 + 1;
        int top2 = baseIndex + (i + 1) * 2;
        int bottom2 = baseIndex + (i + 1) * 2 + 1;
        // First triangle
        indices.push_back(top1);
        indices.push_back(bottom1);
        indices.push_back(top2);
        // Second triangle
        indices.push_back(top2);
        indices.push_back(bottom1);
        indices.push_back(bottom2);
    }
    // Ve top cap (triangle fan)
    for (int i = 0; i < segments; i++)
    {
        int top1 = baseIndex + i * 2;
        int top2 = baseIndex + (i + 1) * 2;
        indices.push_back(centerTop);
        indices.push_back(top1);
        indices.push_back(top2);
    }
    // Ve bottom cap (triangle fan, nguoc chieu de mat duoi)
    for (int i = 0; i < segments; i++)
    {
        int bottom1 = baseIndex + i * 2 + 1;
        int bottom2 = baseIndex + (i + 1) * 2 + 1;
        indices.push_back(centerBottom);
        indices.push_back(bottom2); // Nguoc lai de mat dung huong
        indices.push_back(bottom1);
    }
    return indices;
}
int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4); // MSAA
    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "3D City Scene - Improved Cars", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    gladLoadGL();
    glViewport(0, 0, WIDTH, HEIGHT);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    // Shaders
    Shader buildingShader("building.vert", "building.frag");
    Shader groundShader("ground.vert", "ground.frag");
    Shader roadShader("road.vert", "road.frag");
    Shader skyShader("sky.vert", "sky.frag");
    Shader carShader("building.vert", "car.frag");
    // Ground setup
    VAO groundVAO;
    groundVAO.Bind();
    VBO groundVBO(groundVertices, sizeof(groundVertices));
    EBO groundEBO(groundIndices, sizeof(groundIndices));
    groundVAO.LinkAttrib(groundVBO, 0, 3, GL_FLOAT, 5 * sizeof(float), (void *)0);
    groundVAO.LinkAttrib(groundVBO, 1, 2, GL_FLOAT, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    groundVAO.Unbind();
    // Road setup
    VAO roadVAO;
    roadVAO.Bind();
    VBO roadVBO(roadVertices, sizeof(roadVertices));
    EBO roadEBO(roadIndices, sizeof(roadIndices));
    roadVAO.LinkAttrib(roadVBO, 0, 3, GL_FLOAT, 5 * sizeof(float), (void *)0);
    roadVAO.LinkAttrib(roadVBO, 1, 2, GL_FLOAT, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    roadVAO.Unbind();
    // Cube VAO setup (for buildings and car body)
    VAO cubeVAO;
    cubeVAO.Bind();
    VBO cubeVBO(cubeVertices, sizeof(cubeVertices));
    EBO cubeEBO(cubeIndices, sizeof(cubeIndices));
    cubeVAO.LinkAttrib(cubeVBO, 0, 3, GL_FLOAT, 8 * sizeof(float), (void *)0);
    cubeVAO.LinkAttrib(cubeVBO, 1, 3, GL_FLOAT, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    cubeVAO.LinkAttrib(cubeVBO, 2, 2, GL_FLOAT, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    cubeVAO.Unbind();
    // Skybox setup
    VAO skyVAO;
    skyVAO.Bind();
    VBO skyVBO(skyboxVertices, sizeof(skyboxVertices));
    skyVAO.LinkAttrib(skyVBO, 0, 3, GL_FLOAT, 3 * sizeof(float), (void *)0);
    skyVAO.Unbind();
    // Wheel setup (cylinder)
    int wheelSegments = 24; // Tang segments de banh xe tron hon
    std::vector<float> wheelVertices = generateCylinderVertices(1.0f, 1.0f, wheelSegments);
    std::vector<unsigned int> wheelIndices = generateCylinderIndices(wheelSegments);
    VAO wheelVAO;
    wheelVAO.Bind();
    VBO wheelVBO(wheelVertices.data(), wheelVertices.size() * sizeof(float));
    EBO wheelEBO(wheelIndices.data(), wheelIndices.size() * sizeof(unsigned int));
    wheelVAO.LinkAttrib(wheelVBO, 0, 3, GL_FLOAT, 8 * sizeof(float), (void *)0);
    wheelVAO.LinkAttrib(wheelVBO, 1, 3, GL_FLOAT, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    wheelVAO.LinkAttrib(wheelVBO, 2, 2, GL_FLOAT, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    wheelVAO.Unbind();

    // Trunk cylinder setup (for tree trunks) - THÊM SAU WHEEL SETUP
    int trunkSegments = 16; // Ít segments hơn wheel vì thân cây không cần quá mịn
    std::vector<float> trunkVertices = generateCylinderVertices(1.0f, 1.0f, trunkSegments);
    std::vector<unsigned int> trunkIndices = generateCylinderIndices(trunkSegments);

    VAO trunkVAO;
    trunkVAO.Bind();
    VBO trunkVBO(trunkVertices.data(), trunkVertices.size() * sizeof(float));
    EBO trunkEBO(trunkIndices.data(), trunkIndices.size() * sizeof(unsigned int));
    trunkVAO.LinkAttrib(trunkVBO, 0, 3, GL_FLOAT, 8 * sizeof(float), (void *)0);
    trunkVAO.LinkAttrib(trunkVBO, 1, 3, GL_FLOAT, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    trunkVAO.LinkAttrib(trunkVBO, 2, 2, GL_FLOAT, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    trunkVAO.Unbind();

    // Sphere setup (for tree canopy)
    int sphereSectors = 20;
    int sphereStacks = 20;
    std::vector<float> sphereVertices = generateSphereVertices(1.0f, sphereSectors, sphereStacks);
    std::vector<unsigned int> sphereIndices = generateSphereIndices(sphereSectors, sphereStacks);

    VAO sphereVAO;
    sphereVAO.Bind();
    VBO sphereVBO(sphereVertices.data(), sphereVertices.size() * sizeof(float));
    EBO sphereEBO(sphereIndices.data(), sphereIndices.size() * sizeof(unsigned int));
    sphereVAO.LinkAttrib(sphereVBO, 0, 3, GL_FLOAT, 8 * sizeof(float), (void *)0);
    sphereVAO.LinkAttrib(sphereVBO, 1, 3, GL_FLOAT, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    sphereVAO.LinkAttrib(sphereVBO, 2, 2, GL_FLOAT, 8 * sizeof(float), (void *)(6 * sizeof(float)));
    sphereVAO.Unbind();

    // Textures
    Texture pavementTex("pavement.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
    Texture roadTex("road.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
    // THÊM 12 TEXTURES CHO BUILDINGS
    Texture buildingTextures[12] = {
        Texture("build1.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build2.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build3.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build4.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build5.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build6.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build7.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build8.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build9.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build10.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build11.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE),
        Texture("build12.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE)};
    // Building positions and properties
    // Building positions and properties - CẢI TIẾN
    glm::vec3 buildingPositions[] = {
        // Bên trái - sắp xếp đẹp hơn
        glm::vec3(-11.0f, 0.0f, -15.0f),
        glm::vec3(-13.0f, 0.0f, -8.0f),
        glm::vec3(-11.5f, 0.0f, -1.0f),
        glm::vec3(-12.5f, 0.0f, 6.0f),
        glm::vec3(-11.0f, 0.0f, 13.0f),

        // Bên phải
        glm::vec3(11.0f, 0.0f, -15.0f),
        glm::vec3(13.0f, 0.0f, -8.0f),
        glm::vec3(11.5f, 0.0f, -1.0f),
        glm::vec3(12.5f, 0.0f, 6.0f),
        glm::vec3(11.0f, 0.0f, 13.0f),

        // Xa hơn - tạo chiều sâu
        glm::vec3(-16.0f, 0.0f, 0.0f),
        glm::vec3(16.0f, 0.0f, 0.0f),
    };
    float buildingHeights[] = {
        6.0f, 9.0f, 5.5f, 10.5f, 7.5f, // Bên trái - cao, nhiều tầng
        6.5f, 8.0f, 12.0f, 6.0f, 9.5f, // Bên phải - ấn tượng hơn
        15.0f, 14.0f                   // Xa - tòa chọc trời
    };
    float buildingWidths[] = {
        2.5f, 3.2f, 2.2f, 3.5f, 2.8f, // Tỷ lệ thực tế hơn
        3.0f, 2.8f, 2.5f, 3.3f, 3.0f,
        4.0f, 4.0f // Tòa xa rộng, ấn tượng
    };
    glm::vec3 buildingColors[] = {
        glm::vec3(1.0f, 1.0f, 1.0f),    // Trắng - để texture hiện rõ
        glm::vec3(0.95f, 0.95f, 0.98f), // Gần trắng - xanh nhạt
        glm::vec3(0.98f, 0.95f, 0.92f), // Kem
        glm::vec3(0.92f, 0.92f, 0.95f), // Xám xanh
        glm::vec3(1.0f, 0.98f, 0.95f),  // Trắng ấm
        glm::vec3(0.95f, 0.98f, 1.0f),  // Trắng lạnh
        glm::vec3(0.98f, 0.96f, 0.94f), // Be nhạt
        glm::vec3(0.96f, 0.96f, 0.96f), // Xám nhạt
        glm::vec3(1.0f, 0.97f, 0.93f),  // Vàng nhạt
        glm::vec3(0.94f, 0.97f, 0.98f), // Xanh nhạt
        glm::vec3(0.97f, 0.97f, 0.97f), // Xám sáng
        glm::vec3(0.95f, 0.95f, 1.0f),  // Trắng xanh
    };
    // Initialize cars
    initCars();
    initProceduralTrees(); // THÊM DÒNG NÀY
    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(window);
        glClearColor(0.5f, 0.81f, 0.92f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // Matrices
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        // Draw skybox
        glDepthFunc(GL_LEQUAL);
        skyShader.Activate();
        glm::mat4 skyView = glm::mat4(glm::mat3(view));
        glUniformMatrix4fv(glGetUniformLocation(skyShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(skyView));
        glUniformMatrix4fv(glGetUniformLocation(skyShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniform1f(glGetUniformLocation(skyShader.ID, "uTime"), currentFrame);
        skyVAO.Bind();
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glDepthFunc(GL_LESS);
        // Draw ground
        groundShader.Activate();
        glUniformMatrix4fv(glGetUniformLocation(groundShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(groundShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glm::mat4 groundModel = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(groundShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(groundModel));
        pavementTex.Bind();
        pavementTex.texUnit(groundShader, "tex0", 0);
        groundVAO.Bind();
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        // Draw road
        roadShader.Activate();
        glUniformMatrix4fv(glGetUniformLocation(roadShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(roadShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glm::mat4 roadModel = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(roadShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(roadModel));
        glUniform1f(glGetUniformLocation(roadShader.ID, "uTime"), currentFrame);
        roadTex.Bind();
        roadTex.texUnit(roadShader, "tex0", 0);
        roadVAO.Bind();
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        // Draw buildings
        // Draw buildings
        // Draw buildings
        buildingShader.Activate();
        glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniform3f(glGetUniformLocation(buildingShader.ID, "lightPos"), 10.0f, 15.0f, 10.0f);
        glUniform3f(glGetUniformLocation(buildingShader.ID, "viewPos"), cameraPos.x, cameraPos.y, cameraPos.z);

        cubeVAO.Bind();
        for (int i = 0; i < 12; i++)
        {
            // === 1. TẦNG MÓNG (BASE) - Tầng đất màu tối hơn ===
            float baseHeight = 0.3f;
            glm::mat4 baseModel = glm::mat4(1.0f);
            baseModel = glm::translate(baseModel, buildingPositions[i]);
            baseModel = glm::translate(baseModel, glm::vec3(0.0f, baseHeight / 2.0f, 0.0f));
            baseModel = glm::scale(baseModel, glm::vec3(buildingWidths[i] * 1.05f, baseHeight, buildingWidths[i] * 1.05f));

            glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(baseModel));
            glm::vec3 baseColor = buildingColors[i] * 0.6f; // Tối hơn
            glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                        baseColor.x, baseColor.y, baseColor.z);
            glUniform2f(glGetUniformLocation(buildingShader.ID, "uvScale"), 1.0f, 1.0f);

            buildingTextures[i].Bind();
            buildingTextures[i].texUnit(buildingShader, "tex0", 0);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

            // === 2. THÂN TÒA NHÀ CHÍNH ===
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, buildingPositions[i]);
            model = glm::translate(model, glm::vec3(0.0f, baseHeight + buildingHeights[i] / 2.0f, 0.0f));
            model = glm::scale(model, glm::vec3(buildingWidths[i], buildingHeights[i], buildingWidths[i]));

            glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                        buildingColors[i].x, buildingColors[i].y, buildingColors[i].z);

            // Scale UV theo kích thước thực tế
            glUniform2f(glGetUniformLocation(buildingShader.ID, "uvScale"),
                        buildingWidths[i], buildingHeights[i]);

            buildingTextures[i].Bind();
            buildingTextures[i].texUnit(buildingShader, "tex0", 0);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

            // === 3. CORNICES/PHÀO CHỈ Ở ĐỈNH ===
            float corniceHeight = 0.15f;
            glm::mat4 corniceModel = glm::mat4(1.0f);
            corniceModel = glm::translate(corniceModel, buildingPositions[i]);
            corniceModel = glm::translate(corniceModel, glm::vec3(0.0f, baseHeight + buildingHeights[i] + corniceHeight / 2.0f, 0.0f));
            corniceModel = glm::scale(corniceModel, glm::vec3(buildingWidths[i] * 1.08f, corniceHeight, buildingWidths[i] * 1.08f));

            glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(corniceModel));
            glm::vec3 corniceColor = buildingColors[i] * 0.85f;
            glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                        corniceColor.x, corniceColor.y, corniceColor.z);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

            // === 4. BAN CÔNG (BALCONIES) - Realistic và có lan can ===
            if (buildingHeights[i] > 5.5f)
            {
                int numBalconies = (int)(buildingHeights[i] / 2.0f); // Mỗi 2m có 1 ban công
                for (int b = 1; b <= numBalconies; b++)
                {
                    float balconyY = baseHeight + b * (buildingHeights[i] / (numBalconies + 1));

                    // Sàn ban công
                    glm::mat4 balconyModel = glm::mat4(1.0f);
                    balconyModel = glm::translate(balconyModel, buildingPositions[i]);
                    balconyModel = glm::translate(balconyModel, glm::vec3(0.0f, balconyY, buildingWidths[i] / 2.0f + 0.12f));
                    balconyModel = glm::scale(balconyModel, glm::vec3(buildingWidths[i] * 0.7f, 0.05f, 0.25f));

                    glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(balconyModel));
                    glm::vec3 balconyColor = buildingColors[i] * 0.7f;
                    glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                                balconyColor.x, balconyColor.y, balconyColor.z);
                    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

                    // Lan can ban công (railing)
                    glm::mat4 railingModel = glm::mat4(1.0f);
                    railingModel = glm::translate(railingModel, buildingPositions[i]);
                    railingModel = glm::translate(railingModel, glm::vec3(0.0f, balconyY + 0.4f, buildingWidths[i] / 2.0f + 0.24f));
                    railingModel = glm::scale(railingModel, glm::vec3(buildingWidths[i] * 0.7f, 0.8f, 0.03f));

                    glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(railingModel));
                    glm::vec3 railColor = buildingColors[i] * 0.5f;
                    glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                                railColor.x, railColor.y, railColor.z);
                    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
                }
            }

            // === 5. KHUNG CỬA SỔ / WINDOW FRAMES (thêm depth) ===
            // Chỉ cho tòa nhà gần (để tối ưu performance)
            if (i < 10 && buildingHeights[i] > 4.0f)
            {
                int numFloors = (int)(buildingHeights[i] / 1.5f);
                for (int floor = 0; floor < numFloors; floor++)
                {
                    float windowY = baseHeight + 0.6f + floor * 1.5f;

                    // Frame cửa sổ trước (4 cột dọc)
                    for (int col = -1; col <= 1; col += 2)
                    {
                        glm::mat4 frameModel = glm::mat4(1.0f);
                        frameModel = glm::translate(frameModel, buildingPositions[i]);
                        frameModel = glm::translate(frameModel, glm::vec3(col * buildingWidths[i] * 0.25f, windowY, buildingWidths[i] / 2.0f + 0.01f));
                        frameModel = glm::scale(frameModel, glm::vec3(0.15f, 0.8f, 0.02f));

                        glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(frameModel));
                        glm::vec3 frameColor = buildingColors[i] * 0.4f;
                        glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                                    frameColor.x, frameColor.y, frameColor.z);
                        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
                    }
                }
            }

            // VẼ MÁI NHÀ (hình chóp tứ giác phẳng)
            glm::mat4 roofModel = glm::mat4(1.0f);
            float roofHeight = 0.4f;    // Chiều cao mái
            float roofOverhang = 1.15f; // Mái nhô ra 15%
            roofModel = glm::translate(roofModel, buildingPositions[i]);
            roofModel = glm::translate(roofModel, glm::vec3(0.0f, buildingHeights[i] + roofHeight / 2.0f, 0.0f));
            roofModel = glm::scale(roofModel, glm::vec3(buildingWidths[i] * roofOverhang, roofHeight, buildingWidths[i] * roofOverhang));

            glUniformMatrix4fv(glGetUniformLocation(buildingShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(roofModel));

            // Màu mái - tối hơn thân nhà
            glm::vec3 roofColor = buildingColors[i] * 0.7f; // Tối hơn 30%
            glUniform3f(glGetUniformLocation(buildingShader.ID, "buildingColor"),
                        roofColor.x, roofColor.y, roofColor.z);

            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        }
        // Draw trees - THÊM ĐOẠN NÀY
        drawProceduralTrees(carShader, trunkVAO, sphereVAO,
                            trunkIndices.size(), sphereIndices.size(),
                            projection, view, cameraPos);
        // Draw cars
        updateAndDrawCars(deltaTime, carShader, cubeVAO, wheelVAO, wheelIndices.size(), projection, view, cameraPos);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // Cleanup
    groundVAO.Delete();
    groundVBO.Delete();
    groundEBO.Delete();
    roadVAO.Delete();
    roadVBO.Delete();
    roadEBO.Delete();
    cubeVAO.Delete();
    cubeVBO.Delete();
    cubeEBO.Delete();
    skyVAO.Delete();
    skyVBO.Delete();
    wheelVAO.Delete();
    wheelVBO.Delete();
    wheelEBO.Delete();
    buildingShader.Delete();
    groundShader.Delete();
    roadShader.Delete();
    skyShader.Delete();
    trunkVAO.Delete();
    trunkVBO.Delete();
    trunkEBO.Delete();
    sphereVAO.Delete();
    sphereVBO.Delete();
    sphereEBO.Delete();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}