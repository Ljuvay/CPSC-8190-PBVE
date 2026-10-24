#include <random>

#include "wedges.h"

noiseWedge::noiseWedge(const UTIL::NOISE::noiseParam& params, const float fade, const float radius, const float amplitude, const lux::Vector& center) :
	settings(params), fade(fade), radius(radius), amplitude(amplitude), centerFade(center) {}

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
	
	return amplitude * noise * func;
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

wispWedge::wispWedge(const uint32_t children, const double& den,
	const UTIL::NOISE::noiseParam& np1, const UTIL::NOISE::noiseParam& np2,
	const float clump, const lux::Vector& displacement, const lux::Vector& guide,
	const float scale, const lux::Vector& t, const lux::Vector& n, const lux::Vector& b,
	const int id) :
	numChildren(children), den(den), FSPN1(np1), FSPN2(np2), clump(clump),
	dP(displacement), Pguide(guide), Sguide(scale), t(t), n(n), b(b), id(id) {}

const lux::Vector xhat = lux::Vector(1.0, 0.0, 0.0);
const lux::Vector yhat = lux::Vector(0.0, 1.0, 0.0);
const lux::Vector zhat = lux::Vector(0.0, 0.0, 1.0);

const void wispWedge::bakeToGrid(ScalarGrid3D& grid) const
{
	std::mt19937 gen(id);
	std::uniform_real_distribution<float> dist(-1.0, 1.0);
	auto bakePoint = [&](const lux::Vector& p5)
		{
			int i, j, k;
			grid.wrld2Index(p5, i, j, k);

			if (i < 0 || j < 0 || k < 0 ||
				i + 1 >= grid.getNx() ||
				j + 1 >= grid.getNy() ||
				k + 1 >= grid.getNz()) {
				return;
			}
			for (int a = 0; a <= 1; ++a)
				for (int b = 0; b <= 1; ++b)
					for (int c = 0; c <= 1; ++c) {
						int ia = i + a;
						int ib = j + b;
						int ic = k + c;

						lux::Vector wIdx = grid.grid2Wrld(ia, ib, ic);
						float x0 = std::fabs(lux::dot_product(xhat, wIdx - p5) / grid.getdx());
						float y0 = std::fabs(lux::dot_product(yhat, wIdx - p5) / grid.getdy());
						float z0 = std::fabs(lux::dot_product(zhat, wIdx - p5) / grid.getdz());

						x0 = 1.0 - x0, y0 = 1.0 - y0, z0 = 1.0 - z0;

						float Wpqr = x0 * y0 * z0;
						float oldVal = grid.get(ia, ib, ic);
						float newVal = oldVal + den * Wpqr;
						grid.set(ia, ib, ic, newVal);
					}
		};
	for (int i = 0; i < numChildren; i++) {
		//Step 1
		lux::Vector p0{ dist(gen), dist(gen), dist(gen) };
		//Step 2
		lux::Vector p1 = p0 / p0.magnitude();
		//Step 3
		float noise1 = UTIL::NOISE::FSPerlin(p0, FSPN1.translate, FSPN1.roughness, FSPN1.octaves, FSPN1.frequency, FSPN1.fjump);
		float R = std::pow(std::fabs(noise1), clump);
		//Step 4
		lux::Vector p3 = R * p1;
		//Step 5
		lux::Vector cVec{ p3.X() * t + p3.Y() * n + p3.Z() * b };
		lux::Vector p4 = Pguide + (Sguide * cVec);
		//Step 6
		float noise2a = UTIL::NOISE::FSPerlin(p3, FSPN2.translate, FSPN2.roughness, FSPN2.octaves, FSPN2.frequency, FSPN2.fjump);
		float noise2b = UTIL::NOISE::FSPerlin(p3 + dP, FSPN2.translate, FSPN2.roughness, FSPN2.octaves, FSPN2.frequency, FSPN2.fjump);
		float noise2c = UTIL::NOISE::FSPerlin(p3 - dP, FSPN2.translate, FSPN2.roughness, FSPN2.octaves, FSPN2.frequency, FSPN2.fjump);
		lux::Vector D{ noise2a, noise2b, noise2c };
		//Step 7
		lux::Vector p5 = p4 + D;
		//Step 8
		bakePoint(p5);
	}
}
