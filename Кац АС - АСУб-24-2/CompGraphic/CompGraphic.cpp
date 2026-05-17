// CompGraphic.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#define GLFW_DLL
#define GLEW_DLL

#include "GL\glew.h"
#include "GLFW\glfw3.h"
#include <iostream>
#include <windows.h>
using namespace std;

void TriangleRender()
{
    //Инициализация расширений
    glfwInit();

    if (!glfwInit())
    {
        fprintf(stderr, "ОШИБКА! GLFW3:\n");
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 1);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //Рендер треугольника
    GLFWwindow* TriangleWindow = glfwCreateWindow(512, 512, "TestWindow", NULL, NULL);
    if (!TriangleWindow)
    {
        glfwTerminate();
        return;
    }
    glewExperimental = GL_TRUE;
    glfwMakeContextCurrent(TriangleWindow);

    GLenum retTri = glewInit();
    if (GLEW_OK != retTri)
    {
        fprintf(stderr, "ОШИБКА! %s\n", glewGetErrorString(retTri));
        return;
    }

    while (!glfwWindowShouldClose(TriangleWindow))
    {
        glfwPollEvents();
        glClearColor(1.0, 1.0, 1.0, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        glBegin(GL_TRIANGLES);
        glColor3f(1.0, 0.0, 0.0);
        glVertex3f(0, 0.5, -0.5);
        glColor3f(0.0, 1.0, 0.0);
        glVertex3f(-0.5, -0.5, 0.5);
        glColor3f(0.0, 0.0, 1.0);
        glVertex3f(0.5, -0.5, 1.0);
        glEnd();

        glfwSwapBuffers(TriangleWindow);
    }
    glfwSetWindowShouldClose(TriangleWindow, true);
    glfwTerminate();
}

void TrapRender()
{
    //Инициализация расширений
    glfwInit();

    if (!glfwInit())
    {
        fprintf(stderr, "ОШИБКА! GLFW3:\n");
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 1);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //Рендер фиолетовой трапеции на оранжевом фоне (Вариант 9)
    GLFWwindow* TrapWindow = glfwCreateWindow(512, 512, "TestWindow", NULL, NULL);
    if (!TrapWindow)
    {
        glfwTerminate();
        return;
    }
    glewExperimental = GL_TRUE;
    glfwMakeContextCurrent(TrapWindow);

    GLenum retTrap = glewInit();
    if (GLEW_OK != retTrap)
    {
        fprintf(stderr, "ОШИБКА! %s\n", glewGetErrorString(retTrap));
        return;
    }

    while (!glfwWindowShouldClose(TrapWindow))
    {
        glfwPollEvents();
        glClearColor(1.0, 0.4, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);
        glBegin(GL_TRIANGLE_STRIP);
        glColor3f(0.7, 0.1, 0.6);
        glVertex2f(-0.25, 0.5);
        glVertex2f(-0.5, 0.0);
        glVertex2f(0.25, 0.5);
        glVertex2f(0.5, 0.0);
        glEnd();

        glfwSwapBuffers(TrapWindow);
    }
    glfwSetWindowShouldClose(TrapWindow, true);
    glfwTerminate();
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    //Цикл выбора рендера
    while (true)
    {
        char choose;
        cout << "Сделайте выбор:\n";
        cout << "0. Выход.\n";
        cout << "1. Рендер треуголника.\n";
        cout << "2. Рендер трапеции.\n";
        cin >> choose;
        switch (choose)
        {
            case '0':
            {
                return 0;
            }
            case '1':
            {
                TriangleRender();
                break;
            }
            case '2':
            {
                TrapRender();
                break;
            }
            default:
            {
                cout << "Ошибка. Попробуйте ещё раз.\n";
            }
        }
    }
}