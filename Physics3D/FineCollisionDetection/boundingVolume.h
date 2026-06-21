/*
	Header file for virtual class representing the bounding volume of a
	3D shape.
*/

#ifndef BOUNDING_VOLUME_H
#define BOUNDING_VOLUME_H

#include <vector>
#include "../../Core/Math/vector3D.h"
#include "../../Core/Math/matrix3x3.h"
#include "../../Core/Math/matrix3x4.h"

namespace pe {

	class BoundingVolume {

	public:

		/*
			In order to avoid the use of templates or dynamic type casting
			which are burdensome and inefficient, we can do manual type checking
			for bounding volume shapes, where each derived calss returns its shape.
			There are more specific classes than just box or sphere, but the
			enum just determines the basic shape.
			This approach is not very scalable, but is acceptable since the number
			of shapes is pretty small at 2 or 3.
		*/
		enum class TYPE {
			BOX,
			SPHERE,
			CAPSULE
		};


		BoundingVolume(){}

		virtual TYPE getType() const = 0;


		/*
			Fits the volume to a mesh.
			Note that if we already had a position and orientation and size
			set, this function overrides them.
		*/
		virtual void fit(const std::vector<Vector3D>& vertices) = 0;

		/*
			Returns the position, and orientation as a homogeneous matrix.
			Note that this is the transform matrix that fits the
			bounding volume to the object in local coordinates.
			To get the full world transformation, combine it with the
			world transform of the object.
		*/
		virtual Matrix3x4 getTransformMatrix() const = 0;

		
		// Likewise, returns scale in each direction.
		virtual Vector3D getScale() const = 0;


		// Computes and returns inertia tensor of the shape given
		// its mass.
		virtual Matrix3x3 getInertiaTensor(real mass) const = 0;

	};
}

#endif