#ifndef LEVELSET_H
#define LEVELSET_H

#include "pbe.h"
#include "grid3d.h"
#include "mesh.h"
#include "ray.h"
#include "geom.h"

#include <omp.h>
#include <limits>
#include <algorithm>
#include <utility>

namespace UTIL {
	namespace LEVELSET
	{
		GriddedVolume<float>* fromMesh(const Mesh& mesh, float bandwidth, uint16_t resolution);
	}
}

#endif // !LEVELSET_H
