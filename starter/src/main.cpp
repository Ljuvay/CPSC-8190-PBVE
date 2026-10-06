/*
Dylan Kauffman

Ray Marcher Entry Point

*/

#include "engine.h"
#include "renderSettings.h"

#include "noise.h"

int main(int argc, char** argv)
{
	renderSettings settings(argc, argv);

	std::cout << "Normal Perlin: " << UTIL::NOISE::perlin(lux::Vector(2.0, 3.0, 4.0)) << std::endl;
	std::cout << "Octave Perlin: " << UTIL::NOISE::FSPerlin(lux::Vector(0.01, 0.01, 0.01), lux::Vector(0.0, 0.0, 0.0), 1.01, 1.0, 2.0, 1.5) << std::endl;
	std::cout << "Octave Perlin: " << UTIL::NOISE::FSPerlin(lux::Vector(0.01, 0.01, 0.01), lux::Vector(0.0, 0.0, 0.0), 1.01, 3.0, 2.0, 1.5) << std::endl;
	std::cout << "Octave Perlin: " << UTIL::NOISE::FSPerlin(lux::Vector(0.01, 0.01, 0.01), lux::Vector(0.0, 0.0, 0.0), 1.01, 3.4, 2.0, 1.5) << std::endl;

	Engine RayEngine;
	RayEngine.init(settings);
	RayEngine.run(settings);
	RayEngine.cleanup();

	return 0;
}
