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

int width = 1920, height = 1080;

void mouseCallback(GLFWwindow* window, double xpos, double ypos);
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
void framebufferSizeCallback(GLFWwindow* window, int width, int height);
void movementInput(GLFWwindow* window);
void affineInput(GLFWwindow* window);

bool firstMouse = true;

float yaw = -90.0f;
float pitch = 0.0f;
float fov = 45.0f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float lastX = width / 2;
float lastY = height / 2;

glm::mat4 OX1 = glm::mat4(1.0f);
glm::mat4 OX2 = glm::mat4(1.0f);
glm::mat4 OX3 = glm::mat4(1.0f);

float angleOX1 = 0.0f;
float heightOX2 = 0.0f;
float extendOX3 = 0.0f;

void StaticRender()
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

        movementInput(TrapWindow);
        affineInput(TrapWindow);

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
        glm::vec3 lightAmbient = glm::vec3(0.5f, 0.5f, 0.5f);
        glm::vec3 lightDiffuse = glm::vec3(0.5f, 0.5, 0.5f);
        glm::vec3 lightSpecular = glm::vec3(0.25f, 0.25f, 0.25f);

        trapShader.setVec3("light.position", lightPosition);
        trapShader.setVec3("light.ambient", lightAmbient);
        trapShader.setVec3("light.diffuse", lightDiffuse);
        trapShader.setVec3("light.specular", lightSpecular);

        glEnable(GL_DEPTH_TEST);

        OX1 = glm::rotate(glm::mat4(1.0f), glm::radians(angleOX1), glm::vec3(0.0f, 1.0f, 0.0f));

        glm::mat4 localOX2 = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, heightOX2, 0.0f));
        OX2 = OX1 * localOX2;

        glm::mat4 localOX3 = glm::translate(glm::mat4(1.0f), glm::vec3(extendOX3, 0.0f, 0.0f));
        OX3 = OX2 * localOX3;

        myModel.Draw(trapShader, OX1, OX2, OX3);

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

void movementInput(GLFWwindow* window)
{
    const float cameraSpeed = 2.5f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        cameraPos += cameraSpeed * cameraFront;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        cameraPos -= cameraSpeed * cameraFront;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
}

void affineInput(GLFWwindow* window)
{
    float rotationSpeed = 50.0f;
    float movementSpeed = 2.0f;
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    {
        angleOX1 += rotationSpeed * deltaTime;
    }

    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
    {
        angleOX1 -= rotationSpeed * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
    {
        heightOX2 += movementSpeed * deltaTime;
    }

    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
    {
        heightOX2 -= movementSpeed * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS)
    {
        extendOX3 += movementSpeed * deltaTime;
    }

    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
    {
        extendOX3 -= movementSpeed * deltaTime;
    }

    if (heightOX2 < 0.0f) heightOX2 = 0.0f;
    if (heightOX2 > 1.4f) heightOX2 = 1.4f;

    if (extendOX3 > 1.0f) extendOX3 = 1.0f;
    if (extendOX3 < 0.0f) extendOX3 = 0.0f;
}

int main()
{
    StaticRender();
}