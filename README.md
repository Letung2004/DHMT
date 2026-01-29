# 🌆 3D City Scene with OpenGL

Dự án mô phỏng thành phố 3D sử dụng OpenGL với các tính năng realistic và animation.

## ✨ Tính năng

### 🏢 Tòa nhà

- **Kiến trúc chi tiết**: Tầng móng, thân nhà, cornices, ban công có lan can, frame cửa sổ 3D
- **12 tòa nhà** với texture riêng biệt (6-15 tầng)
- **Ánh sáng realistic**: Ambient Occlusion, Diffuse, Specular, Sky light, Rim light
- **Gamma correction** cho màu sắc tự nhiên
- **Texture mapping** chuẩn với cửa sổ thẳng hàng

### 🌳 Cây cối

- **20 cây** với L-System procedural generation
- **Hiệu ứng gió**: Animation real-time, mỗi cây có pha riêng
- **3 hình dạng tán lá**: Cầu, ellipsoid cao, ellipsoid rộng
- **Màu sắc gradient**: Thân tối → sáng, lá có nhiều tầng màu
- **3-4 cấp phân nhánh** với góc 35-45° tự nhiên

### 🚗 Xe ô tô

- **6 xe** di chuyển 2 làn đường
- **Chi tiết**: Thân xe, nóc, cửa sổ, 4 bánh xe với mâm
- **Màu sắc ngẫu nhiên** cho mỗi xe
- **Rotation bánh xe** theo tốc độ

### 🛣️ Môi trường

- **Đường**: Texture asphalt với animation vạch kẻ
- **Vỉa hè**: Texture pavement
- **Skybox**: Gradient màu trời động

## 🎮 Điều khiển

- **W/A/S/D**: Di chuyển camera
- **Chuột**: Xoay góc nhìn
- **ESC**: Thoát

## 🛠️ Cài đặt

### Yêu cầu

- Windows 10/11
- MinGW-w64 (g++ compiler)
- OpenGL 3.3+

### Biên dịch

```bash
g++ -o main3d.exe main3d.cpp glad.c shaderClass.cpp VAO.cpp VBO.cpp EBO.cpp Texture.cpp stb.cpp -I./include -L./lib -lglfw3dll -lopengl32 -lgdi32 -std=c++17
```

### Chạy

```bash
./main3d.exe
```

## 📁 Cấu trúc project

```
DHMT/
├── main3d.cpp          # Code chính
├── shaderClass.cpp/h   # Quản lý shader
├── VAO.cpp/h           # Vertex Array Object
├── VBO.cpp/h           # Vertex Buffer Object
├── EBO.cpp/h           # Element Buffer Object
├── Texture.cpp/h       # Quản lý texture
├── glad.c              # OpenGL loader
├── stb.cpp             # STB image loader
├── *.vert              # Vertex shaders
├── *.frag              # Fragment shaders
├── *.jpg               # Texture files
├── include/            # Header files (GLFW, GLM, glad)
└── lib/                # Libraries (GLFW)
```

## 🎨 Công nghệ sử dụng

- **OpenGL 3.3** - Rendering pipeline
- **GLFW** - Window & input management
- **GLM** - Mathematics library
- **GLAD** - OpenGL function loader
- **STB Image** - Texture loading
- **GLSL** - Shader language

## 📸 Screenshots

_(Thêm screenshots vào đây)_

## 🚀 Tính năng nổi bật

1. **Realistic Lighting**: Phong shading với ambient occlusion
2. **Procedural Generation**: Cây sinh động theo thuật toán L-System
3. **Real-time Animation**: Gió, xe chạy, vạch đường
4. **High Detail**: Frame cửa sổ 3D, ban công có lan can
5. **Optimized**: Sử dụng VAO/VBO hiệu quả

## 📝 License

Educational project - Free to use and modify

## 👤 Tác giả

DHMT Project - 3D Graphics with OpenGL

---

**Phát triển với** ❤️ **và OpenGL**
