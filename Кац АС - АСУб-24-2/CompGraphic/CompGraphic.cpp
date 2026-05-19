#define GLFW_DLL
#define GLEW_DLL

#include "GL\glew.h"
#include "GLFW\glfw3.h"
#include "glm.hpp"
#include "glm\gtc\type_ptr.hpp"
#include "glm\gtc\matrix_transform.hpp"

#include <iostream>
#include <cmath>
#include "Shader.h"
#include "Model.h"

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

int width = 512, height = 512;

void mouseCallback(GLFWwindow* window, double xpos, double ypos);
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
void framebufferSizeCallback(GLFWwindow* window, int width, int height);

bool firstMouse = true;

float yaw = -90.0f;
float pitch = 0.0f;
float fov = 45.0f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float lastX = width / 2;
float lastY = height / 2;

void StaticRender(float points[], size_t size)
{
    //Инициализация расширений
    glfwInit();

    if (!glfwInit())
    {
        fprintf(stderr, "ОШИБКА! GLFW3:\n");
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //Рендер трапеции
    
    GLFWwindow* TrapWindow = glfwCreateWindow(width, height, "RenderWindow", NULL, NULL);
    if (!TrapWindow)
    {
        glfwTerminate();
        return;
    }
    glewExperimental = GL_TRUE;
    glfwMakeContextCurrent(TrapWindow);

    GLenum retTri = glewInit();
    if (GLEW_OK != retTri)
    {
        fprintf(stderr, "ОШИБКА! %s\n", glewGetErrorString(retTri));
        return;
    }

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, points, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    GLuint indices[] = { 0, 1, 2, 1, 2, 3 };
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glBindVertexArray(0);

    glfwSetFramebufferSizeCallback(TrapWindow, framebufferSizeCallback);
    glfwSetCursorPosCallback(TrapWindow, mouseCallback);
    glfwSetScrollCallback(TrapWindow, scrollCallback);
    glfwSetInputMode(TrapWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    Shader trapShader("vertex.glsl", "fragment.glsl");

    Model myModel("Model.obj");

    while (!glfwWindowShouldClose(TrapWindow))
    {
        glfwPollEvents();
        glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const float cameraSpeed = 2.5f * deltaTime;
        if (glfwGetKey(TrapWindow, GLFW_KEY_W) == GLFW_PRESS)
        {
            cameraPos += cameraSpeed * cameraFront;
        }
        if (glfwGetKey(TrapWindow, GLFW_KEY_S) == GLFW_PRESS)
        {
            cameraPos -= cameraSpeed * cameraFront;
        }
        if (glfwGetKey(TrapWindow, GLFW_KEY_A) == GLFW_PRESS)
        {
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        }
        if (glfwGetKey(TrapWindow, GLFW_KEY_D) == GLFW_PRESS)
        {
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        }
        if (glfwGetKey(TrapWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(TrapWindow, true);
        }

        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)width / height, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 transform = glm::mat4(1.0f);
        glm::mat4 model = glm::mat4(1.0f);

        trapShader.use();

        trapShader.setMat4("projection", projection);
        trapShader.setMat4("view", view);
        trapShader.setMat4("model", model);
        trapShader.setMat4("transform", transform);

        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
        trapShader.setMat3("normalMatrix", normalMatrix);

        trapShader.setVec3("viewPos", cameraPos);

        glm::vec3 lightPosition = glm::vec3(1.2f, 1.0f, 2.0f);
        glm::vec3 lightAmbient = glm::vec3(0.25f, 0.25f, 0.25f);
        glm::vec3 lightDiffuse = glm::vec3(0.25f, 0.25f, 0.25f);
        glm::vec3 lightSpecular = glm::vec3(0.25f, 0.25f, 0.25f);

        trapShader.setVec3("light.position", lightPosition);
        trapShader.setVec3("light.ambient", lightAmbient);
        trapShader.setVec3("light.diffuse", lightDiffuse);
        trapShader.setVec3("light.specular", lightSpecular);

        glEnable(GL_DEPTH_TEST);

        glBindVertexArray(VAO);

        myModel.Draw(trapShader);

        glfwSwapBuffers(TrapWindow);
    }
}

void mouseCallback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)
    {
        pitch = 89.0f;
    }
    if (pitch < -89.0f)
    {
        pitch = -89.0f;
    }

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    fov -= (float)yoffset;
    if (fov < 1.0f)
    {
        fov = 1.0f;
    }
    if (fov > 45.0f)
    {
        fov = 45.0f;
    }
}

void framebufferSizeCallback(GLFWwindow* window, int w, int h)
{
    width = w;
    height = h;
    glViewport(0, 0, width, height);
}

int main()
{
    float points[] =
    {
        -0.25f, 0.5f, 0.0f,
        -0.5f, 0.0f, 0.0f,
        0.25f, 0.5f, 0.0f,
        0.5f, 0.0f, 0.0f
    };

    size_t size = sizeof(points);

    StaticRender(points, size);
}