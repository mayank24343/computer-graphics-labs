#include <GL/glew.h>

void printLog(GLuint object);
GLuint createShader(const char* filename, GLenum type);
char* getShaderCode(const char* filename);
unsigned int createProgram(const char *vshader_filename, const char* fshader_filename);
