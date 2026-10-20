#include "wedges.h"

noiseWedge::noiseWedge(const UTIL::NOISE::noiseParam& params, const float fade, const float radius, const lux::Vector& center) :
	settings(params), fade(fade), radius(radius), centerFade(center) {}

const float noiseWedge::eval(const lux::Vector& P) const
{
	
	float dist = UTIL::GEOM::v_length(P - centerFade);
	float noise = UTIL::NOISE::FSPerlin(P, settings.translate, settings.roughness, settings.octaves, settings.frequency, settings.fjump);

	float func;
	if (fade < 0.0f) {
		func = 1.0f;
	}
	else if (fade == 0.0f)
	{
		func = (dist < radius) ? 1.0f : 0.0f;
	}
	else
	{
		const float q = (1.0f - dist / radius) / fade;
		func = std::min(std::max(q, 0.0f), 1.0f);
	}
	
	return 3.0 * noise * func;
}

const lux::Vector noiseWedge::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

pyroWedge::pyroWedge(const UTIL::NOISE::noiseParam& params, const lux::Vector& center, const float& radius, const float& amplitude, const float& gamma) :
	settings(params),
	center(center),
	radius(radius),
	amplitude(amplitude),
	gamma(gamma) {}

const float pyroWedge::eval(const lux::Vector& P) const
{
	lux::Vector x = P - center;
	float xdiff = x.magnitude();
	lux::Vector xClose = radius * (x / xdiff);
	
	float noise = UTIL::NOISE::FSPerlin(xClose, settings.translate, settings.roughness, settings.octaves, settings.frequency, settings.fjump);
	float aNoise = std::fabs(noise);
	float gNoise = std::pow(aNoise, gamma);

	float sphereVol = radius - xdiff;
	return sphereVol + (amplitude * gNoise);
}

const lux::Vector pyroWedge::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0f, 0.0f, 0.0);
}
