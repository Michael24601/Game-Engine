
#include "iostream"

#include "Graphics/OpenGL/glfwWindowWrapper.h"
#include "Graphics/OpenGL/openglUtility.h"
#include "Graphics/OpenGL/shaderProgram.h"
#include "Graphics/OpenGL/vertexBuffer.h"
#include "Graphics/Material/shader.h"
#include "Physics3D/RigidBody/rigidBody.h"
#include "Physics3D/RigidBody/rigidBodyGravity.h"
#include "Physics3D/FineCollisionDetection/boundingBox.h"
#include "Physics3D/FineCollisionDetection/fineCollisionSystem.h"
#include "Physics3D/CollisionResolution/collisionResolver.h"

using namespace pe;

#include <vector>

std::vector<float> cubeVertices = {
    // Front face (-Z)
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,


    // Back face (+Z)
     1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,

     1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,


    // Left face (-X)
    -1.0f, -1.0f,  1.0f,
    -1.0f, -1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,

    -1.0f, -1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f,  1.0f,


    // Right face (+X)
     1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,

     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,


    // Bottom face (-Y)
    -1.0f, -1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,

    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f, -1.0f, -1.0f,


    // Top face (+Y)
    -1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,

    -1.0f,  1.0f,  1.0f,
     1.0f,  1.0f, -1.0f,
     1.0f,  1.0f,  1.0f
};


glm::mat4 convertToGLM(const Matrix3x4& m) {
	return glm::mat4(
		m.data[0], m.data[4], m.data[8], 0.0f,
		m.data[1], m.data[5], m.data[9], 0.0f,
		m.data[2], m.data[6], m.data[10], 0.0f,
		m.data[3], m.data[7], m.data[11], 1.0f
	);
}


int main(){

    GlfwWindowWrapper window(1200, 800, 6, "window", true);

    // Data
    VertexBuffer vb(36, std::vector<unsigned int>{3}, 3, GL_STATIC_DRAW);
    vb.setData(cubeVertices);

    // Camera parameters
    glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 10.0f);
    glm::vec3 cameraTarget   = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 up             = glm::vec3(0.0f, 1.0f, 0.0f);

    // View matrix
    glm::mat4 view = glm::lookAt(
        cameraPosition,
        cameraTarget,
        up
    );

    // Projection matrix
    float fov = glm::radians(45.0f);
    float aspectRatio = static_cast<float>(window.getWidth()) 
        / static_cast<float>(window.getHeight());
    float nearPlane = 0.1f;
    float farPlane = 100.0f;

    glm::mat4 projection = glm::perspective(
        fov,
        aspectRatio,
        nearPlane,
        farPlane
    );


    Shader shader(
        std::vector<unsigned int>{3}, 
        // Link must be relative to main.cpp
        "Graphics/Shaders/shader.vert", 
        "Graphics/Shaders/shader.frag"
    );
    shader.setUniform("color", glm::vec4(1.0, 0, 0, 1.0));
    shader.setUniform("model", glm::mat4(1.0));
    shader.setUniform("view", view);
    shader.setUniform("projection", projection);

    BoundingBox* box = new BoundingBox(Vector3D(0.0, 0.0, 0.0), 
        Matrix3x3::IDENTITY, Vector3D(1.0));
    real mass = 1.0;
    Matrix3x3 tensor = box->getInertiaTensor(mass);
    RigidBody* body = new RigidBody(mass, tensor);
    body->position = Vector3D(0.0, 3.0, 0.0);
    body->calculateDerivedData();
    body->setAngularDamping(0.9);
    body->setLinearDamping(0.9);

    RigidBodyGravity g(Vector3D(0.0, -9.8, 0.0));

    BoundingBox* floor = new BoundingBox(Vector3D(0.0, -2.0, 0.0), 
        Matrix3x3::IDENTITY, Vector3D(10.0, 0.5, 10.0));

    float deltaT = 0.00001;
    float lastTime = glfwGetTime();
    float deltaTime = 0.0;
    float framesPerSecond = 60;
    float frameRate = 1.0 / framesPerSecond;

    bool active = false;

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
            active = true;
        }
        else if (glfwGetKey(window.getWindow(), GLFW_KEY_A) == GLFW_RELEASE) {
            
        }

        if(active){
            g.updateForce(body, deltaT);
        }

        std::optional<Collision> c = FineCollisionSystem::detectCollision(
            body, nullptr, box, floor,
            body->transformMatrix, Matrix3x4::IDENTITY,
            Vector3D(1.0), Vector3D(1.0)
        );

        if(c.has_value()){
            Contact contact(c.value(), 0.5, 0.0);
            std::vector<Contact> contacts{contact};
            CollisionResolver resolver(10, 10, 0.01, 0.1);
            resolver.resolveContacts(contacts, deltaT);
        }

        // Physics
        body->integrate(deltaT);

        shader.setUniform("model", convertToGLM(body->transformMatrix));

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


    delete box;

    return 0;
}