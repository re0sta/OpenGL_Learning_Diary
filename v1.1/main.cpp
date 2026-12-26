#define GLEW_STATIC	
#include<iostream>
#include<GL/glew.h>
#include<GLFW/glfw3.h>
#include"Shader.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include"Camera.h"
#include"Model.h"

#pragma region Init_Camera_and_Light
Camera* myCamera = new Camera(glm::vec3(0, 0, 3), 0, 90, glm::vec3(0, 1, 0));
glm::vec3 ambinetColor;
#pragma endregion

#pragma region Input_Process
float lastx, lasty;
bool firstmouse = true;
bool altpress;
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	if (altpress)
		return;
	if (firstmouse) {
		lastx = xpos;
		lasty = ypos;
		firstmouse = false;
	}
	float xoffset = xpos - lastx;
	float yoffset = ypos - lasty;
	//std::cout << ypos << std::endl;
	myCamera->cameraVectorUpdate(xoffset, yoffset);
	lastx = xpos;
	lasty = ypos;
};
void inputProcess(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS)
	{
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
		firstmouse = true;
		altpress = true;
	}
	else {
		altpress = false;
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	}
	glfwSetCursorPosCallback(window, mouse_callback);
	
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		myCamera->displacement = 1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		myCamera->displacement = -1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		myCamera->displacementR = -1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		myCamera->displacementR = 1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
		myCamera->displacementU = 1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
		myCamera->displacementU = -1.0f;
	}
	myCamera->cameraPosUpdata();
}
#pragma endregion

int main() {

#pragma region Init_Window
	glfwInit();
	//版本
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	//create a window
	GLFWwindow* window = glfwCreateWindow(1600, 900, "my window", nullptr, nullptr);
	if (!window) {
		std::cout << "fail to create" << std::endl;
		glfwTerminate();
		return -1;
	}


	glfwMakeContextCurrent(window);

	//init a window
	glewExperimental = true;
	if (glewInit() != GLEW_OK) {
		glfwTerminate();
		std::cout << "fail to init" << std::endl;
		return -1;
	}

	glViewport(0, 0, 1600, 900);//规定渲染区域


#pragma endregion

#pragma region Global_Settings
	//设置v轴反转
	//stbi_set_flip_vertically_on_load(true);

	//背面剔除
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);



	//深度测试
	glEnable(GL_DEPTH_TEST);
#pragma endregion

#pragma region Init_Shader_and_Model
	Shader* myshader = new Shader("vertexSource.vert", "Blinn_Phong_Shader.frag");
	Shader* singleColorShader = new Shader("vertexSource.vert", "singleColor.frag");

	Model* mymodel = new Model("E:/code/opengl/OpenGLexercise01/models/winter_scene/low_poly_winter_scene.glb.obj");
#pragma endregion

#pragma region Init_Transform
	//MVP变换
	glm::mat4 modelMat, viewMat, projMat;
	modelMat = glm::mat4(1.0f);
	//modelMat = glm::rotate(modelMat, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	viewMat = myCamera->getViewMatrix();
	projMat = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

#pragma endregion

#pragma region Set_Uniform
	myshader->use();
	myshader->setMatrix4("modelMat", modelMat);
	myshader->setMatrix4("projMat", projMat);
	myshader->setFloat("material.shininess", 16.0f);
	//平行光
	myshader->setVec3("dirLight.direction", -0.6f, -1.8f, -0.3f);
	myshader->setVec3("dirLight.ambient", 0.3f, 0.3f, 0.3f);
	myshader->setVec3("dirLight.diffuse", 0.5f, 0.5f, 0.5f);
	myshader->setVec3("dirLight.specular", 0.5f, 0.5f, 0.5f);
	//点光
	myshader->setVec3("pointLight.position", 0.5f,0.5f,3);
	myshader->setVec3("pointLight.ambient",  0.3f, 0.3f, 0.3f);
	myshader->setVec3("pointLight.diffuse",  0.3f, 0.4f, 0.3f);
	myshader->setVec3("pointLight.specular", 0.6f, 0.6f, 0.6f);
	//聚光（手电筒）
	myshader->setFloat("spotLight.cutOff", glm::cos(glm::radians(15.0f)));
	myshader->setVec3("spotLight.ambient", 0.3f, 0.3f, 0.3f);
	myshader->setVec3("spotLight.diffuse", 0.3f, 0.4f, 0.3f);
	myshader->setVec3("spotLight.specular", 0.6f, 0.6f, 0.6f);
	myshader->setFloat("spotLight.outerCutOff", glm::cos(glm::radians(20.0f)));

	//描边设置
	glm::vec3 scale(1.01f, 1.01f, 1.01f);
	modelMat = glm::scale(modelMat, scale);
	singleColorShader->use();
	singleColorShader->setMatrix4("modelMat", modelMat);
	singleColorShader->setMatrix4("projMat", projMat);

#pragma endregion

#pragma region render_Loop
	while (!glfwWindowShouldClose(window)) {
		//处理input
		inputProcess(window);

		//渲染部分
		glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		glEnable(GL_STENCIL_TEST);
		glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
		glStencilFunc(GL_ALWAYS, 1, 0xFF);
		glStencilMask(0xFF);

		myshader->use();
		viewMat = myCamera->getViewMatrix();

		myshader->setMatrix4("viewMat", viewMat);
		myshader->setVec3("viewPos", myCamera->Pos.x, myCamera->Pos.y, myCamera->Pos.z);
		myshader->setVec3("spotLight.position", myCamera->Pos.x, myCamera->Pos.y, myCamera->Pos.z);
		myshader->setVec3("spotLight.direction", myCamera->Forward.x, myCamera->Forward.y, myCamera->Forward.z);
		mymodel->Draw(*myshader);

		//描边

		glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
		glStencilMask(0x00);
		glDisable(GL_DEPTH_TEST);
		singleColorShader->use();
		singleColorShader->setMatrix4("viewMat", viewMat);
		mymodel->Draw(*singleColorShader);
		glEnable(GL_DEPTH_TEST);
		glStencilMask(0xFF);

		//swapbuffer并且检测鼠标
		glfwSwapBuffers(window);
		glfwPollEvents();

	}
	glfwTerminate();
	return 0;
#pragma endregion
}