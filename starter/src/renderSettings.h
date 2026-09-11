#ifndef RENDERSETTINGS_H
#define RENDERSETTINGS_H

/*
Settings that'll be input when running the program,
the settings here are the defaults, good for testing
*/

struct renderSettings
{
	int width = 800;
	int height = 600;
	int frameCount = 120;
	float kappa = 4.0f;
	float deltaS = 0.01f;
	float sNear = 0.1f;
	float sFar = 20.0f;
	float Tmin = 0.01f;
};

#endif // !RENDERSETTINGS_H
