/*
Dylan Kauffman

Ray Marcher Entry Point

*/

#include "engine.h"
#include "renderSettings.h"

renderSettings inputArgs(int argc, char** argv)
{
	renderSettings rSettings;
	for (int i = 1; i < argc - 1; i++)
	{
		std::string input = argv[i];
		if (input == "-w") rSettings.width = std::atoi(argv[++i]);
		else if (input == "-h") rSettings.height = std::atoi(argv[++i]);
		else if (input == "-kappa") rSettings.kappa = std::atof(argv[++i]);
		else if (input == "-skappa") rSettings.skappa = std::atof(argv[++i]);
		else if (input == "-ds") rSettings.deltaS = std::atof(argv[++i]);
		else if (input == "-frames") rSettings.frameCount = std::atoi(argv[++i]);
		else if (input == "-Tmin") rSettings.Tmin = std::atof(argv[++i]);
		else if (input == "-sNear") rSettings.sNear = std::atof(argv[++i]);
		else if (input == "-sFar") rSettings.sFar = std::atof(argv[++i]);
		else if (input == "-camR") rSettings.camR = std::atof(argv[++i]);
		else if (input == "-nRot") rSettings.numRot = std::atof(argv[++i]);
		else if (input == "-camH") rSettings.camH = std::atof(argv[++i]);
		else if (input == "-color") rSettings.color = (std::atoi(argv[++i]) != 0);
		else if (input == "-gRes") rSettings.gridRes = std::atoi(argv[++i]);
		else if (input == "-sRes") rSettings.dsmRes = std::atoi(argv[++i]);
		else std::cout << input << " is not a valid parameter\n";
	}
	return rSettings;
}

int main(int argc, char** argv)
{
	renderSettings settings = inputArgs(argc, argv);

	Engine RayEngine;
	RayEngine.init(settings);
	RayEngine.run(settings);
	RayEngine.cleanup();

	return 0;
}
