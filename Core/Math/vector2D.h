
#ifndef VECTOR_2D_H
#define VECTOR_2D_H

#include "../System/precision.h"

namespace pe {

	class Vector2D {

	public:

		// Vector coordinates 
		real x;
		real y;

		// Static constants
		static const Vector2D ZERO;

		// No arg constructor
		Vector2D() : x{ 0.0f }, y{ 0.0f } {}


		// Argumented constructor
		Vector2D(real x, real y) : x{ x }, y{ y } {}

		
		// Addition of two vectors (component-wise)
		Vector2D operator+(const Vector2D& vector) const {
			return Vector2D(x + vector.x, y + vector.y);
		}


		void operator+=(const Vector2D& vector) {
			x += vector.x;
			y += vector.y;
		}


		// Subtraction of two vectors (component-wise)
		Vector2D operator-(const Vector2D& vector) const {
			return Vector2D(x - vector.x, y - vector.y);
		}


		void operator-=(const Vector2D& vector) {
			x -= vector.x;
			y -= vector.y;
		}


		
		std::string to_string() const {
    		return "Vector2D:\n" +
			std::to_string(x) + " " +
			std::to_string(y) + "\n";
		}
	};
}


#endif

