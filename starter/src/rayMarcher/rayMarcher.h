#ifndef RAYMARCHER_H
#define RAYMARCHER_H

#include <cstdint>
#include <vector>
#include <memory>
#include <algorithm>
#include <cmath>

#include "pbe.h"
#include "ray.h"
#include "grid3d.h"
#include "lights.h"

class RayMarcher
{
public:
	RayMarcher(const float& sNear, const float& sFar, const float& kappa, const float& deltaS, const float& Tmin) :
		sNear(sNear), sFar(sFar), kappa(kappa), deltaS(deltaS), Tmin(Tmin) {
		std::cout << "normal ray marcher built" << std::endl;
	}
	virtual ~RayMarcher() = default;

	virtual lux::Color RayMarchOnePixel(const Ray& r, const lux::ScalarField& den, const lux::ColorField& Cm);

	void setNear(float sNear) { this->sNear = sNear; }
	void setFar(float sFar) { this->sFar = sFar; }

protected:
	float sNear,
		sFar,
		kappa,
		deltaS,
		Tmin;
};

class ColoredRayMarcher : public RayMarcher
{
public:
	ColoredRayMarcher(const float& sNear, const float& sFar, const float& kappa, const float& sKappa, const float& deltaS, const float& Tmin,
		const lux::Vector& LLC, const lux::Vector& URC, uint32_t gridRes, std::shared_ptr<std::vector<light>> lights) :
		RayMarcher(sNear, sFar, kappa, deltaS, Tmin),
		LLC(LLC), URC(URC), gridRes(gridRes), skappa(sKappa),
		m_lights(std::move(lights))  {
		std::cout << "color ray marcher built" << std::endl;
	}

	lux::Color RayMarchOnePixel(const Ray& r, const lux::ScalarField& den, const lux::ColorField& Cm) override;

private:
	uint32_t gridRes;
	lux::Vector LLC, URC; // Scene Max/Min Bounds
	std::shared_ptr<std::vector<light>> m_lights;
	float skappa;
};

#endif // !RAYMARCHER_H
