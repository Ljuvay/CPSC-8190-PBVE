#ifndef TERRAIN_H
#define TERRAIN_H

#include "pbe.h"
#include "primitives.h"
#include "uTypes.h"

class terrain : public lux::Volume<float>
{
public:
	terrain(const UTIL::NOISE::noiseParam& nP,
		const lux::Vector& normal,
		const lux::Vector& center,
		const float gammaP,
		const float gammaM,
		const float ampP,
		const float ampM,
		const float transition);
	~terrain() {}

	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;

	virtual std::string typelabel() { return std::string("Terrain"); }

private:
	UTIL::NOISE::noiseParam m_noiseParams;
	lux::Vector normal{ {},1.0,{} };
	lux::Vector center{ {}, {}, {} };
	float gammaPlus{};
	float gammaMinus{};
	float amplitudePlus{};
	float amplitudeMinus{};
	float fspntransition{};
};

#endif // !TERRAIN_H
