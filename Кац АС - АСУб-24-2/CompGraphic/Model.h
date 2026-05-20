#ifndef MODEL_H
#define MODEL_H


#include <GL\GL.h>
#include "GLFW/glfw3.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include "Shader.h"

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
using namespace std;

class Model
{
public:
    
    vector<Mesh> meshes;
    string directory;
        
    Model(string const& path) 
    {
        loadModel(path);
        
    }
       
    void Draw(Shader& shader, glm::mat4 transformOX1, glm::mat4 transformOX2, glm::mat4 transformOX3)
    {
        for (int i = 0; i < meshes.size(); i++)
        {
            glm::mat4 currentTransform = glm::mat4(1.0f);

            switch (i)
            {
            case 0:
            {
                currentTransform = glm::mat4(1.0f);
                break;
            }
            case 1:
                {
                    currentTransform = transformOX1;
                    break;
                }
            case 2:
                {
                    currentTransform = transformOX2;
                    break;
                }
            case 3:
                {
                    currentTransform = transformOX3;
                    break;
                }
            default:
                {
                    currentTransform = glm::mat4(1.0f);
                    break;
                }
            }
            shader.setMat4("transform", currentTransform);
            meshes[i].Draw(shader);
        }
    }

private:
    
    void loadModel(string const& path)
    {
        Assimp::Importer importer;
        directory = path.substr(0, path.find_last_of('/'));

        const aiScene* scene = importer.ReadFile(directory,
            aiProcess_CalcTangentSpace |
            aiProcess_Triangulate |
            aiProcess_JoinIdenticalVertices |
            aiProcess_SortByPType);

        if (nullptr == scene)
        {
            fprintf(stderr, "ОШИБКА! %s\n", importer.GetErrorString());
            return;
        }

        directory = path.substr(0, path.find_last_of('/'));
        processNode(scene->mRootNode, scene);
    }
        
    void processNode(aiNode* node, const aiScene* scene)
    {
        for (int i = 0; i < node->mNumMeshes; i++)
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        
        for (int i = 0; i < node->mNumChildren; i++)
        {
            processNode(node->mChildren[i], scene);
        }
    }

    Mesh processMesh(aiMesh* mesh, const aiScene* scene)
    {
        vector <Vertex>       vertices;
        vector <unsigned int> indices;

        for (int i = 0; i < mesh->mNumVertices; i++)
        {
            Vertex vertex;
            glm::vec3 vector;
            vector.x = mesh->mVertices[i].x;
            vector.y = mesh->mVertices[i].y;
            vector.z = mesh->mVertices[i].z;
            vertex.Position = vector;
            vector.x = mesh->mNormals[i].x;
            vector.y = mesh->mNormals[i].y;
            vector.z = mesh->mNormals[i].z;
            vertex.Normal = vector;

            vertices.push_back(vertex);
        }

        for (int i = 0; i < mesh->mNumFaces; i++)
        {
            aiFace face = mesh->mFaces[i];

            for (int j = 0; j < face.mNumIndices; j++)
            {
                indices.push_back(face.mIndices[j]);
            }
        }

        MeshMaterial meshMaterial;
        meshMaterial.Ambient = glm::vec3(0.2f);
        meshMaterial.Diffuse = glm::vec3(0.8f);
        meshMaterial.Specular = glm::vec3(0.5f);
        meshMaterial.Shininess = float(32.0f);

        if (mesh->mMaterialIndex >= 0)
        {
            aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
            aiColor3D color(0.f, 0.f, 0.f);
            float shininess = 0.0f;
            if (material->Get(AI_MATKEY_COLOR_AMBIENT, color) == AI_SUCCESS)
            {
                meshMaterial.Ambient = glm::vec3(color.r, color.g, color.b);
            }
            if (material->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS)
            {
                meshMaterial.Diffuse = glm::vec3(color.r, color.g, color.b);
            }
            if (material->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS)
            {
                meshMaterial.Specular = glm::vec3(color.r, color.g, color.b);
            }
            if (material->Get(AI_MATKEY_SHININESS, shininess) == AI_SUCCESS)
            {
                meshMaterial.Shininess = shininess;
            }
        }

        return Mesh(vertices, indices, meshMaterial);
    }        
};

#endif


