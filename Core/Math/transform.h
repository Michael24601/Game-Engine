
#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "matrix3x4.h"

namespace pe{

    class Transform{

        public:

        // Just includes a rotation, translation, and scale
        Vector3D scale;
        Matrix3x4 transform;

        Transform() : scale(Vector3D::ONE),
          transform(Matrix3x4::IDENTITY) {}

        
        // Full constructor
        Transform(const Matrix3x4& transform, const Vector3D& scale)
            : scale(scale), transform(transform) {}


        Transform(const Vector3D& scale, const Matrix3x3& orientation,
            const Vector3D& translation) : scale(scale), 
            transform(orientation, translation) {}


        Transform combine(const Transform& other) const {
            Transform result;
            result.scale = scale.componentProduct(other.scale);

            Vector3D scaledTranslation = 
                scale.componentProduct(other.transform.getTranslation());

            Vector3D combinedTranslation =
                transform.getRotation().transform(scaledTranslation)
                + transform.getTranslation();

            Matrix3x3 combinedRotation =
                transform.getRotation() * other.transform.getRotation();

            result.transform.setRotation(combinedRotation);
            result.transform.setTranslation(combinedTranslation);

            return result;
        }

    };
}

#endif