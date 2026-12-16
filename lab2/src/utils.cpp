#include "utils.h"
#include <cstdio>
#include <cstdlib>

void printLog(GLuint object)
{
    GLint logLength = 0;
    if (glIsShader(object)) {
        glGetShaderiv(object, GL_INFO_LOG_LENGTH, &logLength);
    } else if (glIsProgram(object)) {
        glGetProgramiv(object, GL_INFO_LOG_LENGTH, &logLength);
    } else {
        fprintf(stderr, "Cannot print log: object is not a shader or program\n");
		return;
	}

    char* log = (char*)malloc(logLength + 1);
    if (log == NULL)
        return;

    if (glIsShader(object)) {
        glGetShaderInfoLog(object, logLength, NULL, log);
    } else {
        glGetProgramInfoLog(object, logLength, NULL, log);
    }

	fprintf(stderr, "%s", log);
	free(log);
}

GLuint createShader(const char* filename, GLenum type)
{
    const GLchar* shaderSource = getShaderCode(filename);
    if (shaderSource == NULL) {
        fprintf(stderr, "Could not read shader file: %s\n", filename);
        return 0;
    }

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &shaderSource, NULL);
    free((void*)shaderSource);

    glCompileShader(shader);
    GLint compileStatus = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compileStatus);
    if (compileStatus == GL_FALSE) {
        fprintf(stderr, "Shader compilation failed for %s:\n", filename);
        printLog(shader);
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

unsigned int createProgram(const char* vertexShaderFile, const char* fragmentShaderFile)
{
    GLuint vertexShader = createShader(vertexShaderFile, GL_VERTEX_SHADER);
    if (vertexShader == 0)
        return 0;

    GLuint fragmentShader = createShader(fragmentShaderFile, GL_FRAGMENT_SHADER);
    if (fragmentShader == 0) {
        glDeleteShader(vertexShader);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint linkStatus = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);
    if (linkStatus == GL_FALSE) {
        fprintf(stderr, "Shader program linking failed:\n");
        printLog(program);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(program);
        return 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return program;
}

char* getShaderCode(const char* filename)
{
    FILE* input = fopen(filename, "rb");
    if (input == NULL)
        return NULL;

    if (fseek(input, 0, SEEK_END) == -1) {
        fclose(input);
        return NULL;
    }

    long size = ftell(input);
    if (size == -1 || fseek(input, 0, SEEK_SET) == -1) {
        fclose(input);
        return NULL;
    }

    char* content = (char*)malloc((size_t)size + 1);
    if (content == NULL) {
        fclose(input);
        return NULL;
    }

    size_t bytesRead = fread(content, 1, (size_t)size, input);
    if (bytesRead != (size_t)size) {
        free(content);
        fclose(input);
        return NULL;
    }

    fclose(input);
    content[size] = '\0';
    return content;
}


