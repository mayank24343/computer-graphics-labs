
/*
 * @file main.cpp
 * @brief This code loads the .OBJ mesh, passes vertices, normals,
 * eye normal and light position to shader
 */

#include "utils.h"

#include <cstdio>
#include <vector>

//Globals
int screen_width = 800, screen_height = 800;
GLint vModel_uniform, vView_uniform, vProjection_uniform;
GLint lpos_world_uniform, eye_normal_uniform, shading_mode_uniform;
glm::mat4 modelT, viewT, projectionT;
glm::vec3 cameraPos, cameraTarget, cameraUp;

double oldX, oldY, currentX, currentY;
bool isDragging=false;

void createSphereObject(unsigned int &); 

void setupModelTransformation(unsigned int &);
void setupViewTransformation(unsigned int &);
void setupProjectionTransformation(unsigned int &);
glm::vec3 getTrackBallVector(double x, double y);

// NEW: VAOs and counts for both shading models
GLuint gouraud_VAO, flat_VAO;
int gouraud_index_count;
int flat_vertex_count;


int main()
{   
    // Setup window
    GLFWwindow *window = setupWindow(screen_width, screen_height);
    ImVec4 clearColor = ImVec4(0.8f, 0.8f, 0.8f, 1.00f);

    unsigned int shaderProgram = createProgram("./shaders/vshader.vs", "./shaders/fshader.fs");
    
    //Get handle to light position variable in shader
    lpos_world_uniform = glGetUniformLocation(shaderProgram, "lpos_world");
    if(lpos_world_uniform == -1){
        fprintf(stderr, "Could not bind location: lpos_world\n");
    }

    //Get handle to eye normal variable in shader
    eye_normal_uniform = glGetUniformLocation(shaderProgram, "eye_normal");
    if(eye_normal_uniform == -1){
        fprintf(stderr, "Could not bind location: eye_normal. Specular Lighting Switched Off.\n");
    }

    shading_mode_uniform = glGetUniformLocation(shaderProgram, "shadingMode");
    if(shading_mode_uniform == -1){
        fprintf(stderr, "Could not bind location: shadingMode\n");
    }

    setupModelTransformation(shaderProgram);
    setupViewTransformation(shaderProgram);
    setupProjectionTransformation(shaderProgram);

    createSphereObject(shaderProgram);

    oldX = oldY = currentX = currentY = 0.0;
    int prevLeftButtonState = GLFW_RELEASE;
    int mode = 2;        // 0 for manual drag, 1 for auto rotate, 2 for camera rotate by dragging
    int shadingMode = 1; // 0 = flat, 1 = Gouraud (default)

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Get current mouse position
        int leftButtonState = glfwGetMouseButton(window,GLFW_MOUSE_BUTTON_LEFT);
        double x,y;
        glfwGetCursorPos(window,&x,&y);
        if(leftButtonState == GLFW_PRESS && prevLeftButtonState == GLFW_RELEASE){
            isDragging = true;
            currentX = oldX = x;
            currentY = oldY = y;
        }
        else if(leftButtonState == GLFW_PRESS && prevLeftButtonState == GLFW_PRESS){
            currentX = x;
            currentY = y;
        }
        else if(leftButtonState == GLFW_RELEASE && prevLeftButtonState == GLFW_PRESS){
            isDragging = false;
        }

        // Rotate based on mouse drag movement
        float angle = 0.0f;
        prevLeftButtonState = leftButtonState;
        glUseProgram(shaderProgram);
        if (mode == 0) {
            if (isDragging && (currentX != oldX || currentY != oldY)) {
                // Drag rotation
                glm::vec3 va = getTrackBallVector(oldX, oldY);
                glm::vec3 vb = getTrackBallVector(currentX, currentY);

                angle = acos(glm::clamp(glm::dot(va, vb), -1.0f, 1.0f));
                glm::vec3 axis_in_camera_coord = glm::cross(va, vb);
                glm::mat3 camera2object = glm::inverse(glm::mat3(viewT*modelT));
                glm::vec3 axis_in_object_coord = camera2object * axis_in_camera_coord;
                modelT = glm::rotate(modelT, angle, axis_in_object_coord);
                glUniformMatrix4fv(vModel_uniform, 1, GL_FALSE, glm::value_ptr(modelT));

                oldX = currentX;
                oldY = currentY;
            }
        } else if (mode == 1) {
            // Autorotation
            angle += 0.02f;
            modelT = glm::rotate(modelT, angle, glm::vec3(0.0, 1.0, 0.0));
            glUniformMatrix4fv(vModel_uniform, 1, GL_FALSE, glm::value_ptr(modelT));
        } else if (mode == 2) {
            // Camera rotation
            if (isDragging && (currentX != oldX || currentY != oldY)) {
                glm::vec3 va = getTrackBallVector(oldX, oldY);
                glm::vec3 vb = getTrackBallVector(currentX, currentY);

                angle = acos(glm::clamp(glm::dot(va, vb), -1.0f, 1.0f));
                glm::vec3 axis_in_camera_coord = glm::cross(va, vb);
                glm::vec3 axis_in_world_coord = glm::inverse(glm::mat3(viewT)) * axis_in_camera_coord;
                glm::mat3 cameraRotation = glm::mat3(glm::rotate(
                    glm::mat4(1.0f), angle, axis_in_world_coord));
                cameraPos = cameraTarget + cameraRotation * (cameraPos - cameraTarget);
                cameraUp = glm::normalize(cameraRotation * cameraUp);
                viewT = glm::lookAt(cameraPos, cameraTarget, cameraUp);
                glUniformMatrix4fv(vView_uniform, 1, GL_FALSE, glm::value_ptr(viewT));

                oldX = currentX;
                oldY = currentY;
            }
        }
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Shading");
        ImGui::RadioButton("Flat", &shadingMode, 0);
        ImGui::RadioButton("Gouraud", &shadingMode, 1);
        ImGui::RadioButton("Phong", &shadingMode, 2);
        ImGui::End();

        glUniform3f(lpos_world_uniform, -50.0f, 500.0f, 30.0f);
        glUniform3fv(eye_normal_uniform, 1, glm::value_ptr(cameraPos));
        glUniform1i(shading_mode_uniform, shadingMode);

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Bind the correct VAO and use the correct draw call based on shadingMode
        if (shadingMode == 1 || shadingMode == 2) { // Phong/Gouraud Shading
            glBindVertexArray(gouraud_VAO);
            glDrawElements(GL_TRIANGLES, gouraud_index_count, GL_UNSIGNED_SHORT, 0);
        } 
        else { // Flat Shading
            glBindVertexArray(flat_VAO);
            glDrawArrays(GL_TRIANGLES, 0, flat_vertex_count);
        }
        glBindVertexArray(0); // Unbind the VAO

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Cleanup
    cleanup(window);
}

void setupModelTransformation(unsigned int &program)
{
    //Modelling transformations (Model -> World coordinates)
    modelT = glm::translate(glm::mat4(1.0f), glm::vec3(0.0, 0.0, 0.0));//Model coordinates are the world coordinates

    //Pass on the modelling matrix to the vertex shader
    glUseProgram(program);
    vModel_uniform = glGetUniformLocation(program, "vModel");
    if(vModel_uniform == -1){
        fprintf(stderr, "Could not bind location: vModel\n");
        exit(0);
    }
    glUniformMatrix4fv(vModel_uniform, 1, GL_FALSE, glm::value_ptr(modelT));
}


void setupViewTransformation(unsigned int &program)
{
    //Viewing transformations (World -> Camera coordinates
    //Camera at (40, 20, 40)  in a right handed coordinate system
    cameraPos = glm::vec3(40.0f, 20.0f, 40.0f);
    cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    viewT = glm::lookAt(cameraPos, cameraTarget, cameraUp);

    //Pass-on the viewing matrix to the vertex shader
    glUseProgram(program);
    vView_uniform = glGetUniformLocation(program, "vView");
    if(vView_uniform == -1){
        fprintf(stderr, "Could not bind location: vView\n");
        exit(0);
    }
    glUniformMatrix4fv(vView_uniform, 1, GL_FALSE, glm::value_ptr(viewT));
}

void setupProjectionTransformation(unsigned int &program)
{
    //Projection transformation
    projectionT = glm::perspective(45.0f, (GLfloat)screen_width/(GLfloat)screen_height, 0.1f, 1000.0f);

    //Pass on the projection matrix to the vertex shader
    glUseProgram(program);
    vProjection_uniform = glGetUniformLocation(program, "vProjection");
    if(vProjection_uniform == -1){
        fprintf(stderr, "Could not bind location: vProjection\n");
        exit(0);
    }
    glUniformMatrix4fv(vProjection_uniform, 1, GL_FALSE, glm::value_ptr(projectionT));
}

glm::vec3 getTrackBallVector(double x, double y)
{
    glm::vec3 p = glm::vec3(2.0*x/screen_width - 1.0, 2.0*y/screen_height - 1.0, 0.0); //Normalize to [-1, +1]
    p.y = -p.y; //Invert Y since screen coordinate and OpenGL coordinates have different Y directions.

    float mag2 = p.x*p.x + p.y*p.y;
    if(mag2 <= 1.0f)
        p.z = sqrtf(1.0f - mag2);
    else
        p = glm::normalize(p); //Nearest point, close to the sides of the trackball
    return p;
}

void createSphereObject(unsigned int &program){
    glUseProgram(program);

	//Bind shader variables
	GLint vVertex_attrib = glGetAttribLocation(program, "vVertex");
	if(vVertex_attrib == -1) {
		fprintf(stderr, "Could not bind location: vVertex\n");
		exit(0);
	}
	GLint vNormal_attrib = glGetAttribLocation(program, "vNormal");
	if(vNormal_attrib == -1) {
		fprintf(stderr, "Could not bind location: vNormal\n");
		exit(0);
	}

	//Sphere data generation
    #define DELTA_ANGLE 5
	int nTheta = 180/DELTA_ANGLE + 1;
	int nPhi = 360/DELTA_ANGLE + 1;
	
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> gouraud_normals; // Per-vertex normals
    float radius = 20.0f;

	for (int j = 0; j<nTheta; j++) {
		for(int i=0; i<nPhi; i++) {
			float theta = float(j*DELTA_ANGLE)*M_PI/180.0;
			float phi = float(i*DELTA_ANGLE)*M_PI/180.0;
			float x = sinf(theta)*cosf(phi);
			float y = sinf(theta)*sinf(phi);
			float z = cos(theta);
            // For a sphere centered at the origin, the normal is just the normalized position
			gouraud_normals.push_back(glm::vec3(x, y, z));
			vertices.push_back(glm::vec3(radius*x, radius*y, radius*z));
		}
    }

	//Generate index array
	std::vector<GLushort> indices;
	for(int j=0; j<(nTheta-1); j++) {
		for(int i=0; i<(nPhi-1); i++) {
			indices.push_back(i + j*nPhi);
			indices.push_back(i + (j+1)*nPhi);
			indices.push_back(i + 1 + j*nPhi);

			indices.push_back(i + 1 + j*nPhi);
			indices.push_back(i + (j+1)*nPhi);
			indices.push_back(i + 1 + (j+1)*nPhi);
		}
    }
    gouraud_index_count = indices.size();

    // --- 1. SETUP FOR GOURAUD SHADING (PER-VERTEX NORMALS) ---
    glGenVertexArrays(1, &gouraud_VAO);
    glBindVertexArray(gouraud_VAO);

    GLuint gouraud_vertex_VBO, gouraud_normal_VBO, indices_IBO;
	glGenBuffers(1, &gouraud_vertex_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, gouraud_vertex_VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(vVertex_attrib);
    glVertexAttribPointer(vVertex_attrib, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glGenBuffers(1, &gouraud_normal_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, gouraud_normal_VBO);
	glBufferData(GL_ARRAY_BUFFER, gouraud_normals.size() * sizeof(glm::vec3), gouraud_normals.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(vNormal_attrib);
    glVertexAttribPointer(vNormal_attrib, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glGenBuffers(1, &indices_IBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indices_IBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLushort), indices.data(), GL_STATIC_DRAW);


    // --- 2. SETUP FOR FLAT SHADING (PER-FACE NORMALS) ---
    // We "un-index" the data by duplicating vertices for each triangle
    // This allows us to assign a unique face normal to each vertex of a triangle.
    std::vector<glm::vec3> flat_vertices;
    std::vector<glm::vec3> flat_normals;

    for (size_t i = 0; i < indices.size(); i += 3) {
        glm::vec3 v0 = vertices[indices[i]];
        glm::vec3 v1 = vertices[indices[i+1]];
        glm::vec3 v2 = vertices[indices[i+2]];

        // Calculate the face normal
        glm::vec3 face_normal = glm::normalize(glm::cross(v1 - v0, v2 - v0));

        // Add vertices for this triangle
        flat_vertices.push_back(v0);
        flat_vertices.push_back(v1);
        flat_vertices.push_back(v2);

        // Assign the same face normal to all three vertices
        flat_normals.push_back(face_normal);
        flat_normals.push_back(face_normal);
        flat_normals.push_back(face_normal);
    }
    flat_vertex_count = flat_vertices.size();

    glGenVertexArrays(1, &flat_VAO);
    glBindVertexArray(flat_VAO);
    
    GLuint flat_vertex_VBO, flat_normal_VBO;
    glGenBuffers(1, &flat_vertex_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, flat_vertex_VBO);
    glBufferData(GL_ARRAY_BUFFER, flat_vertices.size() * sizeof(glm::vec3), flat_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(vVertex_attrib);
    glVertexAttribPointer(vVertex_attrib, 3, GL_FLOAT, GL_FALSE, 0, 0);

    glGenBuffers(1, &flat_normal_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, flat_normal_VBO);
    glBufferData(GL_ARRAY_BUFFER, flat_normals.size() * sizeof(glm::vec3), flat_normals.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(vNormal_attrib);
    glVertexAttribPointer(vNormal_attrib, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glBindVertexArray(0);
}

