/*
	Header file for virtual class representing the bounding volume of a
	3D shape.
*/

#ifndef BOUNDING_VOLUME_H
#define BOUNDING_VOLUME_H

#include <vector>
#include "vector3D.h"
#include "matrix3x3.h"
#include "matrix3x4.h"
#include "transform.h"

namespace pe {

	class BoundingVolume {

	public:

		/*
			In order to avoid the use of templates or dynamic type casting
			which are burdensome and inefficient, we can do manual type checking
			for bounding volume shapes, where each derived calss returns its shape.
		*/
		enum class TYPE {
			BOX,
			SPHERE,
			CAPSULE
		};

		
		// Ideally, each bounding volume stores its shape, which could
		// be in local or global space (up to the user).

		BoundingVolume(){}


		virtual TYPE getType() const = 0;

		// Returns inertia tensor, no transforms applied
		virtual Matrix3x3 getInertiaTensor(real mass) const = 0; 

		/*
			Fits the volume to a mesh.
			Note that if we already had a position and orientation and size
			set, this function overrides them.
		*/
		virtual bool fit(const std::vector<Vector3D>& vertices) = 0;


		// Similar to fit, sets the data fields, 
		// but does it using a transform.
		// This function uses the transform to transform the origin
		// centered unit bounding volume.
		virtual void set(const Transform& transform) = 0;

		/*
			Returns the position, and orientation and scale of the
			bounding box.
		*/
		virtual Transform getTransform() const = 0;


		// Transforms the shape.
		// This doesn't just combine the current trasnsform with the
		// argument since different shapes demand different transforms
		// (AABB, sphere which doesn't have an orientation, ...).
		virtual void transform(const Transform& transform) = 0;

	};
}

#endif