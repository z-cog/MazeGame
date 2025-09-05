#ifndef WALL_H
#define WALL_H

#include <glad/glad.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <objects/mesh.h>
#include <shader/shader.h>

#include <memory>

class Wall{
public:

    glm::vec3 position;
    float rotation;

    float width;
    float height;
    float depth;

    glm::vec3 AABBMin;
    glm::vec3 AABBMax;

    shared_ptr<Mesh> mesh;

    // Wall(float x, float y, float z, Mesh * m, float rot = YAW, float width = SIZE, float height = SIZE, float depth = SIZE)
    // : position(glm::vec3(x,y,z)), mesh(m), rotation(rot), width(width), height(height), depth(depth) {
    //     calculateAABB();

    // }

    Wall(float posX, float posY, float posZ, Mesh * m, float rot = 0.0f, float width = 1.0f, float height = 1.0f, float depth = 1.0f)
     : position(glm::vec3(posX, posY, posZ)), mesh(m), rotation(rot), width(width), height(height), depth(depth)
    {
        calculateAABB();
    }

    void Draw(Shader &shader) {

            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, position);
            model = glm::scale(model, glm::vec3(width, height, depth));
            model = glm::rotate(model, glm::radians(-rotation), glm::vec3(0.0f, 1.0f, 0.0f));

            shader.use();
            shader.setMat4("model", model);

            mesh->Draw(shader);
    }

    bool intersect(glm::vec3 otherAABBMin, glm::vec3 otherAABBMax){
        if((AABBMax.x < otherAABBMin.x) || (AABBMin.x > otherAABBMax.x) || (AABBMax.y < otherAABBMin.y) || (AABBMin.y > otherAABBMax.y) || (AABBMax.z < otherAABBMin.z) || (AABBMin.z > otherAABBMax.z)){
            return false;
        }

        return true;//!((AABBMax.x < otherAABBMin.x) || (AABBMin.x > otherAABBMax.x)) || ((AABBMax.z < otherAABBMin.z) || (AABBMin.z > otherAABBMax.z));
    }
    
private:
    void calculateAABB(){

        glm::vec3 corner1 = glm::vec3(-width/2, -height/2, -depth/2);
        glm::vec3 corner2 = glm::vec3(width/2, height/2, depth/2);
        glm::vec3 corner3 = glm::vec3(-width/2, height/2, -depth/2);
        glm::vec3 corner4 = glm::vec3(width/2, -height/2, depth/2);

        glm::vec3 corner5 = glm::vec3(-width/2, -height/2, depth/2);
        glm::vec3 corner6 = glm::vec3(width/2, height/2, -depth/2);
        glm::vec3 corner7 = glm::vec3(-width/2, height/2, depth/2);
        glm::vec3 corner8 = glm::vec3(width/2, -height/2, -depth/2);

        glm::vec3 cornerArray[] = {corner1, corner2, corner3, corner4, corner5, corner6, corner7, corner8};
        
        glm::mat4 inverseRotation = glm::mat4(1.0f);
        inverseRotation = glm::rotate(inverseRotation, glm::radians(-rotation), glm::vec3(0.0f, 1.0f, 0.0f));
        // glm::mat4 inverseRotation = glm::mat4(1.0f);

        // std::cout << "position: " << position.x << ", " << position.y << ", " << position.z << std::endl;

        glm::vec3 currentMax = glm::vec3(-INFINITY, -INFINITY, -INFINITY);
        glm::vec3 currentMin = glm::vec3(INFINITY, INFINITY, INFINITY);

        for(int i = 0; i < 8; i++){
            cornerArray[i] = glm::vec3(glm::vec4(cornerArray[i], 1.0f) * inverseRotation);

            currentMin = glm::vec3(min(currentMin.x, cornerArray[i].x), min(currentMin.y, cornerArray[i].y), min(currentMin.z, cornerArray[i].z));
            currentMax = glm::vec3(max(currentMax.x, cornerArray[i].x), max(currentMax.y, cornerArray[i].y), max(currentMax.z, cornerArray[i].z));

        }

        AABBMin = currentMin;

        AABBMax = currentMax;

        // std::cout << "Before AABB:" << std::endl;
        
        // std::cout << "(" << AABBMin.x << ", " << AABBMin.y << ", " << AABBMin.z << ")" << std::endl;
        // std::cout << "(" << AABBMax.x << ", " << AABBMax.y << ", " << AABBMax.z << ")" << std::endl; 

        AABBMin += position;
        AABBMax += position;

        // std::cout << "After AABB:" << std::endl;
        
        // std::cout << "(" << AABBMin.x << ", " << AABBMin.y << ", " << AABBMin.z << ")" << std::endl;
        // std::cout << "(" << AABBMax.x << ", " << AABBMax.y << ", " << AABBMax.z << ")" << std::endl; 
    }

};

#endif