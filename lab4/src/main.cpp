#include "utils.h"
#include "stdio.h"

#define  GLM_FORCE_RADIANS
#define  GLM_ENABLE_EXPERIMENTAL

#include <glm/gtc/type_ptr.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include <algorithm>
#include <cstring>
#include <iostream>


int screen_width = 640, screen_height = 640;
GLint vModel_uniform, vView_uniform, vProjection_uniform;
GLint vColor_uniform;
glm::mat4 modelT, viewT, projectionT;

glm::vec3 cubePos      = glm::vec3(15.0f, 10.0f, -5.0f); // Position of the cube in world space
glm::vec3 cameraPos    = glm::vec3(100.0f, -40.0f, 100.0f); // Camera position
glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);      // camera looks at
glm::vec3 cameraUp     = glm::vec3(0.0f, 1.0f, 0.0f);      // Up vector

char textKeyStatus[256] = "";
char viewStatus[256] = "";
int movementSpeed = 2;

void createCubeObject(unsigned int &, unsigned int &);

void setupModelTransformation(unsigned int &);
void setupViewTransformation(unsigned int &);
void setupProjectionTransformation(unsigned int &);

int main(int, char **)
{
    GLFWwindow *window = setupWindow(screen_width, screen_height);
    if (window == nullptr)
        return -1;

    glEnable(GL_DEPTH_TEST);

    ImGuiIO &io = ImGui::GetIO(); // Create IO
    ImVec4 clearColor = ImVec4(1.0f, 1.0f, 1.0f, 1.00f);

    unsigned int shaderProgram = createProgram("./shaders/vshader.vs", "./shaders/fshader.fs");
    // Get handle to color variable in shader
    vColor_uniform = glGetUniformLocation(shaderProgram, "vColor");
    if (vColor_uniform == -1)
    {
        fprintf(stderr, "Could not bind location: vColor\n");
        exit(0);
    }

    glUseProgram(shaderProgram);

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);

    projectionT = glm::perspective(glm::radians(45.0f), (GLfloat)screen_width / (GLfloat)screen_height, 0.1f, 1000.0f);

    setupModelTransformation(shaderProgram);
    setupViewTransformation(shaderProgram);
    setupProjectionTransformation(shaderProgram);

    createCubeObject(shaderProgram, VAO);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        if (ImGui::IsKeyDown('o') || ImGui::IsKeyDown('O'))
        {
            strcpy(textKeyStatus, "Key status: o/O (ortho)");
        
                if (ImGui::IsKeyDown('f') || ImGui::IsKeyDown('F')){
                    //front
                    strcpy(viewStatus, "Front View");
                    cameraPos = glm::vec3(15.0f,10.0f,20.0f);
                    cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                    cameraUp = glm::vec3(0.0f,1.0f,0.0f);
                }
                else if (ImGui::IsKeyDown('s') || ImGui::IsKeyDown('S')){
                    //side
                    strcpy(viewStatus, "Side View");
                    cameraPos = glm::vec3(40.0f,10.0f,-5.0f);
                    cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                    cameraUp = glm::vec3(0.0f,1.0f,0.0f);
                }
                else if (ImGui::IsKeyDown('t') || ImGui::IsKeyDown('T')){
                    //top
                    strcpy(viewStatus, "Top View");
                    cameraPos = glm::vec3(15.0f,35.0f,-5.0f);
                    cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                    cameraUp = glm::vec3(0.0f,0.0f,1.0f);
                }
                else if (ImGui::IsKeyDown('i') || ImGui::IsKeyDown('I')){
                    //isometric
                    strcpy(viewStatus, "Isometric View");
                    cameraPos = glm::vec3(40.0f,35.0f,20.0f);
                    cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                    cameraUp = glm::vec3(0.0f,1.0f,0.0f);
                }
            
            projectionT = glm::ortho(-50.0f, 50.0f, -50.0f, 50.0f, 0.1f, 1000.0f);
            setupViewTransformation(shaderProgram);
            setupProjectionTransformation(shaderProgram);
        }
        else if (ImGui::IsKeyDown('p') || ImGui::IsKeyDown('P'))
        {
            strcpy(textKeyStatus, "Key status: p/P (perspective)");
            if (ImGui::IsKeyDown('f') || ImGui::IsKeyDown('F')){
                //1point perspective
                strcpy(viewStatus, "1 Point Perspective");
                cameraPos = glm::vec3(15.0f,10.0f,120.0f);
                cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                cameraUp = glm::vec3(0.0f,1.0f,0.0f);
            }
            else if (ImGui::IsKeyDown('s') || ImGui::IsKeyDown('S')){
                //2 point perspective
                 strcpy(viewStatus, "2 Point Perspective");
                cameraPos = glm::vec3(15.0f,120.0f,120.0f);
                cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                cameraUp = glm::vec3(0.0f,1.0f,0.0f);
            }
            else if (ImGui::IsKeyDown('t') || ImGui::IsKeyDown('T')){
                //birds eye
                strcpy(viewStatus, "3 Point Perspective: Bird's Eye");
                cameraPos = glm::vec3(80.0f,90.0f,90.0f);
                cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                cameraUp = glm::vec3(0.0f,1.0f,0.0f);
            }
            else if (ImGui::IsKeyDown('i') || ImGui::IsKeyDown('I')){
                //rats eye
                 strcpy(viewStatus, "3 Point Perspective: Rat's Eye");
                cameraPos = glm::vec3(-120.0f,-115.0f,-100.0f);
                cameraTarget = glm::vec3(15.0f,10.0f,-5.0f);
                cameraUp = glm::vec3(0.0f,1.0f,0.0f);
            }
            projectionT = glm::perspective(glm::radians(45.0f), (GLfloat)screen_width / (GLfloat)screen_height, 0.1f, 1000.0f);
            setupViewTransformation(shaderProgram);
            setupProjectionTransformation(shaderProgram);
        }
        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        glUseProgram(shaderProgram);

        ImGui::Begin("Information", NULL, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("%.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
        ImGui::Text("%s", textKeyStatus);
        ImGui::Text("Cam: %s", glm::to_string(cameraPos).c_str());
        ImGui::Text("View Type: %s", viewStatus);
        ImGui::Text("Ortho: (f) front, (s) side, (t) top, (i) isometric");
        ImGui::Text("Perspective: (f) 1 point, (s) 2 point, (t) Birds eye, (i) Rats eye");
        ImGui::End();

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glBindVertexArray(VAO);

        glUniform3f(vColor_uniform, 0.5f, 0.5f, 0.5f);
        glDrawArrays(GL_TRIANGLES, 0, 6 * 2 * 3);
        glUniform3f(vColor_uniform, 0.0f, 0.0f, 0.0f);
        glDrawArrays(GL_LINE_STRIP, 0, 6 * 2 * 3);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Cleanup
    cleanup(window);

    return 0;
}

void createCubeObject(unsigned int &program, unsigned int &cube_VAO)
{
    glUseProgram(program);

    // Bind shader variables
    int vVertex_attrib = glGetAttribLocation(program, "vVertex");
    if (vVertex_attrib == -1)
    {
        fprintf(stderr, "Could not bind location: vVertex\n");
        exit(0);
    }

    // Cube data
    GLfloat cube_vertices[] = {10, 10, -10, -10, 10, -10, -10, -10, -10, 10, -10, -10, // Front
                               10, 10, 10,  -10, 10, 10,  -10, -10, 10,  10, -10, 10}; // Back
    GLushort cube_indices[] = {
        0, 1, 2, 0, 2, 3,     // Front
        4, 7, 5, 5, 7, 6,     // Back
        1, 6, 2, 1, 5, 6,     // Left
        0, 3, 4, 4, 7, 3,     // Right
        0, 4, 1, 4, 5, 1,     // Top
        2, 6, 3, 3, 6, 7      // Bottom
    };

    // Generate VAO object
    glGenVertexArrays(1, &cube_VAO);
    glBindVertexArray(cube_VAO);

    // Create VBOs for the VAO
    // Position information (data + format)
    int nVertices = (6 * 2) * 3; //(6 faces) * (2 triangles each) * (3 vertices each)
    GLfloat *expanded_vertices = new GLfloat[nVertices * 3];
    for (int i = 0; i < nVertices; i++)
    {
        expanded_vertices[i * 3] = cube_vertices[cube_indices[i] * 3];
        expanded_vertices[i * 3 + 1] = cube_vertices[cube_indices[i] * 3 + 1];
        expanded_vertices[i * 3 + 2] = cube_vertices[cube_indices[i] * 3 + 2];
    }
    GLuint vertex_VBO;
    glGenBuffers(1, &vertex_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_VBO);
    glBufferData(GL_ARRAY_BUFFER, nVertices * 3 * sizeof(GLfloat), expanded_vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(vVertex_attrib);
    glVertexAttribPointer(vVertex_attrib, 3, GL_FLOAT, GL_FALSE, 0, 0);
    delete[] expanded_vertices;

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0); // Unbind the VAO to disable changes outside this function.
}

void setupModelTransformation(unsigned int &program)
{
    glm::mat4 S = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 2.0f, 1.0f));
    glm::mat4 T = glm::translate(glm::mat4(1.0f), cubePos);
    modelT = T * S;

    glUseProgram(program);
    vModel_uniform = glGetUniformLocation(program, "vModel");
    if (vModel_uniform == -1)
    {
        fprintf(stderr, "Could not bind location: vModel\n");
        exit(0);
    }
    glUniformMatrix4fv(vModel_uniform, 1, GL_FALSE, glm::value_ptr(modelT));
}

void setupViewTransformation(unsigned int &program)
{
    viewT = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    glUseProgram(program);
    vView_uniform = glGetUniformLocation(program, "vView");
    if (vView_uniform == -1)
    {
        fprintf(stderr, "Could not bind location: vView\n");
        exit(0);
    }
    glUniformMatrix4fv(vView_uniform, 1, GL_FALSE, glm::value_ptr(viewT));
}

void setupProjectionTransformation(unsigned int &program)
{
    glUseProgram(program);
    vProjection_uniform = glGetUniformLocation(program, "vProjection");
    if (vProjection_uniform == -1)
    {
        fprintf(stderr, "Could not bind location: vProjection\n");
        exit(0);
    }
    glUniformMatrix4fv(vProjection_uniform, 1, GL_FALSE, glm::value_ptr(projectionT));
}

