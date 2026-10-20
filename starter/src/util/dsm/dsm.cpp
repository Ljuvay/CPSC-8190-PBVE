#include "dsm.h"

namespace UTIL
{
	namespace DSM 
	{
		
		ScalarGrid3D buildDSM(const lux::ScalarField& den, const float deltaS, const lux::Vector& LLC, const lux::Vector& URC, const uint32_t gridRes, const lux::Vector& lightPos)
		{
			std::cout << "Building a DSM at Pos: " << lightPos.X() << " " << lightPos.Y() << " " << lightPos.Z() << std::endl;

			ScalarGrid3D RayMarchGrid(LLC, URC, gridRes, gridRes, gridRes, 0);
			const lux::Vector XL = lightPos;

#pragma omp parallel for collapse(3) schedule(dynamic, 16)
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
}