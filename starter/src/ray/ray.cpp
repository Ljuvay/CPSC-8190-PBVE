#include "ray.h"

Ray::Ray(const lux::Vector& origin, const lux::Vector& direction)
{
	double T = 1;
	lux::Color L(0, 0, 0, 0);
	double s;
	lux::Vector = eye + direction * s;
	while (s < farPlane && T > Tmin)
	{
		float den = density->eval;
		if (den > 0.0)
		{
			float dT = exp(-ds * kappa * den);
			L += Cm->eval(X) * (1 - dT) * T / kappa;
			T *= dT;
		}
		X += direction * ds;
		s += ds;
	}
	L[3] = 1 - T;
	Return L
}