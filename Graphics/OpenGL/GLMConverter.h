
#ifndef GLMConverter
#define GLMConverter

#include <GL/glew.h>
#include "../../Core/Math/matrix3x4.h"
#include <glm.hpp>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

namespace pe{

    glm::mat4 convert(const Matrix3x4& m) {
        return glm::mat4(
            m.data[0], m.data[4], m.data[8], 0.0f,
            m.data[1], m.data[5], m.data[9], 0.0f,
            m.data[2], m.data[6], m.data[10], 0.0f,
            m.data[3], m.data[7], m.data[11], 1.0f
        );
    }


    glm::vec3 convert(const Vector3D& v) {
        return glm::vec3(v.x, v.y, v.z);
    }

}

#endif