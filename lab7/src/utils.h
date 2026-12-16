#ifndef UTILS_H
#define UTILS_H

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

int openGLInit();
const char* setGLSLVersion();
GLuint createShader(const char* filename, GLenum type);
unsigned int createProgram(const char* vshader_filename, const char* fshader_filename);
char* getShaderCode(const char* filename);
void cleanup(GLFWwindow* window);
GLFWwindow* setupWindow(int width, int height);

#endif // UTILS_H
