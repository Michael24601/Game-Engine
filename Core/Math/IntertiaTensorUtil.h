
#ifndef INERTIA_TENSOR_UTIL
#define INERTIA_TENSOR_UTIL

#include "matrix3x3.h"

namespace pe{

    // Defines how the Inertia tensor can be offsetted and rotated
    class InertiaTensorUtil{
    public:

        /*
            Rotates an inertia tensor into another coordinate frame.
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
        
    };
}

#endif