#ifndef RAYMARCHER_H
#define RAYMARCHER_H

#include "pbe.h"
#include "ray/ray.h"

class RayMarcher
{
public:
	RayMarcher(const float& sNear, const float& sFar, const float& kappa, const float& deltaS, const float& Tmin) :
		sNear(sNear), sFar(sFar), kappa(kappa), deltaS(deltaS), Tmin(Tmin) {}

	lux::Color RayMarchOnePixel(const Ray& r, const lux::ScalarField& den, const lux::ColorField& Cm);

	void setNear(float sNear) { this->sNear = sNear; }
	void setFar(float sFar) { this->sFar = sFar; }

private:
	float sNear,
		sFar,
		kappa,
		deltaS,
		Tmin;

};

#endif // !RAYMARCHER_H
