#define GLFW_DLL
#define GLEW_DLL

#include "GL\glew.h"
#include "GLFW\glfw3.h"
#include <iostream>
#include <cmath>
#include "Shader.h"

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
    
    GLFWwindow* TrapWindow = glfwCreateWindow(512, 512, "RenderWindow", NULL, NULL);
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

    Shader trapShader("vertex.glsl", "fragment.glsl");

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

    while (!glfwWindowShouldClose(TrapWindow))
    {
        glfwPollEvents();
        glClearColor(1.0f, 0.4f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        trapShader.use();
        float timeValue = glfwGetTime();
        trapShader.setVec4("ourColor", sin(timeValue), cos(timeValue), sin(timeValue * 0.5f), 1.0f);
        glBindVertexArray(VAO);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(TrapWindow);
    }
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