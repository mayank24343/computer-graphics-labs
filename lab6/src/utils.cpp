/**
 * @file utils.cpp
 * @brief Initializes OpenGL rendering context, sets up GLFW window, shaders, and ImGui.
 */

#include "utils.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>

void cleanup(GLFWwindow* window) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}

void printLog(GLuint object) {
    GLint log_length = 0;
    if (glIsShader(object))
        glGetShaderiv(object, GL_INFO_LOG_LENGTH, &log_length);
    else if (glIsProgram(object))
        glGetProgramiv(object, GL_INFO_LOG_LENGTH, &log_length);
    else {
        fprintf(stderr, "printlog: Not a shader or a program\n");
        return;
    }

    char* log = (char*)malloc(log_length);

    if (glIsShader(object))
        glGetShaderInfoLog(object, log_length, NULL, log);
    else if (glIsProgram(object))
        glGetProgramInfoLog(object, log_length, NULL, log);

    fprintf(stderr, "%s", log);
    free(log);
}

GLuint createShader(const char* filename, GLenum type) {
    const GLchar* source = getShaderCode(filename);
    if (source == NULL) {
        fprintf(stderr, "Error opening %s: ", filename);
        perror("");
        return 0;
    }
    GLuint res = glCreateShader(type);
    glShaderSource(res, 1, &source, NULL);
    free((void*)source);

    glCompileShader(res);
    GLint compile_ok = GL_FALSE;
    glGetShaderiv(res, GL_COMPILE_STATUS, &compile_ok);
    if (compile_ok == GL_FALSE) {
        fprintf(stderr, "%s:\n", filename);
        printLog(res);
        glDeleteShader(res);
        return 0;
    }

    return res;
}

const char* setGLSLVersion() {
#if __APPLE__
    const char* glsl_version = "#version 150";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
    return glsl_version;
}

int openGLInit() {
    glewExperimental = GL_TRUE;
    GLenum glew_status = glewInit();
    if (glew_status != GLEW_OK) {
        const GLubyte* version = glGetString(GL_VERSION);
        if (version == nullptr) {
            fprintf(stderr, "Failed to initialize GLEW: %s\n", glewGetErrorString(glew_status));
            exit(1);
        }
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPointSize(5.0f);
    glLineWidth(2.0f);
    glEnable(GL_PROGRAM_POINT_SIZE);

    return 0;
}

unsigned int createProgram(const char* vshader_filename, const char* fshader_filename) {
    GLuint vs, fs;
    if ((vs = createShader(vshader_filename, GL_VERTEX_SHADER)) == 0) return 0;
    if ((fs = createShader(fshader_filename, GL_FRAGMENT_SHADER)) == 0) return 0;

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    GLint link_ok;
    glGetProgramiv(program, GL_LINK_STATUS, &link_ok);
    if (!link_ok) {
        std::cerr << "Shader program linking error: " << std::endl;
        printLog(program);
        glDeleteShader(vs);
        glDeleteShader(fs);
        glDeleteProgram(program);
        return 0;
    }
    return program;
}

char* getShaderCode(const char* filename) {
    FILE* input = fopen(filename, "rb");
    if (input == NULL) return NULL;

    if (fseek(input, 0, SEEK_END) == -1) return NULL;
    long size = ftell(input);
    if (size == -1) return NULL;
    if (fseek(input, 0, SEEK_SET) == -1) return NULL;

    char* content = (char*)malloc((size_t)size + 1);
    if (content == NULL) return NULL;

    fread(content, 1, (size_t)size, input);
    if (ferror(input)) {
        free(content);
        fclose(input);
        return NULL;
    }

    fclose(input);
    content[size] = '\0';
    return content;
}

static void glfw_error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

GLFWwindow* setupWindow(int width, int height) {
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        exit(0);

    const char* glsl_version = setGLSLVersion();
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* window = glfwCreateWindow(width, height, "Ray Tracing: Object Intersection", NULL, NULL);
    if (window == NULL)
        exit(0);

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    openGLInit();
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    return window;
}
