#ifndef RENDERSETTINGS_H
#define RENDERSETTINGS_H

#include <cstdint>

/*
Settings that'll be input when running the program,
the settings here are the defaults, good for testing
*/

struct renderSettings
{
	int width = 800; // Screen width
	int height = 600; // Screen height
	int frameCount = 120; // Number of frames

	uint32_t gridRes = 128;
	uint32_t dsmRes = 256;

	float skappa = 4.0f;
	float kappa = 1.0f; 
	float deltaS = 0.01f;
	float sNear = 0.001f;
	float sFar = 10.0f;
	float Tmin = 0.01f;
	float camR = 8.0; // Camera radius
	float numRot = 1.0; // Number of rotations within frame count
	float camH = -4.0; // Camera height

	bool color = false; // Do/Don't use colored ray marcher
};

#endif // !RENDERSETTINGS_H
