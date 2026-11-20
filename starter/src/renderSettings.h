#ifndef RENDERSETTINGS_H
#define RENDERSETTINGS_H

#include <cstdlib>
#include <cstdint>
#include <string>
#include <iostream>

/*
Settings that'll be input when running the program,
the settings here are the defaults, good for testing
*/

struct renderSettings
{
	renderSettings(int argc, char** argv)
	{
		for (int i = 1; i < argc; i++) {
			std::string input = argv[i];
			if (input == "-w") this->width = std::atoi(argv[++i]);
			else if (input == "-h") this->height = std::atoi(argv[++i]);
			else if (input == "-kappa") this->kappa = std::atof(argv[++i]);
			else if (input == "-skappa") this->skappa = std::atof(argv[++i]);
			else if (input == "-ds") this->deltaS = std::atof(argv[++i]);
			else if (input == "-sds") this->sDeltaS = std::atof(argv[++i]);
			else if (input == "-frames") this->frameCount = std::atoi(argv[++i]);
			else if (input == "-Tmin") this->Tmin = std::atof(argv[++i]);
			else if (input == "-sNear") this->sNear = std::atof(argv[++i]);
			else if (input == "-sFar") this->sFar = std::atof(argv[++i]);
			else if (input == "-camR") this->camR = std::atof(argv[++i]);
			else if (input == "-nRot") this->numRot = std::atof(argv[++i]);
			else if (input == "-camH") this->camH = std::atof(argv[++i]);
			else if (input == "-color") this->color = (std::atoi(argv[++i]) != 0);
			else if (input == "-gRes") this->gridRes = std::atoi(argv[++i]);
			else if (input == "-sRes") this->dsmRes = std::atoi(argv[++i]);
			else if (input == "-fOut") this->fileOut = argv[++i];
			else std::cout << input << " is not a valid parameter\n";
		}
	}

	std::string fileOut = "test";

	int width = 800; // Screen width
	int height = 600; // Screen height
	int frameCount = 120; // Number of frames

	uint32_t gridRes = 128;
	uint32_t dsmRes = 256;

	float skappa = 4.0f;
	float kappa = 1.0f; 
	float sDeltaS = 0.01f;
	float deltaS = 0.01f;
	float sNear = 0.001f;
	float sFar = 10.0f;
	float Tmin = 0.01f;
	float camR = 8.0; // Camera radius
	float numRot = 1.0; // Number of rotations within frame count
	float camH = 0.0; // Camera height

	bool color = false; // Do/Don't use colored ray marcher
};

#endif // !RENDERSETTINGS_H
