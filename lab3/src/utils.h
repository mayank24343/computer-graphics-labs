#ifndef LAB3_UTILS_H
#define LAB3_UTILS_H

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

int openGLInit();
   
const char * setGLSLVersion();
GLuint createShader(const char* filename, GLenum type);
unsigned int createProgram(const char *vshader_filename, const char* fshader_filename);
char * getShaderCode(const char*);

// Shuts down ImGui and GLFW.
void cleanup(GLFWwindow*);
// Displays controls, builds the model matrix, and uploads it to OpenGL.
void showOptionsDialog(unsigned int& program, float&, float&, float&, float&, float&, float&, float&, glm::mat4&, float&, bool&);
GLFWwindow* setupWindow(int, int);

#endif
