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
		struct noiseParam
		{
			lux::Vector translate = lux::Vector(0.0,0.0,0.0);
			float roughness = 1.5;
			float octaves = 6.0;
			float frequency = 1.5;
			float fjump = 2.14159265;
		};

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

class NoiseVolume : public lux::Volume<float>
{
public:
	NoiseVolume(const UTIL::NOISE::noiseParam& params);
	~NoiseVolume() {}

	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;

	virtual std::string typelabel() { return std::string("Noise"); }

protected:
	UTIL::NOISE::noiseParam settings;
};

#endif // !NOISE_H
