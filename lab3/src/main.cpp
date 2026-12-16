// dear imgui: standalone example application for GLFW + OpenGL 3, using programmable pipeline
// If you are new to dear imgui, see examples/README.txt and documentation at the top of imgui.cpp.
// (GLFW is a cross-platform general purpose library for handling windows, inputs, OpenGL/Vulkan/Metal graphics context creation, etc.)

#include "utils.h"

static const GLfloat vertices[] = {
    // Left Face
    -0.25f,-0.25f,-0.25f, // triangle 1 : begin
    -0.25f,-0.25f, 0.25f,
    -0.25f, 0.25f, 0.25f, // triangle 1 : end

    // Back Face
    0.25f, 0.25f,-0.25f, // triangle 2 : begin
    -0.25f,-0.25f,-0.25f,
    -0.25f, 0.25f,-0.25f, // triangle 2 : end

    // Bottom Face
    0.25f,-0.25f, 0.25f, // triangle 3 : begin
    -0.25f,-0.25f,-0.25f,
    0.25f,-0.25f,-0.25f, // triangle 3 : end

    // Back Face
    0.25f, 0.25f,-0.25f, // triangle 4 : begin
    0.25f,-0.25f,-0.25f,
    -0.25f,-0.25f,-0.25f, // triangle 4 : end

    // Left Face
    -0.25f,-0.25f,-0.25f, // triangle 5 : begin
    -0.25f, 0.25f, 0.25f,
    -0.25f, 0.25f,-0.25f, // triangle 5 : end

    // Bottom Face
    0.25f,-0.25f, 0.25f, // triangle 6 : begin
    -0.25f,-0.25f, 0.25f,
    -0.25f,-0.25f,-0.25f, // triangle 6 : end

    // Front Face
    -0.25f, 0.25f, 0.25f, // triangle 7 : begin
    -0.25f,-0.25f, 0.25f,
    0.25f,-0.25f, 0.25f, // triangle 7 : end

    // Right Face
    0.25f, 0.25f, 0.25f, // triangle 8 : begin
    0.25f,-0.25f,-0.25f,
    0.25f, 0.25f,-0.25f, // triangle 8 : end

    // Right Face
    0.25f,-0.25f,-0.25f, // triangle 9 : begin
    0.25f, 0.25f, 0.25f,
    0.25f,-0.25f, 0.25f, // triangle 9 : end

    // Top Face
    0.25f, 0.25f, 0.25f, // triangle 10 : begin
    0.25f, 0.25f,-0.25f,
    -0.25f, 0.25f,-0.25f, // triangle 10 : end

    // Top Face
    0.25f, 0.25f, 0.25f, // triangle 11 : begin
    -0.25f, 0.25f,-0.25f,
    -0.25f, 0.25f, 0.25f, // triangle 11 : end

    // Front Face
    0.25f, 0.25f, 0.25f, // triangle 12 : begin
    -0.25f, 0.25f, 0.25f,
    0.25f,-0.25f, 0.25f  // triangle 12 : end
};

static const GLfloat colors[] = {
    1.0f, 0.0f, 0.0f, // triangle 1, Red
    1.0f, 0.0f, 0.0f, // Left face (Red)
    1.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, // triangle 2
    0.0f, 1.0f, 0.0f, // Back face (Green)
    0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 1.0f, // triangle 3
    0.0f, 0.0f, 1.0f, // Bottom face (Blue)
    0.0f, 0.0f, 1.0f,
    0.0f, 1.0f, 0.0f, // triangle 4
    0.0f, 1.0f, 0.0f, // Back face (Green) - second triangle for this face
    0.0f, 1.0f, 0.0f,
    1.0f, 0.0f, 0.0f, // triangle 5
    1.0f, 0.0f, 0.0f, // Left face (Red) - second triangle for this face
    1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, // triangle 6
    0.0f, 0.0f, 1.0f, // Bottom face (Blue) - second triangle for this face
    0.0f, 0.0f, 1.0f,
    1.0f, 1.0f, 0.0f, // triangle 7
    1.0f, 1.0f, 0.0f, // Front face (Yellow)
    1.0f, 1.0f, 0.0f,
    0.0f, 1.0f, 1.0f, // triangle 8
    0.0f, 1.0f, 1.0f, // Right face (Cyan)
    0.0f, 1.0f, 1.0f,
    0.0f, 1.0f, 1.0f, // triangle 9
    0.0f, 1.0f, 1.0f, // Right face (Cyan) - second triangle for this face
    0.0f, 1.0f, 1.0f,
    1.0f, 0.0f, 1.0f, // triangle 10
    1.0f, 0.0f, 1.0f, // Top face (Magenta)
    1.0f, 0.0f, 1.0f,
    1.0f, 0.0f, 1.0f, // triangle 11
    1.0f, 0.0f, 1.0f, // Top face (Magenta) - second triangle for this face
    1.0f, 0.0f, 1.0f,
    1.0f, 1.0f, 0.0f, // triangle 12
    1.0f, 1.0f, 0.0f, // Front face (Yellow) - second triangle for this face
    1.0f, 1.0f, 0.0f
};


constexpr int windowWidth = 640;
constexpr int windowHeight = 640;

float t = 0.0f;
bool isPaused = false;

int main()
{
    GLFWwindow* window = setupWindow(windowWidth, windowHeight);
    if (window == nullptr)
        return -1;

    const ImVec4 clearColor(0.45f, 0.55f, 0.60f, 1.00f);

    unsigned int shaderProgram = createProgram("./shaders/vshader.vs", "./shaders/fshader.fs");
    if (shaderProgram == 0) {
        cleanup(window);
        return -1;
    }
    glUseProgram(shaderProgram);


    // This matrix is rebuilt every frame from the current ImGui values.
    glm::mat4 m = glm::mat4(1.0f);

    // These variables store the transformation values controlled by ImGui.
    float transX = 0.0f;
    float transY = 0.0f;
    float transZ = 0.0f;
    float scale = 0.2f;
    float alpha = 0.0f, beta = 0.0f, gamma = 0.0f;

    // Store cube positions and colors in separate GPU buffers.
    GLuint points_vbo;
    glGenBuffers( 1, &points_vbo );
    glBindBuffer( GL_ARRAY_BUFFER, points_vbo );
    glBufferData( GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW );

    GLuint colours_vbo;
    glGenBuffers( 1, &colours_vbo );
    glBindBuffer( GL_ARRAY_BUFFER, colours_vbo );
    glBufferData( GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW );

    // The VAO remembers how the position and color buffers are interpreted.
    GLuint VAO;
    glGenVertexArrays( 1, &VAO );
    glBindVertexArray( VAO );
    glBindBuffer( GL_ARRAY_BUFFER, points_vbo );
    glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 0, NULL );
    glBindBuffer( GL_ARRAY_BUFFER, colours_vbo );
    glVertexAttribPointer( 1, 3, GL_FLOAT, GL_FALSE, 0, NULL );
    glEnableVertexAttribArray( 0 );
    glEnableVertexAttribArray( 1 );
    

    
    // Hide back-facing triangles so the cube is rendered more clearly.
    glEnable( GL_CULL_FACE );
    glCullFace( GL_BACK );      // cull back face
    glFrontFace( GL_CW );           // GL_CCW for counter clock-wise
    // Main loop: process input, update the matrix, and render the cube.
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        glUseProgram(shaderProgram);

        // ImGui updates the values and uploads the resulting matrix.
        showOptionsDialog(shaderProgram, transX, transY, transZ, alpha, beta, gamma, scale, m, t, isPaused);

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
        glClear(GL_COLOR_BUFFER_BIT);


        // The vertex shader applies the uploaded matrix to every vertex.
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, sizeof(vertices) / (3 * sizeof(GLfloat)));


        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);

    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &points_vbo);
    glDeleteBuffers(1, &colours_vbo);
    glDeleteProgram(shaderProgram);
    cleanup(window);

    return 0;
}

