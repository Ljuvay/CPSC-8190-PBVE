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

			lux::Color Clights(0.0f, 0.0f, 0.0f, 1.0f);
			for (const light& l : *m_lights) {
				float TL = exp(-kappa * l.dsm->eval(X));
				Clights += l.color * TL;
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

namespace DSM
{
	ScalarGrid3D buildDSM(const lux::ScalarField& den, const float deltaS, const lux::Vector& LLC, const lux::Vector& URC, const uint32_t gridRes, const lux::Vector& lightPos)
	{
		std::cout << "Building a DSM at Pos: " << lightPos.X() << " " << lightPos.Y() << " " << lightPos.Z() << std::endl;
		//Light emitted a Xl
	//must travel to the ray march point x
	//nl = (Xl-x)/mag(Xl-x)
	//Cs(x) = Cm(x)*CL*TL(x)
	//color mult is comp by comp (r0g0b0) * (r1g1b1) = (r0r1,g0g1,b0b1)

		ScalarGrid3D RayMarchGrid(LLC, URC, gridRes, gridRes, gridRes, 0);
		const lux::Vector XL = lightPos;

		for (int i = 0; i < gridRes; i++)
			for (int j = 0; j < gridRes; j++)
				for (int k = 0; k < gridRes; k++)
				{
					double TL = 1;
					double arg = 0.0;

					lux::Vector X = RayMarchGrid.grid2Wrld(i, j, k);

					if (den->eval(X) <= 0.0) continue;

					lux::Vector toLight = XL - X;
					double sMax = sqrt(toLight.X() * toLight.X() + toLight.Y() * toLight.Y() + toLight.Z() * toLight.Z());
					lux::Vector lightDir = toLight / sMax;

					lux::Vector Xc = X;
					double s = 0.0;

					while (s < sMax)
					{
						arg += den->eval(X) * deltaS;
						X += lightDir * deltaS;
						s += deltaS;
					}
					RayMarchGrid.set(i, j, k, arg);
				}
		std::cout << "DSM DONE\n";
		return RayMarchGrid;
	}
}