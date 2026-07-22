
#include "Graphics/OpenGL/glfwWindowWrapper.h"
#include "Graphics/OpenGL/openglUtility.h"
#include "Graphics/OpenGL/shaderProgram.h"
#include "Graphics/OpenGL/vertexBuffer.h"
#include "Graphics/Material/shader.h"
#include "Physics3D/RigidBody/rigidBody.h"
#include "Physics3D/RigidBody/rigidBodyGravity.h"
#include "Physics3D/FineCollisionDetection/fineCollisionSystem.h"
#include "Physics3D/CollisionResolution/collisionResolver.h"
#include "Core/Math/boundingBox.h"
#include "Graphics/Mesh/mesh.h"
#include "Graphics/Material/material.h"
#include "Scene/Loaders/objLoader.h"
#include "Graphics/OpenGL/GLMConverter.h"
#include "Scene/Camera/camera.h"
#include <vector>

using namespace pe;

int main(){

    GlfwWindowWrapper window(1200, 800, 6, "window", true);

    // Data
    ObjLoader loader;
    Mesh* mesh = loader.loadMesh("Assets/Objects/cube.obj");
    BoundingVolume* box = mesh->getBoundingVolume();

    Camera camera(glm::vec3(0.0f, 0.0f, 10.0f), window.getAspectRatio());

    Shader shader(
        std::vector<unsigned int>{3}, 
        // Link must be relative to main.cpp
        "Assets/Shaders/shader.vert", 
        "Assets/Shaders/shader.frag"
    );
    
    Material material(&shader);
    material.setUniform("color", glm::vec4(1.0, 0, 0, 1.0));
    material.setUniform("model", glm::mat4(1.0));
    material.setUniform("view", camera.getViewMatrix());
    material.setUniform("projection", camera.getProjectionMatrix());

    real mass = 1.0;
    Matrix3x3 tensor = box->getInertiaTensor(mass);
    tensor = InertiaTensorUtil::transform(tensor, box->getTransform(), mass);
    RigidBody* body = new RigidBody(mass, tensor);

    body->position = Vector3D(0.0, 3.0, 0.0);
    body->calculateDerivedData();
    body->setAngularDamping(0.6);
    body->setLinearDamping(0.6);

    RigidBodyGravity g(Vector3D(0.0, -9.8, 0.0));

    BoundingBox* floor = new BoundingBox(Vector3D(0.0, -2.0, 0.0), 
        Matrix3x3::IDENTITY, Vector3D(10.0, 0.5, 10.0));\


    BoundingVolume* c1 = new BoundingBox();
    BoundingVolume* c2 = new BoundingBox();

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
            body, nullptr, c1, floor);

        if(c.has_value()){
            Contact contact(c.value(), 0.05, 0.01);
            std::vector<Contact> contacts{contact};
            CollisionResolver resolver(1, 1, 0.01, 0.01);
            resolver.resolveContacts(contacts, deltaT);
        }

        // Physics
        body->integrate(deltaT);
        c1->set(box->getTransform());
        c2->set(floor->getTransform());
        c1->transform(Transform(body->transformMatrix, Vector3D(1.0)));
        c2->transform(Transform(body->transformMatrix, Vector3D(1.0)));
        floor->transform(Transform(Matrix3x4::IDENTITY, Vector3D(1.0)));

        material.setUniform("model", convert(body->transformMatrix));

        if (deltaTime >= frameRate) {

            // Unbind framebuffer to render to default framebuffer (window)
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glViewport(0, 0, window.getWidth(), window.getHeight());
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Rendering 

            shader.bindProgram();
            material.bindToShader();
            mesh->getVertexBuffer()->draw();
            shader.unbindProgram();

            glfwSwapBuffers(window.getWindow());

            deltaTime = 0.0f;
        }
    }

    delete floor;
    delete c1;
    delete mesh;

    return 0;
}