
#include "iostream"

#include "Graphics/OpenGL/glfwWindowWrapper.h"
#include "Graphics/OpenGL/openglUtility.h"
#include "Graphics/OpenGL/shaderProgram.h"
#include "Graphics/OpenGL/vertexBuffer.h"
#include "Graphics/Material/shader.h"
#include "Physics3D/RigidBody/rigidBody.h"
#include "Physics3D/RigidBody/rigidBodyGravity.h"
#include "Physics3D/FineCollisionDetection/fineCollisionSystem.h"
#include "Physics3D/CollisionResolution/collisionResolver.h"
#include "Physics3D/FineCollisionDetection/collider.h"
#include "Core/Math/boundingBox.h"
#include "Graphics/Mesh/mesh.h"
#include "Graphics/Material/material.h"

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


std::vector<float> cubeUniqueVertices = {
    -1.0f, -1.0f, -1.0f,
     1.0f, -1.0f, -1.0f,
     1.0f,  1.0f, -1.0f,
    -1.0f,  1.0f, -1.0f,
    -1.0f, -1.0f,  1.0f,
     1.0f, -1.0f,  1.0f,
     1.0f,  1.0f,  1.0f,
    -1.0f,  1.0f,  1.0f
};


std::vector<unsigned int> cubeIndices = {
    0, 1, 2,
    0, 2, 3,

    5, 4, 7,
    5, 7, 6,

    4, 0, 3,
    4, 3, 7,

    1, 5, 6,
    1, 6, 2,

    4, 5, 1,
    4, 1, 0,

    3, 2, 6,
    3, 6, 7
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
    Mesh mesh(cubeUniqueVertices, 8, std::vector<unsigned int>{3}, 
        Topology::TRIANGLE, BufferUsage::STATIC, cubeIndices);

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
    
    Material material(&shader);
    material.setUniform("color", glm::vec4(1.0, 0, 0, 1.0));
    material.setUniform("model", glm::mat4(1.0));
    material.setUniform("view", view);
    material.setUniform("projection", projection);

    BoundingBox* box = new BoundingBox(Vector3D(0.0, 0.0, 0.0), 
        Matrix3x3::IDENTITY, Vector3D(1.0));
    Collider* col1 = new Collider(box);
    real mass = 1.0;
    Matrix3x3 tensor = col1->getLocalInertiaTensor(mass);
    RigidBody* body = new RigidBody(mass, tensor);
    body->position = Vector3D(0.0, 3.0, 0.0);
    body->calculateDerivedData();
    body->setAngularDamping(0.9);
    body->setLinearDamping(0.9);

    RigidBodyGravity g(Vector3D(0.0, -9.8, 0.0));

    BoundingBox* floor = new BoundingBox(Vector3D(0.0, -2.0, 0.0), 
        Matrix3x3::IDENTITY, Vector3D(10.0, 0.5, 10.0));
    Collider* col2 = new Collider(floor);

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
        
        if (glfwGetKey(window.getWindow(), GLFW_KEY_B) == GLFW_PRESS) {
            Vector3D f(0.5, 15.0, -0.5);
            Vector3D p(0.0, -1.0, 1.0);
            body->addForceAtLocalPoint(f, p);
        }

        if(active){
            g.updateForce(body, deltaT);
        }

        std::optional<Collision> c = FineCollisionSystem::detectCollision(
            body, nullptr, col1, col2);

        if(c.has_value()){
            Contact contact(c.value(), 0.15, 0.005);
            std::vector<Contact> contacts{contact};
            CollisionResolver resolver(3, 3, 0.01, 0.01);
            resolver.resolveContacts(contacts, deltaT);
        }

        // Physics
        body->integrate(deltaT);
        col1->update(body->transformMatrix, Vector3D(1.0));
        col2->update(Matrix3x4::IDENTITY, Vector3D(1.0));

        material.setUniform("model", convertToGLM(body->transformMatrix));

        if (deltaTime >= frameRate) {

            // Unbind framebuffer to render to default framebuffer (window)
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glViewport(0, 0, window.getWidth(), window.getHeight());
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Rendering 

            shader.bindProgram();
            material.bindToShader();
            mesh.getVertexBuffer()->draw();
            shader.unbindProgram();

            glfwSwapBuffers(window.getWindow());

            deltaTime = 0.0f;
        }
    }


    delete box;
    delete floor;
    delete col1;
    delete col2;

    return 0;
}