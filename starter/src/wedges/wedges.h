#ifndef WEDGES_H
#define WEDGES_H

#include <cmath>
#include <algorithm>
#include "pbe.h"
#include "uTypes.h"
#include "primitives.h"
#include "operations.h"

class noiseWedge : public lux::Volume<float>
{
public:
	noiseWedge(const UTIL::NOISE::noiseParam& params, const float fade, const float radius, const lux::Vector& center);
	~noiseWedge() override {}

	const float eval(const lux::Vector& P) const override;
	const lux::Vector grad(const lux::Vector& P) const override;

	const void setNoiseParam(const UTIL::NOISE::noiseParam& params) { this->settings = params; }
	const UTIL::NOISE::noiseParam getParams() { return this->settings; }
	const void setCenterFade(const lux::Vector& center) { this->centerFade = center; }
	const lux::Vector getCenter() { return this->centerFade; }
	const void setFade(float fade) { this->fade = fade; }
	const float getFade() { return this->fade; }
	const void setRadius(float radius) { this->radius = radius; }
	const float getRadius() { return this->radius; }

	virtual std::string typelabel() override { return std::string("NoiseWedge"); }
private:
	UTIL::NOISE::noiseParam settings;
	lux::Vector centerFade = lux::Vector(0.0,0.0,0.0);
	float fade = 1.0;
	float radius = 1.0;
};

class pyroWedge : public lux::Volume<float>
{
public:
	pyroWedge(const UTIL::NOISE::noiseParam& params, const lux::Vector& center, const float& radius, const float& amplitude, const float& gamma);
	~pyroWedge() override {}

	const float eval(const lux::Vector& P) const override;
	const lux::Vector grad(const lux::Vector& P) const override;

	const void setNoiseParam(const UTIL::NOISE::noiseParam& params) { this->settings = params; }
private:
	UTIL::NOISE::noiseParam settings;
	lux::Vector center;
	float radius;
	float amplitude;
	float gamma;
};

class wispWedge : public NoiseVolume
{
public:

private:
	uint32_t numChildren;

	/*
	Number of desired dots numchildren
	Density value den
	A set of FSPN input values for FSPN1
	A second set of FPSN values for FSPN2
	a number called clump
	Displacement shift vector dP
	Guide particle location Pguide
	Guide particle scale sguide or pscale
	coordinate system t, n, n
	optional color value ci
	optional ineger id useful for initializing rng
	*/
};

#endif // !WEDGES_H
