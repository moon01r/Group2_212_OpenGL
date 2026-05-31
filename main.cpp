#include <iostream>
#include <cmath>
#include <vector>
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Texture.h"

using namespace std;

const unsigned int width = 1000;
const unsigned int height = 1000;

struct Mesh
{
    VAO vao;
    VBO *vbo = nullptr;
    EBO *ebo = nullptr;
    GLsizei indexCount = 0;
};

static Mesh createCube(float halfSize)
{
    vector<GLfloat> vertices = {
        -halfSize, -halfSize, halfSize, 0.0f, 0.0f,
        halfSize, -halfSize, halfSize, 1.0f, 0.0f,
        halfSize, halfSize, halfSize, 1.0f, 1.0f,
        -halfSize, halfSize, halfSize, 0.0f, 1.0f,

        halfSize, -halfSize, -halfSize, 0.0f, 0.0f,
        -halfSize, -halfSize, -halfSize, 1.0f, 0.0f,
        -halfSize, halfSize, -halfSize, 1.0f, 1.0f,
        halfSize, halfSize, -halfSize, 0.0f, 1.0f,

        -halfSize, -halfSize, -halfSize, 0.0f, 0.0f,
        -halfSize, -halfSize, halfSize, 1.0f, 0.0f,
        -halfSize, halfSize, halfSize, 1.0f, 1.0f,
        -halfSize, halfSize, -halfSize, 0.0f, 1.0f,

        halfSize, -halfSize, halfSize, 0.0f, 0.0f,
        halfSize, -halfSize, -halfSize, 1.0f, 0.0f,
        halfSize, halfSize, -halfSize, 1.0f, 1.0f,
        halfSize, halfSize, halfSize, 0.0f, 1.0f,

        -halfSize, halfSize, halfSize, 0.0f, 0.0f,
        halfSize, halfSize, halfSize, 1.0f, 0.0f,
        halfSize, halfSize, -halfSize, 1.0f, 1.0f,
        -halfSize, halfSize, -halfSize, 0.0f, 1.0f,

        -halfSize, -halfSize, -halfSize, 0.0f, 0.0f,
        halfSize, -halfSize, -halfSize, 1.0f, 0.0f,
        halfSize, -halfSize, halfSize, 1.0f, 1.0f,
        -halfSize, -halfSize, halfSize, 0.0f, 1.0f};

    GLuint indices[] = {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20};

    Mesh mesh;
    mesh.vao.Bind();
    mesh.vbo = new VBO(vertices.data(), static_cast<GLsizeiptr>(vertices.size() * sizeof(GLfloat)));
    mesh.ebo = new EBO(indices, sizeof(indices));
    mesh.vao.LinkAttrib(*mesh.vbo, 0, 3, GL_FLOAT, 5 * sizeof(float), (void *)0);
    mesh.vao.LinkAttrib(*mesh.vbo, 1, 2, GL_FLOAT, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    mesh.vao.Unbind();
    mesh.vbo->Unbind();
    mesh.ebo->Unbind();
    mesh.indexCount = static_cast<GLsizei>(sizeof(indices) / sizeof(indices[0]));
    return mesh;
}

int main(void)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(width, height, "OpenGL - Rotating Cube", NULL, NULL);
    if (window == NULL)
    {
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL())
    {
        cout << "Failed to initialize GLAD" << endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, width, height);

    Shader shaderProgram("default.vert", "default.frag");

    Mesh cube = createCube(0.55f);
    Texture cubeTexture("texture.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGB, GL_UNSIGNED_BYTE);
    cubeTexture.texUnit(shaderProgram, "tex0", 0);
    glEnable(GL_DEPTH_TEST);

    double prevTime = glfwGetTime();
    float rotation = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderProgram.Activate();

        double currentTime = glfwGetTime();
        if (currentTime - prevTime >= 1.0 / 60.0)
        {
            rotation += 1.5f;
            prevTime = currentTime;
        }

        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 0.0f, 4.0f),
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f));

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            static_cast<float>(width) / static_cast<float>(height),
            0.1f,
            100.0f);

        GLuint viewLoc = glGetUniformLocation(shaderProgram.ID, "view");
        GLuint projLoc = glGetUniformLocation(shaderProgram.ID, "proj");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glm::mat4 cubeModel = glm::mat4(1.0f);
        cubeModel = glm::rotate(cubeModel, glm::radians(rotation), glm::vec3(0.0f, 1.0f, 0.0f));
        cubeModel = glm::rotate(cubeModel, glm::radians(rotation * 0.6f), glm::vec3(1.0f, 0.0f, 0.0f));

        GLuint modelLoc = glGetUniformLocation(shaderProgram.ID, "model");

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(cubeModel));
        cubeTexture.Bind();
        cube.vao.Bind();
        glDrawElements(GL_TRIANGLES, cube.indexCount, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    shaderProgram.Delete();
    cubeTexture.Delete();
    cube.vao.Delete();
    cube.vbo->Delete();
    cube.ebo->Delete();
    delete cube.vbo;
    delete cube.ebo;
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
