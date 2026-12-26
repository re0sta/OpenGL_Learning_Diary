#include "Shader.h"
Shader::Shader(const char* vertexPath, const char* fragmentPath) {
	std::ifstream vertexFile;
	std::ifstream fragmentFile;
	

	vertexFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fragmentFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);


	try
	{
		vertexFile.open(vertexPath);
		fragmentFile.open(fragmentPath);

		if (!vertexFile.is_open()||!fragmentFile.is_open())
			throw std::exception("Fail to open file");

		std::stringstream vShaderStream, fShaderStream;
		vShaderStream << vertexFile.rdbuf();
		fShaderStream <<fragmentFile.rdbuf();

		vertexString = vShaderStream.str();
		fragmentString = fShaderStream.str();

		vertexSource = vertexString.c_str();
		fragmentSource = fragmentString.c_str();

		unsigned int vertex, fragment;
		vertex = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertex, 1, &vertexSource, NULL);
		glCompileShader(vertex);
		checkCompileErrors(vertex, "SHADER");

		fragment = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragment, 1, &fragmentSource, NULL);
		glCompileShader(fragment);
		checkCompileErrors(fragment, "SHADER");


		ID = glCreateProgram();
		glAttachShader(ID, vertex);
		glAttachShader(ID, fragment);
		glLinkProgram(ID);
		checkCompileErrors(ID, "PROGRAM");

		glDeleteShader(vertex);
		glDeleteShader(fragment);
	}
	catch (const std::exception&x)
	{
		std::cout << x.what() << std::endl;
	}

}
void Shader::use() {
	glUseProgram(ID);
}
void Shader::checkCompileErrors(unsigned int ID, std::string type) {
	int success;
	char inforLog[512];
	if (type == "PROGRAM") {
		glGetProgramiv(ID, GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(ID, 512, NULL, inforLog);
			std::cout << "link error: " << inforLog << std::endl;
		}
	}
	if (type == "SHADER") {
		glGetShaderiv(ID, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(ID, 512, NULL, inforLog);
			std::cout << "compile error: " << inforLog << std::endl;
		}
	}
}
void Shader::setVec3(const std::string& name, float x, float y, float z) const{
	glUniform3f(glGetUniformLocation(this->ID, name.c_str()), x, y, z);
}
void Shader::setFloat(const std::string& name, float x) const {
	glUniform1f(glGetUniformLocation(this->ID, name.c_str()), x);
}
void Shader::setInt(const std::string& name, int x)const {
	glUniform1i(glGetUniformLocation(this->ID, name.c_str()), x);
}

void Shader::setMatrix4(const std::string& name, glm::mat4& mat4)
{
	glUniformMatrix4fv(glGetUniformLocation(this->ID, name.c_str()),1,GL_FALSE,glm::value_ptr(mat4));
}

