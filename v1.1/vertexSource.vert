	#version 330 core		

		layout(location = 1) in vec3 aPos;		
		layout(location=3)in vec3 aNormal;
		layout(location=2)in vec2 aTexCoords;
		out vec3 FragPos;
		out vec3 Normal;
		out vec2 uv;
		uniform mat4 modelMat;
		uniform mat4 viewMat;
		uniform mat4 projMat;
		void main()									
		{gl_Position =projMat*viewMat*modelMat*vec4(aPos, 1.0f);
		uv.x=aTexCoords.x;
		uv.y=aTexCoords.y;
		Normal=vec3(mat3(transpose(inverse(modelMat)))*aNormal);
		FragPos=vec3(modelMat*vec4(aPos,1.0f));
		}

