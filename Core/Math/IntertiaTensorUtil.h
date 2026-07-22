
#ifndef INERTIA_TENSOR_UTIL
#define INERTIA_TENSOR_UTIL

#include "matrix3x3.h"
#include "transform.h"

namespace pe{

    // Defines how the Inertia tensor can be offsetted and rotated
    class InertiaTensorUtil{
    public:

        /*
            Rotates an inertia tensor into another coordinate frame.
            Works on inverse or normal tensors.
        */
        static Matrix3x3 rotate(
            const Matrix3x3& inertia,
            const Matrix3x3& rotation
        ){
            return rotation * inertia * rotation.transpose();
        }


        /*
            Applies the parallel axis theorem.
            Moves inertia from one reference point to another.
            Does not work on inverse inertia tensors.
        */
        static Matrix3x3 translate(
            const Matrix3x3& inertia,
            const Vector3D& offset,
            real mass
        ){
            real r2 = offset.magnitudeSquared();

            Matrix3x3 shift(
                r2 - offset.x * offset.x,
                -offset.x * offset.y,
                -offset.x * offset.z,

                -offset.y * offset.x,
                r2 - offset.y * offset.y,
                -offset.y * offset.z,

                -offset.z * offset.x,
                -offset.z * offset.y,
                r2 - offset.z * offset.z
            );

            return inertia + shift * mass;
        }


        // Scales inertia tensor
        static Matrix3x3 scale(
            const Matrix3x3& inertia,
            const Vector3D& scale
        ){
            // Scaling matrix (diagonal)
            Matrix3x3 s(scale);
            // Volume scaling (mass scaling if density constant)
            real massScale = scale.x * scale.y * scale.z;
            // Applyies S * I * S^T
            Matrix3x3 result = s * inertia * s.transpose();

            result *= massScale;
            return result;
        }


        // Applies all 3 (no inverses)
        static Matrix3x3 transform(
            const Matrix3x3& inertia,
            const Transform& transform,
            real mass
        ){
            Matrix3x3 scaled = InertiaTensorUtil::scale(inertia, transform.scale);
            Matrix3x3 r = transform.transform.getRotation();
            Vector3D t = transform.transform.getTranslation();
            Matrix3x3 rotated = rotate(scaled, r);
            return translate(rotated, t, mass);
        }
                
    };
}

#endif