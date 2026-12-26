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
#include"Light.h"
#include"Model.h"
#pragma region definition
unsigned int load_Texture(const char* path,GLenum format,int Channel) {
	//创建一个纹理对象，将其绑定到相应的纹理单元并且载入数据
	unsigned int texBuffer;
	glGenTextures(1, &texBuffer);

	//绑定
	glActiveTexture(GL_TEXTURE0+Channel);
	glBindTexture(GL_TEXTURE_2D, texBuffer);


	int width, height, nrChannels;
	unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		//设置纹理环绕和过滤方式
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	else std::cout << "failed to load texture" << std::endl;
	stbi_image_free(data);
	return texBuffer;
}
#pragma endregion

#pragma region Init_Camera_and_Light
Camera* myCamera = new Camera(glm::vec3(0, 0, 3), 0, 90, glm::vec3(0, 1, 0));
Light* light1 = new Light(glm::vec3(5, 5, 3), glm::vec3(1,1, 1));
glm::vec3 ambinetColor;

#pragma endregion

#pragma region VertexData
float vertices[] = {
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,

		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,

		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,

		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
		 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,

		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  1.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  0.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,

		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  0.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f
};
glm::vec3 cubePositions[] = {
glm::vec3(10.0f,  10.0f,  -10.0f),
glm::vec3(2.0f,  5.0f, -15.0f),
glm::vec3(-1.5f, -2.2f, -2.5f),
glm::vec3(-3.8f, -2.0f, -12.3f),
glm::vec3(2.4f, -0.4f, -3.5f),
glm::vec3(-1.7f,  3.0f, -7.5f),
glm::vec3(1.3f, -2.0f, -2.5f),
glm::vec3(1.5f,  2.0f, -2.5f),
glm::vec3(1.5f,  0.2f, -1.5f),
glm::vec3(-1.3f,  1.0f, -1.5f)
};
unsigned int indices[] = { 0,1,2,0,2,3 };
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
	stbi_set_flip_vertically_on_load(true);

	//背面剔除
	//glEnable(GL_CULL_FACE);
	//glCullFace(GL_BACK);



	//深度测试
	glEnable(GL_DEPTH_TEST);
#pragma endregion

#pragma region Init_Shader
	Shader* myshader = new Shader("vertexSource.vert", "fragmentSource.frag");

#pragma endregion

#pragma region Init_Bind_Stuff_VAO_VBO_EBO
	unsigned int VAO;
	glGenVertexArrays(1, &VAO);//将VAO和VERTEX_ARRAY绑定
	glBindVertexArray(VAO);//将此VAO设置为context_VAO

	unsigned int VBO;
	glGenBuffers(1, &VBO);//将VBO和ARRAY_BUFFER绑定
	glBindBuffer(GL_ARRAY_BUFFER, VBO);//将此VBO设置为context_VBO
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);//存放数据

	unsigned int EBO;
	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
#pragma endregion

#pragma region Init_Texture
	unsigned int texBuffer1, texBuffer2;
	texBuffer1 = load_Texture("carter.png", GL_RGB, 0);
	texBuffer2 = load_Texture("metal.png", GL_RGB, 3);
	myshader->use();//将着色器中的变量对应到相应的纹理单元
	glUniform1i(glGetUniformLocation(myshader->ID, "material.diffuse"), 0);
	glUniform1i(glGetUniformLocation(myshader->ID, "material.specular"), 3);

#pragma endregion

#pragma region Init_Transform
	//MVP变换
	glm::mat4 modelMat, viewMat, projMat;
	modelMat = glm::mat4(1.0f);
	//modelMat = glm::rotate(modelMat, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f));

	projMat = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
	myshader->setMatrix4("modelMat", modelMat);
	myshader->setMatrix4("projMat", projMat);

#pragma endregion

#pragma region Atrribute_Pointer;

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(0 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(3);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
#pragma endregion

	Model* mymodel = new Model("E:/code/opengl/OpenGLexercise01/models/winter_scene/low_poly_winter_scene.glb.obj");

#pragma region Set_Uniform
	myshader->setFloat("material.shininess", 16.0f);
	//平行光
	myshader->setVec3("dirLight.direction", -0.6f, -1.8f, -0.3f);
	myshader->setVec3("dirLight.ambient", 0.3f, 0.3f, 0.3f);
	myshader->setVec3("dirLight.diffuse", 0.5f, 0.5f, 0.5f);
	myshader->setVec3("dirLight.specular", 0.5f, 0.5f, 0.5f);
	//点光
	myshader->setVec3("pointLight.position", light1->lightPos.x, light1->lightPos.y, light1->lightPos.z);
	myshader->setVec3("pointLight.ambient",  0.3f, 0.3f, 0.3f);
	myshader->setVec3("pointLight.diffuse",  0.3f, 0.4f, 0.3f);
	myshader->setVec3("pointLight.specular", 0.6f, 0.6f, 0.6f);
	//聚光（手电筒）
	myshader->setFloat("spotLight.cutOff", glm::cos(glm::radians(15.0f)));
	myshader->setVec3("spotLight.ambient", 0.3f, 0.3f, 0.3f);
	myshader->setVec3("spotLight.diffuse", 0.3f, 0.4f, 0.3f);
	myshader->setVec3("spotLight.specular", 0.6f, 0.6f, 0.6f);
	myshader->setFloat("spotLight.outerCutOff", glm::cos(glm::radians(20.0f)));

#pragma endregion

	//描边设置
	
	glm::vec3 scale(1.02f, 1.02f, 1.02f);
	modelMat = glm::scale(modelMat, scale);
	Shader* singleColorShader = new Shader("vertexSource.vert", "singleColor.frag");
	singleColorShader->use();
	singleColorShader->setMatrix4("modelMat", modelMat);
	singleColorShader->setMatrix4("projMat", projMat);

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