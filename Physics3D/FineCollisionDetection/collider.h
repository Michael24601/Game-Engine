
#ifndef COLLIDER_H
#define COLLIDER_H

#include "../../Core/Math/boundingVolume.h"
#include "../../Core/Math/intertiaTensorUtil.h"

namespace pe{

    // Similar to Bounding Volume, but more specific: instead
    // of just holding a local transform, it also holds physical
    // quantities, like the interia tensor. It also maintains a full
    // world transform fromt the local and object transforms combination.
    class Collider{

    private:

        BoundingVolume* volume;

        // Combines volume's local transform with object transform
        Matrix3x4 worldTransform;
        Vector3D worldScale;

    public:

        Collider(BoundingVolume* volume) : volume{volume}{

            worldTransform = volume->getTransformMatrix();
            worldScale = volume->getScale();
        }


        // Returns inertia tensor in object local space (after applying
        // local transform to Bounding Volume, but before world transform)
        Matrix3x3 getLocalInertiaTensor(real mass) const{

            if(volume->getType() == BoundingVolume::TYPE::BOX){

                Vector3D halfsize = volume->getScale();
                Matrix3x3 orientation = volume->getTransformMatrix().getRotation();
                Vector3D offset = volume->getTransformMatrix().getTranslation();

                // In the local space of the collision box (axis aligned),
                // a box has the following inertia tensor.
                real w2 = halfsize.x * halfsize.x * 4;
                real h2 = halfsize.y * halfsize.y * 4;
                real d2 = halfsize.z * halfsize.z * 4;
                real factor = mass / 12.0;

                Matrix3x3 tensor(Vector3D(
                    factor * (h2 + d2), factor * (w2 + d2), factor * (w2 + h2)
                ));

                // Then we transform the tensor, to match the collision box
                // after being transformed to fit local object.
                tensor = InertiaTensorUtil::rotate(tensor, orientation);
                tensor = InertiaTensorUtil::translate(tensor, offset, mass);

                return tensor;
            }
            
            
            return Matrix3x3::IDENTITY;
            
        }

        
        const BoundingVolume* const getVolume() const{
            return volume;
        }


        void update(const Matrix3x4& objectTransform, 
            const Vector3D& objectScale
        ){
            if(volume->getType() == BoundingVolume::TYPE::BOX){
                // Combines initial scale used to fit box to local object,
                // with the scale of the object in world coordinates.
                worldScale = volume->getScale().componentProduct(objectScale);
                // Combines the two
                worldTransform = volume->getTransformMatrix().combine(objectTransform);
            }
            else if(volume->getType() == BoundingVolume::TYPE::SPHERE){
                // We expect the scale of the sphere to be the same in
                // all directions. So we use any of the local scale components.
                // For world scales we err on the side of caution and use the
                // largest, though usually the world scale is also the same
                // for all components.
                worldScale = volume->getScale().x * objectScale.max();
            
                // Sphere transform only includes translation since it is
                // rotationally invariant
                worldTransform = Matrix3x4(
                    volume->getTransformMatrix().getTranslation() +
                    objectTransform.getTranslation());
            }
        }


        /*
			Returns the position, and orientation as a homogeneous matrix.
			Note that this is the transform matrix that fits the
			bounding volume to the object in global coordinates.
		*/
		Matrix3x4 getTransformMatrix() const{
            return worldTransform;
        }

		
		// Likewise, returns scale in each direction.
		Vector3D getScale() const{
            return worldScale;
        }
    };

}

#endif