#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <shader/shader.h>

#include <string>
#include <vector>

using namespace std;

struct Vertex {

    glm::vec3 Position;
    glm::vec3 Color;
    glm::vec2 TexCoords;

    Vertex(){}
    Vertex(
            glm::vec3 pos,
            glm::vec3 color,
            glm::vec2 texCoord)
        : Position(pos), Color(color), TexCoords(texCoord) {}

};

struct Texture {
    unsigned int id;

    Texture(){}
    Texture(unsigned int id) : id(id) {}

};

class Mesh {

    public:
    vector<Vertex>       vertices;
    vector<unsigned int> indices;
    vector<Texture>      textures;
    
    Mesh(vector<Vertex> vertices, vector<unsigned int> indices, vector<Texture> textures){
        this->vertices = vertices;
        this->indices = indices;
        this->textures = textures;

        setupMesh();

    }

    ~Mesh(){
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
    }

    void Draw(Shader &shader){

        shader.use();

        // for(unsigned int i = 0; i < textures.size(); i++){

        //     glActiveTexture(GL_TEXTURE0 + i);

        //     shader.setInt(("texture" + to_string(i+1)).c_str(), i);
        //     glBindTexture(GL_TEXTURE_2D, textures[i].id);
        // }

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        // glActiveTexture(GL_TEXTURE0);
        
    }

    
    private:

        unsigned int VAO, VBO, EBO;

        void setupMesh() {

            glGenVertexArrays(1, &VAO);
            glGenBuffers(1, &VBO);
            glGenBuffers(1, &EBO);

            glBindVertexArray(VAO);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);

            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);  

            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
        
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Color));
        
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));

            glBindVertexArray(0);

        }

};


#endif