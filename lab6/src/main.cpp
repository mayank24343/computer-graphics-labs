/**
 * @file main.cpp
 * @brief Ray Tracing - Object Intersection & OpenGL Visualization
 *
 * 1. Shape abstract class with Triangle and Sphere derived classes.
 * 2. Ray class taking camera center to setup perspective rays.
 * 3. Single ray_intersection function intersecting with all objects in path.
 * 4. Add 3D intersection points to vector array -> upload to VBO.
 * 5. By default: displays boundaries of triangle and sphere.
 * 6. After ray intersection: points appear inside the boundaries.
 */

#include "utils.h"
#include "ray.h"
#include "shape.h"

#include <iostream>
#include <vector>
#include <cmath>

// Global settings & matrices
int screen_width = 800, screen_height = 800;
GLint vModel_uniform, vView_uniform, vProjection_uniform;
GLint uniformColor_uniform, useVertexColor_uniform;
glm::mat4 modelT(1.0f), viewT(1.0f), projectionT(1.0f);
glm::vec3 cameraPos(0.0f, 0.0f, 4.2f);
glm::vec3 cameraTarget(0.0f, 0.0f, 0.0f);
glm::vec3 cameraUp(0.0f, 1.0f, 0.0f);

// Mouse drag rotation state
double oldX = 0.0, oldY = 0.0, currentX = 0.0, currentY = 0.0;
bool isDragging = false;

// Scene Shapes: Sphere at z = 0.0f (extends z in [-1.2, 1.2]), Triangle placed completely behind it at z = -1.5f
// Triangle vertices v0, v1, v2
glm::vec3 v0 = glm::vec3(-2.6f, -1.3f, -1.5f);
glm::vec3 v1 = glm::vec3(-0.05f, -1.3f, -1.5f);
glm::vec3 v2 = glm::vec3(-1.2f,   1.6f, -1.5f);
Triangle triangle(v0, v1, v2); // Triangle object in scene

// Sphere center and radius
glm::vec3 sphereCenter = glm::vec3(0.5f, 0.0f, 0.0f);
float sphereRadius = 1.2f;
Sphere sphere(sphereCenter, sphereRadius); // Sphere object in scene

// Scene objects
std::vector<Shape*> objects = { &triangle, &sphere };

// OpenGL VAO and VBO buffers
GLuint triangleVAO = 0, triangleVBO = 0;
int triangleLineCount = 0;

GLuint sphereVAO = 0, sphereVBO = 0;
int sphereLineCount = 0;

GLuint pointsVAO = 0, pointsVBO = 0;

// Vector array to store 3D intersection points
std::vector<glm::vec3> intersection_points;

/**
 * @brief Single ray intersection function.
 * 
 * Takes the camera center and all objects in the scene.
 * 1. Sets up perspective rays from the camera center.
 * 2. Checks intersection with all objects coming in each ray's path.
 * 3. Appends all 3D intersection points to the vector array.
 */
void ray_intersection(
    const glm::vec3& cameraCenter,
    const std::vector<Shape*>& sceneObjects,
    std::vector<glm::vec3>& outPoints
) {
    outPoints.clear();

    // Image plane setup for perspective projection
    float d = 1.0f; // distance to image plane
    float halfFov = std::tan(glm::radians(28.0f));
    float left = -halfFov, right = halfFov;
    float bottom = -halfFov, top = halfFov;
    int nx = 120, ny = 120; // 120x120 ray grid

    // Setup perspective rays from camera center
    std::vector<Ray> rays = Ray::setupPerspectiveRays(
        cameraCenter, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f),
        d, left, right, bottom, top, nx, ny
    );

    // Intersect each ray with all objects coming in its path
    for (const Ray& ray : rays) {
        float closest_t = 1e9f;
        glm::vec3 closest_hitPoint;
        bool hit = false;

        for (const Shape* obj : sceneObjects) {
            float t;
            glm::vec3 hp;
            if (obj->intersect(ray, t, hp)) {
                if (t > 1e-4f && t < closest_t) {
                    closest_t = t;
                    closest_hitPoint = hp;
                    hit = true;
                }
            }
        }

        // Add 3D intersection point to vector array
        if (hit) {
            outPoints.push_back(closest_hitPoint);
        }
    }
}

void setupBuffers() {
    // 1. Triangle boundary buffer
    std::vector<glm::vec3> triLines = triangle.getBoundary();
    triangleLineCount = triLines.size();
    glGenVertexArrays(1, &triangleVAO);
    glBindVertexArray(triangleVAO);
    glGenBuffers(1, &triangleVBO);
    glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);
    glBufferData(GL_ARRAY_BUFFER, triLines.size() * sizeof(glm::vec3), triLines.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    // 2. Sphere boundary buffer
    std::vector<glm::vec3> sphLines = sphere.getBoundary();
    sphereLineCount = sphLines.size();
    glGenVertexArrays(1, &sphereVAO);
    glBindVertexArray(sphereVAO);
    glGenBuffers(1, &sphereVBO);
    glBindBuffer(GL_ARRAY_BUFFER, sphereVBO);
    glBufferData(GL_ARRAY_BUFFER, sphLines.size() * sizeof(glm::vec3), sphLines.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    // 3. 3D Intersection Points buffer (VBO)
    glGenVertexArrays(1, &pointsVAO);
    glBindVertexArray(pointsVAO);
    glGenBuffers(1, &pointsVBO);
    glBindBuffer(GL_ARRAY_BUFFER, pointsVBO);
    // Upload vector array of intersection points to VBO
    glBufferData(GL_ARRAY_BUFFER, intersection_points.size() * sizeof(glm::vec3),
                 intersection_points.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glBindVertexArray(0);
}

glm::vec3 getTrackBallVector(double x, double y) {
    glm::vec3 p = glm::vec3(2.0 * x / screen_width - 1.0, 2.0 * y / screen_height - 1.0, 0.0);
    p.y = -p.y;
    float mag2 = p.x * p.x + p.y * p.y;
    if (mag2 <= 1.0f)
        p.z = std::sqrt(1.0f - mag2);
    else
        p = glm::normalize(p);
    return p;
}

int main() {
    GLFWwindow* window = setupWindow(screen_width, screen_height);

    unsigned int shaderProgram = createProgram("./shaders/vshader.vs", "./shaders/fshader.fs");
    glUseProgram(shaderProgram);

    vModel_uniform = glGetUniformLocation(shaderProgram, "vModel");
    vView_uniform = glGetUniformLocation(shaderProgram, "vView");
    vProjection_uniform = glGetUniformLocation(shaderProgram, "vProjection");
    uniformColor_uniform = glGetUniformLocation(shaderProgram, "uniformColor");
    useVertexColor_uniform = glGetUniformLocation(shaderProgram, "useVertexColor");

    viewT = glm::lookAt(cameraPos, cameraTarget, cameraUp);
    projectionT = glm::perspective(glm::radians(56.0f), (GLfloat)screen_width / (GLfloat)screen_height, 0.1f, 100.0f);

    glUniformMatrix4fv(vModel_uniform, 1, GL_FALSE, glm::value_ptr(modelT));
    glUniformMatrix4fv(vView_uniform, 1, GL_FALSE, glm::value_ptr(viewT));
    glUniformMatrix4fv(vProjection_uniform, 1, GL_FALSE, glm::value_ptr(projectionT));

    // Call the single ray_intersection function to intersect with objects in path
    // If intersect() is empty or returns false, intersection_points is empty -> only boundaries show
    ray_intersection(cameraPos, objects, intersection_points);

    // Setup OpenGL VBOs (boundaries and intersection points)
    setupBuffers();

    std::cout << "Loaded " << intersection_points.size() << " intersection points.\n";
    if (intersection_points.empty()) {
        std::cout << "Default mode: Showing boundaries only. (Implement intersect() to see points).\n";
    }

    int prevLeftButtonState = GLFW_RELEASE;

    // Render loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // 3D Camera rotation by mouse dragging
        int leftButtonState = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        if (leftButtonState == GLFW_PRESS && prevLeftButtonState == GLFW_RELEASE) {
            isDragging = true;
            currentX = oldX = x;
            currentY = oldY = y;
        } else if (leftButtonState == GLFW_PRESS && prevLeftButtonState == GLFW_PRESS) {
            currentX = x;
            currentY = y;
        } else if (leftButtonState == GLFW_RELEASE && prevLeftButtonState == GLFW_PRESS) {
            isDragging = false;
        }

        if (isDragging && (currentX != oldX || currentY != oldY)) {
            glm::vec3 va = getTrackBallVector(oldX, oldY);
            glm::vec3 vb = getTrackBallVector(currentX, currentY);
            float angle = std::acos(glm::clamp(glm::dot(va, vb), -1.0f, 1.0f));
            glm::vec3 axis_in_camera = glm::cross(va, vb);
            glm::vec3 axis_in_world = glm::inverse(glm::mat3(viewT)) * axis_in_camera;
            if (glm::length(axis_in_world) > 1e-4f) {
                glm::mat3 rot = glm::mat3(glm::rotate(glm::mat4(1.0f), angle, glm::normalize(axis_in_world)));
                cameraPos = cameraTarget + rot * (cameraPos - cameraTarget);
                cameraUp = glm::normalize(rot * cameraUp);
                viewT = glm::lookAt(cameraPos, cameraTarget, cameraUp);
            }
            oldX = currentX;
            oldY = currentY;
        }
        prevLeftButtonState = leftButtonState;

        // Clear screen
        glClearColor(0.08f, 0.10f, 0.14f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(vView_uniform, 1, GL_FALSE, glm::value_ptr(viewT));
        glUniform1i(useVertexColor_uniform, 0);

        // 1. ALWAYS DISPLAY DEFAULT BOUNDARIES
        // Triangle boundary (Cyan outline)
        glLineWidth(2.5f);
        glUniform3f(uniformColor_uniform, 0.0f, 0.9f, 1.0f);
        glBindVertexArray(triangleVAO);
        glDrawArrays(GL_LINES, 0, triangleLineCount);

        // Sphere boundary (Yellow wireframe circles)
        glLineWidth(1.5f);
        glUniform3f(uniformColor_uniform, 1.0f, 0.85f, 0.15f);
        glBindVertexArray(sphereVAO);
        glDrawArrays(GL_LINES, 0, sphereLineCount);

        // 2. DISPLAY INTERSECTION POINTS INSIDE BOUNDARY (IF ANY)
        if (!intersection_points.empty()) {
            glPointSize(4.0f);
            glUniform3f(uniformColor_uniform, 1.0f, 0.45f, 0.2f); // Coral/Orange points
            glBindVertexArray(pointsVAO);
            glDrawArrays(GL_POINTS, 0, intersection_points.size());
        }

        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }

    cleanup(window);
    return 0;
}
