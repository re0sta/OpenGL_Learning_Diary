	#version 330 core	
		out vec4 FragColor;				
		in vec3 FragPos;
		in vec3 Normal;
		in vec2 uv;
		uniform vec3 viewPos;
struct Material{
	sampler2D texture_diffuse1;
	sampler2D texture_specular1;
	float shininess;
};
uniform Material material;


struct DirLight{
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	};
	uniform DirLight dirLight;
vec3 CalcDirLight(DirLight dirLight,vec3 normal,vec3 viewDir){

vec3 albedo=texture(material.texture_diffuse1,uv).rgb;
vec3 specmask=texture(material.texture_specular1,uv).rgb;

		vec3 diffuse=max(0,dot(normalize(normal),-normalize(dirLight.direction)))*dirLight.diffuse*albedo;

		vec3 ambient=0.1*dirLight.ambient*albedo;

        vec3 halfDir=normalize(normalize(viewDir)+normalize(dirLight.direction));
		vec3 specular=dirLight.specular*specmask*pow(max(0,dot(halfDir,normalize(normal))),material.shininess);

		return (ambient+diffuse+specular);}
struct PointLight{
	vec3 position;
	
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	};
	uniform PointLight pointLight;
vec3 CalcPointLight(PointLight pointLight,vec3 normal,vec3 viewDir){

vec3 albedo=texture(material.texture_diffuse1,uv).rgb;
vec3 specmask=texture(material.texture_specular1,uv).rgb;

		float attenuation=1.0f/(1+0.09*length(pointLight.position-FragPos)+0.032*pow(length(pointLight.position-FragPos),2));

		vec3 lightDir=normalize(pointLight.position-FragPos);
		vec3 reflectDir=reflect(-lightDir,normalize(normal));

		vec3 diffuse=max(0,dot(normalize(normal),lightDir))*pointLight.diffuse*albedo;

		vec3 ambient=0.1*pointLight.ambient*albedo;

		 vec3 halfDir=normalize(normalize(viewDir)+normalize(dirLight.direction));
		vec3 specular=dirLight.specular*specmask*pow(max(0,dot(halfDir,normalize(normal))),material.shininess);

		return (diffuse+ambient+specular)*attenuation;}
struct SpotLight{
	vec3 position;
	vec3 direction;
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float cutOff;
	float outerCutOff;
	};
	uniform SpotLight spotLight;
vec3 CalcSpotLight(SpotLight spotLight,vec3 normal,vec3 viewDir){

vec3 albedo=texture(material.texture_diffuse1,uv).rgb;
vec3 specmask=texture(material.texture_specular1,uv).rgb;

		float theta1=dot(normalize(spotLight.direction),normalize(FragPos-spotLight.position));
		float t=(theta1-spotLight.outerCutOff)/(spotLight.cutOff-spotLight.outerCutOff);
		//放大差异，否则costheta始终接近于一
		//float t=clamp((theta1-0.85)/(1-0.85),0,1.0f);
		vec3 ambient=0.2*spotLight.ambient*albedo;
		float attenuation=1.0f/(1+0.09*length(spotLight.position-FragPos)+0.032*pow(length(spotLight.position-FragPos),2));
		vec3 lightDir=normalize(spotLight.position-FragPos);
	
		vec3 reflectDir=reflect(-lightDir,normalize(normal));

		vec3 diffuse=max(0,dot(normalize(normal),lightDir))*spotLight.diffuse*albedo;

		 vec3 halfDir=normalize(normalize(viewDir)+normalize(dirLight.direction));
		vec3 specular=dirLight.specular*specmask*pow(max(0,dot(halfDir,normalize(normal))),material.shininess);

		return (diffuse+ambient+specular)*attenuation*t;}

		void main()							
		{
		vec3 dirColor=CalcDirLight(dirLight,normalize(Normal),normalize(viewPos-FragPos));
		vec3 poinColor=CalcPointLight(pointLight,normalize(Normal),normalize(viewPos-FragPos));
		vec3 spotColor=CalcSpotLight(spotLight,normalize(Normal),normalize(viewPos-FragPos));

		FragColor=vec4(dirColor+poinColor+spotColor,1.0f);
		}			
