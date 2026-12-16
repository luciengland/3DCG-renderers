#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <compile_shader_program.h>
#include <iostream>
#include <cmath>

#include "file_util.h"
#include "triangleVertices.h"
#include "roomVertices.h"
#include "screenVertices.h"
#include "floorVertices.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "load_texture.h"
#include "load_obj.h"

using namespace std;

/// load vertex and fragment shader code from GLSL files
const char *vertexShaderSource = load_file("vertex.glsl");
const char *fragmentShaderSource = load_file("fragment.glsl");

/// load vertex and fragment shader code for OBJ models
const char *modelVertexShaderSource = load_file("modelVertex.glsl");
const char *modelFragmentShaderSource = load_file("modelFragment.glsl");

const char *passthruVertexShaderSource = load_file("passthruVertex.glsl");
const char *backgroundfragmentShaderSource = load_file("backgroundFragment.glsl");
const char *foregroundfragmentShaderSource = load_file("foregroundFragment.glsl");

/// update OpenGL viewport dimensions when called w/ new framebuffer size
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    /// load vertex data from OBJ
    vector<float> duckVertices = load_obj("models/duck.obj");

    /// initialize GLFW framework
    if (!glfwInit())
    {
        std::cerr << "CRITICAL ERROR: Failed to initialize GLFW framework" << std::endl;
        return -1;
    }

    /// configure OpenGL version and compatibility settings
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    /// create 800 x 600 window
    GLFWwindow *window = glfwCreateWindow(800, 600, "CSCI 4620", NULL, NULL);

    /// check if window created successfully
    if (!window)
    {
        std::cerr << "CRITICAL ERROR: Failed to create OS Window via GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }

    /// set window as current OpenGL context
    glfwMakeContextCurrent(window);

    /// load OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "CRITICAL ERROR: GLAD failed to map system OpenGL driver pointers" << std::endl;
        return -1;
    }

    /// compile and link vertex and fragment shaders
    unsigned int shaderProgramTriangle = compileShaderProgram(vertexShaderSource, fragmentShaderSource);
    unsigned int backgroundShaderProgram = compileShaderProgram(passthruVertexShaderSource, backgroundfragmentShaderSource);
    unsigned int foregroundShaderProgram = compileShaderProgram(passthruVertexShaderSource, foregroundfragmentShaderSource);
    unsigned int modelShaderProgram = compileShaderProgram(modelVertexShaderSource, modelFragmentShaderSource);

    unsigned int crateTextureID = load_texture("./images/crate.png");
    unsigned int plantTextureID = load_texture("./images/potted_plant_64x64_claude.png");
    unsigned int handTextureID = load_texture("./images/hand_empty_64x64_claude.png");

    /// first object 
    /// create vertex array and buffer for triangle geometry
    unsigned int VAO_Triangle, VBO_Triangle;
    glGenVertexArrays(1, &VAO_Triangle);
    glGenBuffers(1, &VBO_Triangle);
    /// upload triangle vertex data to buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Triangle);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangleVertices), triangleVertices, GL_STATIC_DRAW);
    glBindVertexArray(VAO_Triangle);
    /// configure vertex position attribute (x, y, z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    /// configure texture position attribute (u, v)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    /// configure surface normal attribute (x, y, z)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    /// second object
    /// create vertex array and buffer for room geometry
    unsigned int VAO_Triangle_room, VBO_Triangle_room;
    glGenVertexArrays(1, &VAO_Triangle_room);
    glGenBuffers(1, &VBO_Triangle_room);
    /// upload room vertex data to buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Triangle_room);
    glBufferData(GL_ARRAY_BUFFER, sizeof(roomVertices), roomVertices, GL_STATIC_DRAW);
    glBindVertexArray(VAO_Triangle_room);
    /// configure vertex position attribute (x, y, z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    /// configure texture position attribute (u, v)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    /// configure surface normal attribute (x, y, z)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    /// screen object
    /// create vertex array and buffer for room geometry
    unsigned int VAO_Triangle_screen, VBO_Triangle_screen;
    glGenVertexArrays(1, &VAO_Triangle_screen);
    glGenBuffers(1, &VBO_Triangle_screen);
    /// upload room vertex data to buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO_Triangle_screen);
    glBufferData(GL_ARRAY_BUFFER, sizeof(screenVertices), screenVertices, GL_STATIC_DRAW);
    glBindVertexArray(VAO_Triangle_screen);
    /// configure texture position attribute (u, v)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)(0 * sizeof(float)));
    glEnableVertexAttribArray(0);

    /// create vertex array and buffer for duck model
    unsigned int VAO_duck, VBO_duck;
    glGenVertexArrays(1, &VAO_duck);
    glGenBuffers(1, &VBO_duck);
    /// upload duck data to buffer
    glBindVertexArray(VAO_duck);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_duck);
    glBufferData(GL_ARRAY_BUFFER, duckVertices.size() * sizeof(float), duckVertices.data(), GL_STATIC_DRAW);
    /// configure vertex position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    /// configure texture coordinate attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    /// configure vertex normal attribute
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);
    /// unbind vertex array/buffer to prevent accidental mod
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    /// create vertex array and buffer for floor geometry
    unsigned int VAO_floor, VBO_floor;
    glGenVertexArrays(1, &VAO_floor);
    glGenBuffers(1, &VBO_floor);
    /// upload floor data to buffer
    glBindVertexArray(VAO_floor);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_floor);
    glBufferData(GL_ARRAY_BUFFER, sizeof(floorVertices), floorVertices, GL_STATIC_DRAW);
    /// configure vertex position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    /// configure texture coordinate attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    /// configure vertex normal attribute
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);
    /// unbind vertex array/buffer to prevent accidental mod
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    /// get shader uniform locations for transformation matrices
    int modelToWorldPointer = glGetUniformLocation(shaderProgramTriangle, "modelToWorld");
    int worldToCameraPointer = glGetUniformLocation(shaderProgramTriangle, "worldToCamera");
    int projectionPointer = glGetUniformLocation(shaderProgramTriangle, "projection");
    int toClippingSpacePointer = glGetUniformLocation(shaderProgramTriangle, "toClippingSpace");
    /// get model shader uniform locations for transformation matrices
    int modelModelToWorldPointer = glGetUniformLocation(modelShaderProgram, "modelToWorld");
    int modelWorldToCameraPointer = glGetUniformLocation(modelShaderProgram, "worldToCamera");
    int modelProjectionPointer = glGetUniformLocation(modelShaderProgram, "projection");
    int modelToClippingSpacePointer = glGetUniformLocation(modelShaderProgram, "toClippingSpace");
    /// get model shader uniform location for model color
    int modelColorPointer = glGetUniformLocation(modelShaderProgram, "modelColor");
    /// get model shader uniform location for camera position
    int cameraPositionPointer = glGetUniformLocation(modelShaderProgram, "cameraPosition");

    /// define near and far clipping planes for camera
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    /// calculate field of view and viewing dimensions
    float FOV = 45; /// degrees
    float radians = FOV/360 * 2 * 3.14159265f; /// convert to radians
    float aspectRatio = 800 / 600.0f ;
    float top = nearPlane * tan(radians / 2);
    float right = top * aspectRatio;

    /// row major
    /// matrix to move first object
    /// currently: move first object 20 units along negative z-axis
    float modelToWorld[] = 
    {
        1, 0, 0, 0, //
        0, 1, 0, 0, //
        0, 0, 1, -20, //
        0, 0, 0, 1, // 
    };

    /// scale room along x and z axis
    float modelToWorld_room[] = 
    {
        30, 0, 0, 0, //
        0, 1, 0, 0, //
        0, 0, 30, 0, //
        0, 0, 0, 1, // 
    };

    /// scale/move duck model
    float modelToWorld_duck[] = 
    /// rotate around x and y
    {
        0, -0.5f, 0, 0, //
        0, 0, 0.5f, -1.09f, //
        0.5f, 0, 0, -5.0f, //
        0, 0, 0, 1, // 
    };

    /// define floor transformation matrix
    float modelToWorld_floor[] = 
    /// rotate around x and y
    {
        1, 0, 0, 0, //
        0, 1, 0, 0, //
        0, 0, 1, 0, //
        0, 0, 0, 1, // 
    };

    /// initialize camera view matrix as identity matrix
    float worldToCamera[] = 
    {
        1, 0, 0, 0, //
        0, 1, 0, 0, //
        0, 0, 1, 0, //
        0, 0, 0, 1, // 
    };
    
    /// define projection matrix for perspective transformation
    float projection[] = 
    {
        1, 0, 0, 0, //
        0, 1, 0, 0, //
        0, 0, (nearPlane + farPlane), (nearPlane * farPlane), //
        0, 0, -1, 0, //  
    };

    /// define matrix to transform projected coordinates into clipping space
    float toClippingSpace[] = 
    {
        (nearPlane / right), 0, 0, 0, //
        0, (nearPlane / top), 0, 0, //
        0, 0, -2 / (farPlane - nearPlane), -(farPlane + nearPlane) / (farPlane - nearPlane), ///
        0, 0, 0, 1, // 
    };

    /// enable depth testing to determine which surfaces are visible
    glEnable(GL_DEPTH_TEST);

    /// camera's right direction
    float camera_right_x = 1;
    float camera_right_z = 0;
    /// camera's forward direction
    float camera_forward_x = 0;
    float camera_forward_z = -1;
    /// camera's position along x and z axis
    float camera_x = 0;
    float camera_z = 0;
    /// camera movement speed
    float speed = 3.f;
    /// horizontal camera rotation
    float rotation = 0;
    /// track previous mouse position and window hover state
    double mouse_x = 0;
    double mouse_y = 0;
    bool last_hover = false;

    /// last time program 
    double lastTime = glfwGetTime();

    /// cursor disappear
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    /// main rendering loop runs until window is closed
    while (!glfwWindowShouldClose(window))
    {
        double now = glfwGetTime();
        float deltaTime = now - lastTime;
        lastTime = now;
        /// check if mouse cursor inside window
        if (glfwGetWindowAttrib(window, GLFW_HOVERED))
        {
            /// get current mouse position
            double x;
            double y;
            glfwGetCursorPos(window, &x, &y);
            
            /// update camera rotation based on horizontal mouse movement
            if (last_hover)
            {
                /// rotation
                double delta_x = x - mouse_x;
                double delta_y = y - mouse_y;

                rotation -= delta_x * 6.0f * deltaTime;
            }

            else 
            {
                /// no rotation update when mouse first enters window
            }
            /// save mouse position for next frame
            last_hover = true;
            mouse_x = x;
            mouse_y = y;

        } /// end if

        /// reset hover state when mouse leaves window
        else
        {
            last_hover = false;
        }

        /// calculate sine and cosine of camera rotation
        float c = cos(rotation);
        float s = sin(rotation);

        /// update camera's right and forward directions
        camera_right_x = c;
        camera_right_z = -s;
        camera_forward_x = -s;
        camera_forward_z = -c;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
        /// move camera left when press A
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            camera_x -= camera_right_x * speed * deltaTime;
            camera_z -= camera_right_z * speed * deltaTime;
        }
        /// move camera right when press D
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            camera_x += camera_right_x * speed * deltaTime;
            camera_z += camera_right_z * speed * deltaTime;
        }
        /// move camera forward when press W
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            camera_x += camera_forward_x * speed * deltaTime;
            camera_z += camera_forward_z * speed * deltaTime;
        }
        /// move camera backward when press S
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            camera_x -= camera_forward_x * speed * deltaTime;
            camera_z -= camera_forward_z * speed * deltaTime;
        }

        /// update camera position in view matrix
        worldToCamera[3] = -(c * camera_x - s * camera_z);
        worldToCamera[11] = -(s * camera_x + c * camera_z);

        /// update camera rotation in view matrix
        worldToCamera[0] = c;
        worldToCamera[2] = -s;

        worldToCamera[8] = s;
        worldToCamera[10] = c;

        /// set background color to black and clear previous frame
        glClearColor(0.f, 0.f, 0.f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /// draw background
        glDisable(GL_DEPTH_TEST);
        glUseProgram(backgroundShaderProgram);
        glBindVertexArray(VAO_Triangle_screen);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glEnable(GL_DEPTH_TEST);

        glClear(GL_DEPTH_BUFFER_BIT);

        /// render first object using triangle geometry
        glUseProgram(shaderProgramTriangle);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, plantTextureID);

        float billboard_x = modelToWorld[3];
        float billboard_z = modelToWorld[11];

        float offset_x = billboard_x - camera_x;
        float offset_z = billboard_z - camera_z;

        float angle = atan2(offset_z, offset_x);
        angle += 3.141/2;

        modelToWorld[0] = cos(angle);
        modelToWorld[2] = -sin(angle);
        modelToWorld[8] = sin(angle);
        modelToWorld[10] = cos(angle);

        /// send transformation matrices to shader
        glUniformMatrix4fv(modelToWorldPointer, 1, GL_TRUE, modelToWorld);
        glUniformMatrix4fv(worldToCameraPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(projectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(toClippingSpacePointer, 1, GL_TRUE, toClippingSpace);

        /// bind triangle vertex array and draw 2 triangles (6 vertices)
        glBindVertexArray(VAO_Triangle);
        glDrawArrays(GL_TRIANGLES, 0, 6);  /// number of triangles * 2 
        

        /// render second object using room transformation matrix
        glUseProgram(shaderProgramTriangle);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, crateTextureID);
        /// send room and camera transformation matrices to shader
        glUniformMatrix4fv(modelToWorldPointer, 1, GL_TRUE, modelToWorld_room);
        glUniformMatrix4fv(worldToCameraPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(projectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(toClippingSpacePointer, 1, GL_TRUE, toClippingSpace);
        /// bind vertex array and draw 24 vertices
        glBindVertexArray(VAO_Triangle_room);
        glDrawArrays(GL_TRIANGLES, 0, 24);

        /// render floor model using model shader prog
        glUseProgram(modelShaderProgram);
        /// set floor color to green
        glUniform3f(modelColorPointer, 0.35f, 0.5f, 0.25f);
        /// send camera position to model shader
        glUniform3f(cameraPositionPointer, camera_x, 0.0f, camera_z);
        /// send floor and camera transformation matrices to model shader
        glUniformMatrix4fv(modelModelToWorldPointer, 1, GL_TRUE, modelToWorld_floor);
        glUniformMatrix4fv(modelWorldToCameraPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(modelProjectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(modelToClippingSpacePointer, 1, GL_TRUE, toClippingSpace);
        /// bind floor vertex array and draw model
        glBindVertexArray(VAO_floor);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        /// render duck model using model shader prog
        glUseProgram(modelShaderProgram);
        /// set model color to yellow
        glUniform3f(modelColorPointer, 1.0f, 0.85f, 0.1f);
        // /// send camera position to model shader
        // glUniform3f(cameraPositionPointer, camera_x, 0.0f, camera_z);
        /// send duck and camera transformation matrices to model shader
        glUniformMatrix4fv(modelModelToWorldPointer, 1, GL_TRUE, modelToWorld_duck);
        glUniformMatrix4fv(modelWorldToCameraPointer, 1, GL_TRUE, worldToCamera);
        glUniformMatrix4fv(modelProjectionPointer, 1, GL_TRUE, projection);
        glUniformMatrix4fv(modelToClippingSpacePointer, 1, GL_TRUE, toClippingSpace);
        /// bind duck vertex array and draw model
        glBindVertexArray(VAO_duck);
        glDrawArrays(GL_TRIANGLES, 0, duckVertices.size() / 8);

        /// draw foreground
        glClear(GL_DEPTH_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);
        glUseProgram(foregroundShaderProgram);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, handTextureID);

        glBindVertexArray(VAO_Triangle_screen);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glEnable(GL_DEPTH_TEST);

        /// display rendered frame and process window events
        glfwSwapBuffers(window);
        glfwPollEvents();
    } /// end while loop

    /// release OpenGL resources
    glDeleteVertexArrays(1, &VAO_Triangle);
    glDeleteBuffers(1, &VBO_Triangle);
    glDeleteProgram(shaderProgramTriangle);
    glDeleteVertexArrays(1, &VAO_duck);
    glDeleteBuffers(1, &VBO_duck);
    glDeleteVertexArrays(1, &VAO_floor);
    glDeleteBuffers(1, &VBO_floor);
    glDeleteProgram(modelShaderProgram);

    /// terminate GLFW and exit program
    glfwTerminate();
    return 0;
}

/// g++ main.cpp src/glad.c -o ./bin/OpenGLApp -std=c++17 -I./dependencies/include ./dependencies/lib/mac_arm64/libglfw3.a -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
/// ./bin/OpenGLAPP
