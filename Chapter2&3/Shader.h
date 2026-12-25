#pragma once
#define GLEW_STATIC	
#include <iostream>
#include<fstream>
#include<sstream>
#include<GL/glew.h>
#include<GLFW/glfw3.h>
class Shader
{public:
	Shader(const char* vertexPath, const char* fragmentPath);
	void setVec3(const std::string& name, float x, float y, float z)const;
	void setFloat(const std::string& name, float x)const;
	void setInt(const std::string& name, int x)const;
	void checkCompileErrors(unsigned int ID, std::string type);
	void use();
	std::string vertexString;
	std::string fragmentString;
	const char* vertexSource = nullptr;
	const char* fragmentSource = nullptr;
	unsigned int ID=0;//shader_program ID
};

