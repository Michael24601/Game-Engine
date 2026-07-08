
#include "iostream"

#include "Graphics/OpenGL/glfwWindowWrapper.h"
#include "Graphics/OpenGL/openglUtility.h"
#include "Graphics/OpenGL/shaderProgram.h"
#include "Graphics/OpenGL/vertexBuffer.h"
#include "Graphics/OpenGL/shader.h"

using namespace pe;

int main(){

    GlfwWindowWrapper window(1200, 800, 6, "window", true);

    // Data
    VertexBuffer vb(3, std::vector<unsigned int>{3}, 3, GL_STATIC_DRAW);
    vb.setData(std::vector<float>{
        0.5, -0.5, 0.0,
        0.5, 0.5, 0.0,
        -0.5, 0.5, 0.0
    });

    Shader shader(
        std::vector<unsigned int>{3}, 
        // Link must be relative to main.cpp
        "Graphics/Shaders/shader.vert", 
        "Graphics/Shaders/shader.frag"
    );
    shader.setUniform("color", glm::vec4(1.0, 0, 0, 1.0));
    shader.setUniform("model", glm::mat4(1.0));
    shader.setUniform("view", glm::mat4(1.0));
    shader.setUniform("projection", glm::mat4(1.0));


    float deltaT = 0.002;
    float lastTime = glfwGetTime();
    float deltaTime = 0.0;
    float framesPerSecond = 60;
    float frameRate = 1.0 / framesPerSecond;

    glfwSetFramebufferSizeCallback(
        window.getWindow(),
        window.framebuffer_size_callback
    );
    while (!glfwWindowShouldClose(window.getWindow())) {

        double currentTime = glfwGetTime();
        deltaTime += (currentTime - lastTime);
        lastTime = currentTime;

        glfwPollEvents();
        window.processInput();
        if (glfwGetKey(window.getWindow(), GLFW_KEY_A) == GLFW_PRESS) {
            
        }
        else if (glfwGetKey(window.getWindow(), GLFW_KEY_A) == GLFW_RELEASE) {
            
        }


        if (deltaTime >= frameRate) {

            // Unbind framebuffer to render to default framebuffer (window)
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glViewport(0, 0, window.getWidth(), window.getHeight());
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Rendering 

            shader.render(vb);

            glfwSwapBuffers(window.getWindow());

            deltaTime = 0.0f;
        }
    }
}