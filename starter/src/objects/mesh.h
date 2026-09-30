#ifndef MESH_H
#define MESH_H

#include "Vector.h"
#include <cstdint>
#include <vector>
#include <utility>

struct Mesh
{
	std::vector<lux::Vector> vertices;
	std::vector<lux::Vector> normals;
	std::vector<uint32_t> indices;
	std::vector<std::pair<float, float>> uvs;
};

#endif // !MESH_H
