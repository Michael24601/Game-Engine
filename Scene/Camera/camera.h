
#ifndef CAMERA_H
#define CAMERA_H

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

namespace pe{

    class Camera {

    private:

        glm::vec3 position;

        // Orientation
        float yaw;   // left/right
        float pitch; // up/down

        // Camera settings
        float fov;
        float aspect;
        float nearPlane;
        float farPlane;

    public:

        Camera(glm::vec3 pos, float aspectRatio)
            : position(pos),
            yaw(-90.0f), pitch(0.0f),
            fov(glm::radians(45.0f)),
            aspect(aspectRatio),
            nearPlane(0.1f),
            farPlane(100.0f) {}


        glm::mat4 getViewMatrix() const {
            glm::vec3 front;
            front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
            front.y = sin(glm::radians(pitch));
            front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

            return glm::lookAt(
                position,
                position + glm::normalize(front),
                glm::vec3(0, 1, 0)
            );
        }


        glm::mat4 getProjectionMatrix() const {
            return glm::perspective(fov, aspect, nearPlane, farPlane);
        }

    };

}

#endif