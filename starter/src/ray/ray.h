#ifndef RAY_H
#define RAY_H

#include <cstdint>

#include "pbe.h"

struct Ray
{
	lux::Vector direction;
	lux::Vector origin;

	Ray(const lux::Vector& origin, const lux::Vector& direction)
		: origin(origin), direction(direction) {}
};

#endif // !RAY_H