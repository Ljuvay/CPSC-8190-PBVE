#ifndef NOISE_H
#define NOISE_H

#include <vector>
#include <cmath>
#include <array>
#include <algorithm>

#include "pbe.h"

namespace UTIL
{
	namespace NOISE
	{
		double perlin(const lux::Vector& V);
		double FSPerlin(const lux::Vector& V, const lux::Vector& Vt, const float& roughness, const float& octaves, const float& frequency, const float& fjump);

		inline double fade(double t) { return t * t * t * (t * (t * 6 - 15) + 10); }
		inline double lerp(double t, double a, double b) { return a + t * (b - a); }
		inline double grad(int hash, double x, double y, double z)
		{
			int h = hash & 15;
			double u = h < 8 ? x : y,
				v = h < 4 ? y : h == 12 || h == 14 ? x : z;
			return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
		}
	}
}

#endif // !NOISE_H
