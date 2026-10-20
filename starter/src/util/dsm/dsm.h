#ifndef DSM_H
#define DSM_H

#include <vector>
#include <cmath>
#include <cstdint>
#include <omp.h>

#include "grid3d.h"
#include "pbe.h"

namespace UTIL
{
	namespace DSM
	{
		ScalarGrid3D buildDSM(const lux::ScalarField& den, const float deltaS, const lux::Vector& LLC, const lux::Vector& URC, const uint32_t gridRes, const lux::Vector& lightPos);
	}
}

#endif // !DSM_H
