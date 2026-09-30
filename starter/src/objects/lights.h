#ifndef LIGHTS_H
#define LIGHTS_H

#include <memory>

#include "pbe.h"
#include "grid3d.h"

struct light
{
	lux::Vector pos;
	lux::Color color;
	std::unique_ptr<ScalarGrid3D> dsm;
};

#endif // !LIGHTS_H