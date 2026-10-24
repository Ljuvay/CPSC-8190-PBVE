#include "rayMarcher.h"

lux::Color RayMarcher::RayMarchOnePixel(const Ray& r, const lux::ScalarField& den, const lux::ColorField& Cm)
{
	double T = 1;
	lux::Color L(0, 0, 0, 0);
	double s = sNear;
	lux::Vector X = r.origin + r.direction * sNear;
	while (s < sFar && T > Tmin)
	{
		float density = den->eval(X);
		if (density > 0.0)
		{
			float dT = exp(-deltaS * kappa * density);
			L += Cm->eval(X) * (1 - dT) * T / kappa;
			T *= dT;
		}
		X += r.direction * deltaS;
		s += deltaS;
	}
	L[3] = 1 - T;
	return L;
}

lux::Color ColoredRayMarcher::RayMarchOnePixel(const Ray& r, const lux::ScalarField& den, const lux::ColorField& Cm)
{
	double T = 1;
	lux::Color L(0, 0, 0, 0);
	double s = sNear;
	lux::Vector X = r.origin + r.direction * sNear;
	//const light& lt = (*m_lights)[0];

	while (s < sFar && T > Tmin)
	{
		float density = den->eval(X);
		if (density > 0.0)
		{
			float dT = exp(-deltaS * kappa * density);

			lux::Color Clights(0.0f, 0.0f, 0.0f, 0.0f);
			for (const light& l : *m_lights) {
				float TL = exp(-skappa * l.dsm->eval(X));
				Clights += l.color * TL * l.intensity;
			}
			L += Cm->eval(X) * Clights * (1 - dT) * T / kappa;
			T *= dT;
		}
		X += r.direction * deltaS;
		s += deltaS;
	}
	L[3] = 1 - T;
	return L;
}