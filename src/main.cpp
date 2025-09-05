#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <shader/shader.h>
#include <camera/camera.h>

#include <objects/mesh.h>
#include <objects/wall.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <cmath>
#include <vector>
#include <memory>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

void processInput(GLFWwindow *window);
void framebufferSizeCallback(GLFWwindow *window, int width, int height);
void mouseCallback(GLFWwindow* window, double xposIn, double yposIn);


const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

const float FOV_Y = SCR_WIDTH / SCR_HEIGHT;

// Camera
Camera camera(glm::vec3(0.0f, 0.0f, 2.0f));
float lastX = SCR_WIDTH/2;
float lastY = SCR_HEIGHT/2;
bool firstMouse = true;

// Timing

float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main()
{
    // Initialization
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    
    // Create the window and set context
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "mazeGame0.5a", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwSetWindowPos(window, 25, 50);

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Verify GLAD is loaded
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    glEnable(GL_DEPTH_TEST);

    //Shader

    Shader wallShader("src/shaders/0.3a.vs", "src/shaders/0.3a.fs");

    // Wall vertices

    vector<Vertex> wallVertices;
    wallVertices.emplace_back(Vertex(glm::vec3(-0.5f, 0.5f, 0.5f), glm::vec3(0.6, 0.6f, 0.6f), glm::vec2(0.0f, 1.0f)));    // [0] front top    left
    wallVertices.emplace_back(Vertex(glm::vec3(-0.5f, -0.5f, 0.5f), glm::vec3(0.2f, 0.2f, 0.2f), glm::vec2(0.0f, 0.0f)));   // [1] front bottom left
    wallVertices.emplace_back(Vertex(glm::vec3(0.5f, -0.5f, 0.5f), glm::vec3(0.2f, 0.2f, 0.2f), glm::vec2(1.0f, 0.0f)));    // [2] front bottom right
    wallVertices.emplace_back(Vertex(glm::vec3(0.5f, 0.5f, 0.5f), glm::vec3(0.6f, 0.6f, 0.6f), glm::vec2(1.0f, 1.0f)));     // [3] front top    right


    wallVertices.emplace_back(Vertex(glm::vec3(-0.5f, 0.5f, -0.5f), glm::vec3(0.6f, 0.6f, 0.6f), glm::vec2(1.0f, 0.0f)));   // [4] back  top    left
    wallVertices.emplace_back(Vertex(glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0.2f, 0.2f, 0.2f), glm::vec2(1.0f, 1.0f)));  // [5] back  bottom left
    wallVertices.emplace_back(Vertex(glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0.2f, 0.2f, 0.2f), glm::vec2(0.0f, 1.0f)));   // [6] back  bottom right
    wallVertices.emplace_back(Vertex(glm::vec3(0.5f, 0.5f, -0.5f), glm::vec3(0.6f, 0.6f, 0.6f), glm::vec2(0.0f, 0.0f)));    // [7] back  top    right

    glm::vec3 wallPositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f), 
        glm::vec3( 2.0f,  5.0f, -15.0f), 
        glm::vec3(-1.5f, -2.2f, -2.5f),  
        glm::vec3(-3.8f, -2.0f, -12.3f),  
        glm::vec3( 2.4f, -0.4f, -3.5f),  
        glm::vec3(-1.7f,  3.0f, -7.5f),  
        glm::vec3( 1.3f, -2.0f, -2.5f),  
        glm::vec3( 1.5f,  2.0f, -2.5f), 
        glm::vec3( 1.5f,  0.2f, -1.5f), 
        glm::vec3(-1.3f,  1.0f, -1.5f)  
    };


    vector<unsigned int> wallIndices = {  
        0, 1, 2, // front  first  triangle
        0, 2, 3, // front  second triangle

        4, 5, 6, // back   first  triangle
        4, 7, 6, // back   second triangle

        0, 4, 5, // top    first  triangle
        0, 1, 5, // top    second triangle

        3, 7, 6, // bottom first  triangle
        3, 2, 6, // bottom second triangle

        0, 4, 7, // left   first  triangle
        0, 3, 7, // left   second triangle

        1, 5, 6, // right  first  triangle
        1, 2, 6  // right  second triangle
    };

    //Load Texture1
    vector<Texture> wallTextures;

    unsigned int texture1, texture2;
    glGenTextures(1, &texture1);
    
    glBindTexture(GL_TEXTURE_2D, texture1);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    int width, height, nrChannels;
    unsigned char *data = stbi_load("src/textures/container.jpg", &width, &height, &nrChannels, 0);
    
    if(data){
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }else{
        std::cout << "Failed to load texture" << std::endl;
        return -1;
    }
    
    stbi_image_free(data);
    
    //Load Texture2
    
    glGenTextures(1, &texture2);
    
    glBindTexture(GL_TEXTURE_2D, texture2);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    data = stbi_load("src/textures/nebula.png", &width, &height, &nrChannels, 0);
    
    if(data){
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }else{
        std::cout << "Failed to load texture" << std::endl;
        return -1;
    }

    stbi_image_free(data);

    wallTextures.emplace_back(Texture(texture1));
    wallTextures.emplace_back(Texture(texture2));

    wallShader.use();
    // wallShader.setInt("texture1", 0);
    // wallShader.setInt("texture2", 1);

    wallShader.setMat4("projection", glm::perspective(glm::radians(45.0f), FOV_Y, 0.1f, 100.0f));


    // Wall Mesh

    Mesh wallMesh = Mesh(wallVertices, wallIndices, wallTextures);

    // Walls

    vector<Wall> mazeOne;

    float wallWidth = 0.15f;

    // floor
    mazeOne.emplace_back(Wall(0.0f, -0.5f-(wallWidth/2), 1.5f, &wallMesh, 0.0f, 3.0f+wallWidth, wallWidth, 3.0f+wallWidth));
    mazeOne.emplace_back(Wall(0.0f, -0.5f-(wallWidth/2), -2.5f, &wallMesh, 0.0f, 7.0f+wallWidth, wallWidth, 5.0f+wallWidth));
    
    // front
    mazeOne.emplace_back(Wall(0.0f, 0.0f, 3.0f, &wallMesh, 0.0f, 3.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(-1.5f, 0.0f, 1.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 3.0f+wallWidth));
    mazeOne.emplace_back(Wall(1.5f, 0.0f, 1.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 3.0f+wallWidth));   

    mazeOne.emplace_back(Wall(-2.0f, 0.0f, 0.0f, &wallMesh, 0.0f, 3.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(2.0f, 0.0f, 0.0f, &wallMesh, 0.0f, 3.0f+wallWidth, 1.0f, wallWidth));

    // left/right
    mazeOne.emplace_back(Wall(-3.5f, 0.0f, -2.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 5.0f+wallWidth));
    mazeOne.emplace_back(Wall(3.5f, 0.0f, -2.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 5.0f+wallWidth));
    
    // back
    mazeOne.emplace_back(Wall(-1.0f, 0.0f, -5.0f, &wallMesh, 0.0f, 5.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(3.0f, 0.0f, -5.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));

    // outside

    mazeOne.emplace_back(Wall(1.5f, 0.0f, -6.0f, &wallMesh, 0.0f, wallWidth, 1.0f, 2.0f+wallWidth));
    mazeOne.emplace_back(Wall(2.5f, 0.0f, -6.0, &wallMesh, 0.0f, wallWidth, 1.0f, 2.0f+wallWidth));

    mazeOne.emplace_back(Wall(2.0f, -0.5f-(wallWidth/2), -6.0f, &wallMesh, 0.0f, 1.0f+wallWidth, wallWidth, 2.0f+wallWidth));

    mazeOne.emplace_back(Wall(2.0f, 0.0f, -20.0, &wallMesh, 0.0f, 13.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(8.5f, 0.0f, -13.5, &wallMesh, 0.0f, wallWidth, 1.0f, 13.0f+wallWidth));
    mazeOne.emplace_back(Wall(-4.5f, 0.0f, -13.5, &wallMesh, 0.0f, wallWidth, 1.0f, 13.0f+wallWidth));

    mazeOne.emplace_back(Wall(5.5f, 0.0f, -7.0, &wallMesh, 0.0f, 6.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(-1.5f, 0.0f, -7.0, &wallMesh, 0.0f, 6.0f+wallWidth, 1.0f, wallWidth));

    mazeOne.emplace_back(Wall(2.0f, -0.5f-(wallWidth/2), -13.5, &wallMesh, 0.0f, 13.0f+wallWidth, wallWidth, 13.0f+wallWidth));

    // internals
    
    // horizontal
    mazeOne.emplace_back(Wall(-3.0f, 0.0f, -1.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(-1.0f, 0.0f, -1.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(1.5f, 0.0f, -1.0f, &wallMesh, 0.0f, 2.0f+wallWidth, 1.0f, wallWidth));

    mazeOne.emplace_back(Wall(2.0f, 0.0f, -2.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));

    mazeOne.emplace_back(Wall(-3.0f, 0.0f, -3.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(-0.5f, 0.0f, -3.0f, &wallMesh, 0.0f, 2.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(3.0f, 0.0f, -3.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));

    mazeOne.emplace_back(Wall(2.0f, 0.0f, -4.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));
    mazeOne.emplace_back(Wall(-2.0f, 0.0f, -4.0f, &wallMesh, 0.0f, 1.0f+wallWidth, 1.0f, wallWidth));

    // vertical

    mazeOne.emplace_back(Wall(-2.5f, 0.0f, -1.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));

    mazeOne.emplace_back(Wall(-1.5f, 0.0f, -2.0f, &wallMesh, 0.0f, wallWidth, 1.0f, 2.0f+wallWidth));
    mazeOne.emplace_back(Wall(-1.5f, 0.0f, -4.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));

    mazeOne.emplace_back(Wall(-0.5f, 0.0f, -4.0f, &wallMesh, 0.0f, wallWidth, 1.0f, 2.0f+wallWidth));
    mazeOne.emplace_back(Wall(-0.5f, 0.0f, -1.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));
    
    mazeOne.emplace_back(Wall(0.5f, 0.0f, -2.0f, &wallMesh, 0.0f, wallWidth, 1.0f, 2.0f+wallWidth));
    mazeOne.emplace_back(Wall(0.5f, 0.0f, -4.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));

    mazeOne.emplace_back(Wall(1.5f, 0.0f, -3.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));
    
    mazeOne.emplace_back(Wall(2.5f, 0.0f, -2.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));
    mazeOne.emplace_back(Wall(2.5f, 0.0f, -4.5f, &wallMesh, 0.0f, wallWidth, 1.0f, 1.0f+wallWidth));

    
    camera.SetObjectArray(&mazeOne);

    // Render loop, each loop = 1 frame! Wow!
    while(!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        processInput(window);
        
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // glActiveTexture(GL_TEXTURE0);
        // glBindTexture(GL_TEXTURE_2D, texture1);
        // glActiveTexture(GL_TEXTURE1);
        // glBindTexture(GL_TEXTURE_2D, texture2);
        
        wallShader.use();
            
        glm::mat4 view = camera.GetViewMatrix();
        wallShader.setMat4("view", view);
                

        for(int i = 0; i < mazeOne.size(); i++){
            mazeOne[i].Draw(wallShader);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // glDeleteVertexArrays(1, &VAO);
    // glDeleteBuffers(1, &VBO);
    // glDeleteBuffers(1, &EBO);

    glfwTerminate();
    exit(0);
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        camera.ProcessKeyboard(FORWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        camera.ProcessKeyboard(LEFT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.ProcessKeyboard(RIGHT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        camera.ProcessKeyboard(UP, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        camera.ProcessKeyboard(DOWN, deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        camera.ProcessKeyboard(RESET, deltaTime);
    }
}

void mouseCallback(GLFWwindow* window, double xposIn, double yposIn){

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);


    if(firstMouse){
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);

}

void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}