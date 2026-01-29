#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>

#include"shaderClass.h"
#include"VAO.h"
#include"VBO.h"
#include"EBO.h"
#include<stb/stb_image.h>

#include"Texture.h"

const int WIDTH = 1000;
const int HEIGHT = 800;



// Vertices coordinates
float vertices[] = {
	// Phần 1 (đỏ) y: -1 → -0.5
	-1.0f, -1.0f, 0.0f, 0.0f,
	 1.0f, -1.0f, 1.0f, 0.0f,
	 1.0f, -0.5f, 1.0f, 1.0f,
	-1.0f, -0.5f, 0.0f, 1.0f,

	// Phần 2 (texture pop_cat)
	-1.0f, -0.5f, 0.0f, 0.0f,
	 1.0f, -0.5f, 1.0f, 0.0f,
	 1.0f,  0.0f, 1.0f, 1.0f,
	-1.0f,  0.0f, 0.0f, 1.0f,

	// Phần 3
	-1.0f,  0.0f, 0.0f, 0.0f,
	 1.0f,  0.0f, 1.0f, 0.0f,
	 1.0f,  0.5f, 1.0f, 1.0f,
	-1.0f,  0.5f, 0.0f, 1.0f,

	// Phần 4
	-1.0f,  0.5f, 0.0f, 0.0f,
	 1.0f,  0.5f, 1.0f, 0.0f,
	 1.0f,  1.0f, 1.0f, 1.0f,
	-1.0f,  1.0f, 0.0f, 1.0f,
};

int main()
{
	// Initialize GLFW
	glfwInit();

	// Tell GLFW what version of OpenGL we are using 
	// In this case we are using OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Quang", NULL, NULL);
	// Error check if the window fails to create
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	// Introduce the window into the current context
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	gladLoadGL();
	glViewport(0, 0, WIDTH, HEIGHT);



	// Generates Shader object using shaders defualt.vert and default.frag
	Shader shaderProgram("default.vert", "default.frag");



	// Generates Vertex Array Object and binds it
	VAO VAO1;
	VAO1.Bind();

	// Generates Vertex Buffer Object and links it to vertices
	VBO VBO1(vertices, sizeof(vertices));
	// Generates Element Buffer Object and links it to indices
	/*EBO EBO1(indices, sizeof(indices));*/

	// Links VBO attributes such as coordinates and colors to VAO
	VAO1.LinkAttrib(VBO1, 0, 2, GL_FLOAT, 4 * sizeof(float), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 2, GL_FLOAT, 4 * sizeof(float), (void*)(2 * sizeof(float)));
	
	VAO1.Unbind();
	VBO1.Unbind();

	Texture grass("grass.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
	grass.texUnit(shaderProgram, "tex0", 0);

	// Gets ID of uniform called "scale"
	GLuint uniID = glGetUniformLocation(shaderProgram.ID, "uColor");
	GLuint uniMode = glGetUniformLocation(shaderProgram.ID, "uMode");
	GLuint uniSunPos = glGetUniformLocation(shaderProgram.ID, "uSunPos");
	GLuint uniSunRadius = glGetUniformLocation(shaderProgram.ID, "uSunRadius");
	GLuint uniSunDir = glGetUniformLocation(shaderProgram.ID, "uSunDir");
	GLuint uniTime = glGetUniformLocation(shaderProgram.ID, "uTime");
	// Main while loop
	while (!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT);
		shaderProgram.Activate();
		VAO1.Bind();
		// Vẽ 4 phần với 4 màu khác nhau
		glUniform1i(uniMode, 2);
		glUniform3f(uniID, 1.0f, 0.0f, 0.0f);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

		glUniform1i(uniMode, 4);
		glUniform3f(uniID, 0.0f, 1.0f, 0.0f);
		grass.Bind();
		glDrawArrays(GL_TRIANGLE_FAN, 4, 4);

		glUniform1i(uniMode, 3);
		/*glUniform3f(uniID, 0.0f, 0.0f, 1.0f);*/
		glDrawArrays(GL_TRIANGLE_FAN, 8, 4);

		glUniform1i(uniMode, 1);
		float time = glfwGetTime();
		glUniform1f(uniTime, time);
		/*glUniform3f(uniID, 1.0f, 1.0f, 0.0f);*/
		float sunX = 0.6f;
		float sunY = 0.75f;
		glUniform2f(uniSunPos, 0.6f, 0.75f);
		glUniform1f(uniSunRadius, 0.12f);
		float len = sqrt(sunX * sunX + sunY * sunY);
		glUniform2f(uniSunDir, -sunX / len, -sunY / len);
		glDrawArrays(GL_TRIANGLE_FAN, 12, 4);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}



	// Delete all the objects we've created
	VAO1.Delete();
	VBO1.Delete();
	/*EBO1.Delete();*/
	shaderProgram.Delete();
	// Delete window before ending the program
	glfwDestroyWindow(window);
	// Terminate GLFW before ending the program
	glfwTerminate();
	return 0;
}