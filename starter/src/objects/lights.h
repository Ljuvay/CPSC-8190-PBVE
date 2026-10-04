#ifndef LIGHTS_H
#define LIGHTS_H

#include <memory>

#include "pbe.h"
#include "grid3d.h"

enum class lightType
{
	KEY,
	RIM,
	FILL
};

struct light
{
	lux::Vector pos;
	lux::Color color;
	std::unique_ptr<ScalarGrid3D> dsm;
	float intensity;
	lightType type;
};

#endif // !LIGHTS_H