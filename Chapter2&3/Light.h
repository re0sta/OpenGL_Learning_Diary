#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
class Light
{
public:
	glm::vec3 lightPos;
	glm::vec3 lightColor;
	float k1=1;
	float k2=0.09f;
	float k3=0.032f;
	Light(glm::vec3 pos, glm::vec3 color);
};

