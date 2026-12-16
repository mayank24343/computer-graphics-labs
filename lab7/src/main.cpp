/**
 * @file main.cpp
 * @brief Lab 7: Two-Object 3D Scene - Interleaved VAO/VBO, Shader Variables &
 * MVP Pipeline
 *
 * Course: CSE533/333 Computer Graphics (Lab 7)
 *
 * Scene:
 * - Object 1: 3D Color Cube on the left
 * - Object 2: 3D Color Pyramid on the right (TODO)
 * - Floor Grid: Ground reference
 *
 * Student Tasks:
 * 1. [Task 1]: Complete setupPyramidVAO() for Object 2 (Interleaved VAO/VBO)
 * 2. [Task 2]: Draw Object 2 in the render loop (Model matrix + VAO bind +
 * glDrawArrays)
 * 3. [Task 3]: Implement uploadViewMatrix() using your own implemented view
 * matrix code instead of glm::lookAt

 */

#include "utils.h"

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>

// ===================================================================
// Window & Shader Uniform Handles
// ===================================================================
int screen_width = 800, screen_height = 800;

GLuint shaderProgram = 0;
GLint vModel_uniform = -1;
GLint vView_uniform = -1;
GLint vProjection_uniform = -1;

// Global MVP Matrices
glm::mat4 viewT(1.0f);
glm::mat4 projectionT(1.0f);

// --- Interactive Controls (Tied to ImGui) ---
glm::vec3 cameraPos(0.0f, 2.0f, 6.0f);    // Camera eye position
glm::vec3 cameraTarget(0.0f, 0.0f, 0.0f); // Camera look-at target
glm::vec3 cameraUp(0.0f, 1.0f, 0.0f);

bool isPerspective = true; // Perspective vs Orthographic toggle

// ===================================================================
// Geometry Buffers
// ===================================================================
// Reference Ground Grid
GLuint gridVAO = 0, gridVBO = 0;
int gridVertexCount = 0;

// Object 1: 3D Cube (Reference)
GLuint cubeVAO = 0, cubeVBO = 0;
const int cubeVertexCount = 36;

// Object 2: 3D Pyramid (Exercise)
// TODO: add pyramid VAO and VBO and vertex count (18)
GLuint pyramidVAO = 0, pyramidVBO = 0;
const int pyramidVertexCount = 18;

// ===================================================================
// 1. Reference Ground Grid Setup
// ===================================================================
void createGroundGrid(GLuint &vao, GLuint &vbo, int &vertexCount) {
  std::vector<float> gridData;
  float size = 5.0f, step = 1.0f, y = -1.0f;

  for (float i = -size; i <= size; i += step) {
    gridData.insert(gridData.end(), {i, y, -size, 0.3f, 0.3f, 0.35f});
    gridData.insert(gridData.end(), {i, y, size, 0.3f, 0.3f, 0.35f});
    gridData.insert(gridData.end(), {-size, y, i, 0.3f, 0.3f, 0.35f});
    gridData.insert(gridData.end(), {size, y, i, 0.3f, 0.3f, 0.35f});
  }
  vertexCount = (int)(gridData.size() / 6);

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, gridData.size() * sizeof(float),
               gridData.data(), GL_STATIC_DRAW);

  // Position (location 0) and Color (location 1)
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

// ===================================================================
// 2. Object 1: 3D Color Cube
// ===================================================================

// clang-format off
GLfloat cubeData[] = {
    // Front Face (Blue) - Z = +0.7f
    -0.7f, -0.7f,  0.7f,    0.2f, 0.4f, 1.0f,
     0.7f, -0.7f,  0.7f,    0.2f, 0.4f, 1.0f,
     0.7f,  0.7f,  0.7f,    0.4f, 0.7f, 1.0f,
     0.7f,  0.7f,  0.7f,    0.4f, 0.7f, 1.0f,
    -0.7f,  0.7f,  0.7f,    0.4f, 0.7f, 1.0f,
    -0.7f, -0.7f,  0.7f,    0.2f, 0.4f, 1.0f,

    // Back Face (Green) - Z = -0.7f
    -0.7f, -0.7f, -0.7f,    0.2f, 0.8f, 0.3f,
    -0.7f,  0.7f, -0.7f,    0.3f, 1.0f, 0.4f,
     0.7f,  0.7f, -0.7f,    0.3f, 1.0f, 0.4f,
     0.7f,  0.7f, -0.7f,    0.3f, 1.0f, 0.4f,
     0.7f, -0.7f, -0.7f,    0.2f, 0.8f, 0.3f,
    -0.7f, -0.7f, -0.7f,    0.2f, 0.8f, 0.3f,

    // Left Face (Red) - X = -0.7f
    -0.7f,  0.7f,  0.7f,    1.0f, 0.3f, 0.2f,
    -0.7f,  0.7f, -0.7f,    1.0f, 0.2f, 0.1f,
    -0.7f, -0.7f, -0.7f,    0.9f, 0.1f, 0.1f,
    -0.7f, -0.7f, -0.7f,    0.9f, 0.1f, 0.1f,
    -0.7f, -0.7f,  0.7f,    1.0f, 0.3f, 0.2f,
    -0.7f,  0.7f,  0.7f,    1.0f, 0.3f, 0.2f,

    // Right Face (Yellow) - X = +0.7f
     0.7f,  0.7f,  0.7f,    1.0f, 0.9f, 0.2f,
     0.7f, -0.7f,  0.7f,    0.9f, 0.8f, 0.1f,
     0.7f, -0.7f, -0.7f,    0.8f, 0.7f, 0.1f,
     0.7f, -0.7f, -0.7f,    0.8f, 0.7f, 0.1f,
     0.7f,  0.7f, -0.7f,    1.0f, 0.9f, 0.2f,
     0.7f,  0.7f,  0.7f,    1.0f, 0.9f, 0.2f,

    // Top Face (Magenta) - Y = +0.7f
    -0.7f,  0.7f, -0.7f,    0.8f, 0.2f, 0.9f,
    -0.7f,  0.7f,  0.7f,    0.9f, 0.3f, 1.0f,
     0.7f,  0.7f,  0.7f,    0.9f, 0.3f, 1.0f,
     0.7f,  0.7f,  0.7f,    0.9f, 0.3f, 1.0f,
     0.7f,  0.7f, -0.7f,    0.8f, 0.2f, 0.9f,
    -0.7f,  0.7f, -0.7f,    0.8f, 0.2f, 0.9f,

    // Bottom Face (Cyan) - Y = -0.7f
    -0.7f, -0.7f, -0.7f,    0.1f, 0.8f, 0.9f,
     0.7f, -0.7f, -0.7f,    0.1f, 0.8f, 0.9f,
     0.7f, -0.7f,  0.7f,    0.2f, 0.9f, 1.0f,
     0.7f, -0.7f,  0.7f,    0.2f, 0.9f, 1.0f,
    -0.7f, -0.7f,  0.7f,    0.2f, 0.9f, 1.0f,
    -0.7f, -0.7f, -0.7f,    0.1f, 0.8f, 0.9f
};
// clang-format on

// Example: Interleaved VAO/VBO configuration for the 3D Cube:
//- 1 Buffer contains both Position (XYZ) and Color (RGB).
//- Stride = 6 * sizeof(float) = 24 bytes.
//- Position Offset = 0 bytes.
//- Color Offset = 3 * sizeof(float) = 12 bytes.

void setupCubeVAO(GLuint &vao, GLuint &vbo) {
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cubeData), cubeData, GL_STATIC_DRAW);

  GLsizei stride = 6 * sizeof(float);

  // Attribute 0: Position
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
  glEnableVertexAttribArray(0);

  // Attribute 1: Color
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

// ===================================================================
// 3. Object 2: 3D Color Pyramid (Exercise)
// ===================================================================
// clang-format off
GLfloat pyramidData[] = {
    // Front Face (Apex Red, Bottom Corners Green and Blue)
     0.0f,  1.0f,  0.0f,    1.0f, 0.1f, 0.1f,
    -0.8f, -0.7f,  0.8f,    0.1f, 1.0f, 0.2f,
     0.8f, -0.7f,  0.8f,    0.1f, 0.3f, 1.0f,

    // Right Face
     0.0f,  1.0f,  0.0f,    1.0f, 0.1f, 0.1f,
     0.8f, -0.7f,  0.8f,    0.1f, 0.3f, 1.0f,
     0.8f, -0.7f, -0.8f,    1.0f, 0.9f, 0.1f,

    // Back Face
     0.0f,  1.0f,  0.0f,    1.0f, 0.1f, 0.1f,
     0.8f, -0.7f, -0.8f,    1.0f, 0.9f, 0.1f,
    -0.8f, -0.7f, -0.8f,    0.1f, 1.0f, 1.0f,

    // Left Face
     0.0f,  1.0f,  0.0f,    1.0f, 0.1f, 0.1f,
    -0.8f, -0.7f, -0.8f,    0.1f, 1.0f, 1.0f,
    -0.8f, -0.7f,  0.8f,    0.1f, 1.0f, 0.2f,

    // Base Triangle 1
    -0.8f, -0.7f,  0.8f,    0.3f, 0.3f, 0.35f,
     0.8f, -0.7f,  0.8f,    0.3f, 0.3f, 0.35f,
    -0.8f, -0.7f, -0.8f,    0.2f, 0.2f, 0.25f,

    // Base Triangle 2
     0.8f, -0.7f,  0.8f,    0.3f, 0.3f, 0.35f,
     0.8f, -0.7f, -0.8f,    0.2f, 0.2f, 0.25f,
    -0.8f, -0.7f, -0.8f,    0.2f, 0.2f, 0.25f
};
// clang-format on

void setupPyramidVAO(GLuint &vao, GLuint &vbo) {
  // -------------------------------------------------------------------
  // TODO [Task 1]: Complete the Interleaved VAO and VBO Setup for Pyramid
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidData), pyramidData, GL_STATIC_DRAW);

  GLsizei stride = 6 * sizeof(float);

  // Attribute 0: Position
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
  glEnableVertexAttribArray(0);

  // Attribute 1: Color
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

// ===================================================================
// 4. Matrix Pipeline Functions (Model, View, Projection)
// ===================================================================

// Model Matrix: Translates object to `pos` and rotates around Y-axis
void uploadModelMatrix(glm::vec3 pos, float rotY_deg) {
  glm::mat4 M = glm::mat4(1.0f);
  M = glm::translate(M, pos);
  M = glm::rotate(M, glm::radians(rotY_deg), glm::vec3(0.0f, 1.0f, 0.0f));

  glUniformMatrix4fv(vModel_uniform, 1, GL_FALSE, glm::value_ptr(M));
}

// Shared View Matrix: Camera Viewing Space
void uploadViewMatrix() {
  // TODO [Task 3]: Implement Camera View Matrix Calculation
  // Default: glm::lookAt
  viewT = glm::lookAt(cameraPos, cameraTarget,
                      cameraUp); // comment this line after your implementation

  glUniformMatrix4fv(vView_uniform, 1, GL_FALSE, glm::value_ptr(viewT));
}

// Shared Projection Matrix: Perspective vs Orthographic
void uploadProjectionMatrix() {
  float aspect = (float)screen_width / (float)screen_height;
  if (isPerspective) {
    projectionT = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
  } else {
    projectionT =
        glm::ortho(-3.5f * aspect, 3.5f * aspect, -3.5f, 3.5f, 0.1f, 100.0f);
  }
  glUniformMatrix4fv(vProjection_uniform, 1, GL_FALSE,
                     glm::value_ptr(projectionT));
}

// ===================================================================
// Main Application
// ===================================================================
int main() {
  GLFWwindow *window = setupWindow(screen_width, screen_height);
  if (!window)
    return -1;

  shaderProgram = createProgram("shaders/vshader.vs", "shaders/fshader.fs");
  if (!shaderProgram)
    return -1;
  glUseProgram(shaderProgram);

  // Uniform handles
  vModel_uniform = glGetUniformLocation(shaderProgram, "vModel");
  vView_uniform = glGetUniformLocation(shaderProgram, "vView");
  vProjection_uniform = glGetUniformLocation(shaderProgram, "vProjection");

  // Initialize Geometry Buffers
  createGroundGrid(gridVAO, gridVBO, gridVertexCount);
  setupCubeVAO(cubeVAO, cubeVBO); // Object 1: Cube (Reference)
  setupPyramidVAO(pyramidVAO, pyramidVBO); // Object 2: Pyramid (Exercise)

  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    float currentTime = (float)glfwGetTime();
    float cubeRotY = currentTime * 40.0f;    // Automatic spin
    float pyramidRotY = currentTime * 50.0f; // Automatic spin

    // -----------------------------------------------------------
    // ImGui Controls
    // -----------------------------------------------------------
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Lab 7 Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    // Perspective vs Ortho -> Controls Projection Matrix
    ImGui::Checkbox("Perspective Projection", &isPerspective);

    // TODO [Task 3]: Add sliders for camera eye position (x, y, z) if desired
    ImGui::SliderFloat("Camera Pos X", &cameraPos.x, -20.0f, 20.0f);
    ImGui::SliderFloat("Camera Pos Y", &cameraPos.y, -20.0f, 20.0f);
    ImGui::SliderFloat("Camera Pos Z", &cameraPos.z, -20.0f, 20.0f);


    ImGui::End();

    // -----------------------------------------------------------
    // Rendering Pipeline
    // -----------------------------------------------------------
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.12f, 0.13f, 0.17f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgram);

    // Upload Shared View & Projection Matrices (1 call for entire scene!)
    uploadViewMatrix();
    uploadProjectionMatrix();

    // A. Draw Floor Grid
    uploadModelMatrix(glm::vec3(0.0f), 0.0f);
    glBindVertexArray(gridVAO);
    glDrawArrays(GL_LINES, 0, gridVertexCount);

    // B. Draw Object 1: 3D Cube on the LEFT (x = -1.3)
    uploadModelMatrix(glm::vec3(-1.3f, 0.0f, 0.0f), cubeRotY);
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, cubeVertexCount);

    // TODO [Task 2]: Draw Object 2: 3D Pyramid on RIGHT
    uploadModelMatrix(glm::vec3(1.3f, 0.0f, 0.0f), pyramidRotY);
    glBindVertexArray(pyramidVAO);
    glDrawArrays(GL_TRIANGLES, 0, pyramidVertexCount);

    glBindVertexArray(0);

    // ImGui Render
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  // Cleanup
  glDeleteVertexArrays(1, &gridVAO);
  glDeleteBuffers(1, &gridVBO);
  glDeleteVertexArrays(1, &cubeVAO);
  glDeleteBuffers(1, &cubeVBO);
  // TODO [Task 1]: Delete Pyramid VAO and VBO
  glDeleteVertexArrays(1, &pyramidVAO);
  glDeleteBuffers(1, &pyramidVBO);
  glDeleteProgram(shaderProgram);

  cleanup(window);
  return 0;
}
