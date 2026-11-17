#include "terrain.h"

inline float calcGamma(const float noise, const float transition, const float gammaPlus, const float gammaMinus)
{
	// I added = to a few just incase since the slides didn't have any
	if (noise >= transition) return gammaPlus;
	if (noise >= 0.0 && noise < transition) return gammaPlus * (noise / transition) + 1.0 - (noise / transition);
	if (noise > -transition && noise <= 0.0) return gammaMinus * (std::fabs(noise) / transition) + 1.0 - (std::fabs(noise) / transition);
	if (noise <= -transition) return gammaMinus;
	return 0.0;
}

inline float calcTerrNoise(const float noise, const float gamma, const float ampP, const float ampM)
{
	if (noise >= 0.0) return ampP * std::pow(noise, gamma);
	if (noise < 0.0) return -ampM * std::pow(std::fabs(noise), gamma);
	return 0.0;
}

terrain::terrain(const UTIL::NOISE::noiseParam& nP,
	const lux::Vector& normal,
	const lux::Vector& center,
	const float gammaP,
	const float gammaM,
	const float ampP,
	const float ampM,
	const float transition)
	: m_noiseParams(nP), normal(normal), center(center),
	gammaPlus(gammaP), gammaMinus(gammaM), amplitudePlus(ampP),
	amplitudeMinus(ampM), fspntransition(transition) {}

const float terrain::eval(const lux::Vector& P) const
{
	float planeSDF = lux::dot_product(-1.0 * normal, P - center);
	lux::Vector closestPt = P + planeSDF * normal;

	float noise = UTIL::NOISE::FSPerlin(closestPt, m_noiseParams.translate, m_noiseParams.roughness, m_noiseParams.octaves, m_noiseParams.frequency, m_noiseParams.fjump);
	float gamma = calcGamma(noise, fspntransition, gammaPlus, gammaMinus);
	float FSTN = calcTerrNoise(noise, gamma, amplitudePlus, amplitudeMinus);

	float pyro = planeSDF + FSTN;
	return pyro;
}

const lux::Vector terrain::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}