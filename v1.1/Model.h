#pragma once
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include<string>
#include<vector>
#include"Mesh.h"

class Model
{
public:

	std::vector<Texture>loadedTextures;
	Model(const char* path) {
		
		std::string a(path);
		loadModel(a);
	}
	void Draw(Shader& shader);
private:
	std::string directory;
	std::vector<Mesh>meshes;
	void loadModel(std::string& path);
	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);
	unsigned int TextureFromFile(std::string path, std::string directory, bool gamma = false);
	std::vector<Texture>loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);

};

