#ifndef WEDGES_H
#define WEDGES_H

#include <cmath>
#include <algorithm>
#include "pbe.h"
#include "uTypes.h"
#include "primitives.h"
#include "operations.h"
#include "grid3d.h"

class noiseWedge : public lux::Volume<float>
{
public:
	noiseWedge(const UTIL::NOISE::noiseParam& params, const float fade, const float radius, const float amplitude, const lux::Vector& center);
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
	const void setAmplitude(float amplitude) { this->amplitude = amplitude; }
	const float getAmplitude() { return this->amplitude; }

	virtual std::string typelabel() override { return std::string("NoiseWedge"); }
private:
	UTIL::NOISE::noiseParam settings;
	lux::Vector centerFade = lux::Vector(0.0,0.0,0.0);
	float fade = 1.0;
	float radius = 1.0;
	float amplitude = 1.0;
};

class pyroWedge : public lux::Volume<float>
{
public:
	pyroWedge(const UTIL::NOISE::noiseParam& params, const lux::Vector& center, const float& radius, const float& amplitude, const float& gamma);
	~pyroWedge() override {}

	const float eval(const lux::Vector& P) const override;
	const lux::Vector grad(const lux::Vector& P) const override;

	const void setNoiseParam(const UTIL::NOISE::noiseParam& params) { this->settings = params; }
	const UTIL::NOISE::noiseParam getParams() { return this->settings; }
	const void setCenter(const lux::Vector& center) { this->center = center; }
	const lux::Vector getCenter() { return this->center; }
	const void setGamma(float gamma) { this->gamma = gamma; }
	const float getGamma() { return this->gamma; }
	const void setRadius(float radius) { this->radius = radius; }
	const float getRadius() { return this->radius; }

private:
	UTIL::NOISE::noiseParam settings;
	lux::Vector center;
	float radius;
	float amplitude;
	float gamma;
};

class wispWedge : public lux::Volume<float>
{
public:
	wispWedge(const uint32_t children, const double& den, 
		const UTIL::NOISE::noiseParam& np1, const UTIL::NOISE::noiseParam& np2,
		const float clump, const lux::Vector& displacement, const lux::Vector& guide,
		const float scale, const lux::Vector& t, const lux::Vector& n, const lux::Vector& b,
		const int id);

	const void bakeToGrid(ScalarGrid3D& grid) const;

	const void setNoiseParam(const UTIL::NOISE::noiseParam& params) { this->FSPN2 = params; }
	const void setClump(const float clump) { this->clump = clump; }
private:
	uint32_t numChildren = 1000;
	double den = 1.0;
	UTIL::NOISE::noiseParam FSPN1;
	UTIL::NOISE::noiseParam FSPN2;
	float clump = 1.0f;
	lux::Vector dP{ 0.0,0.0,0.0 };
	lux::Vector Pguide{ 0.0,0.0,0.0 };
	float Sguide = 1.0; // pscale
	lux::Vector t, n, b;
	int id; // for rng
};

#endif // !WEDGES_H
