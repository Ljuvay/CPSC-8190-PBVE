/*
Dylan Kauffman

Ray Marcher Entry Point

*/

#include "engine.h"
#include "renderSettings.h"

int main(int argc, char** argv)
{
	renderSettings settings(argc, argv);
	Engine RayEngine;
	RayEngine.init(settings);
	RayEngine.run(settings);
	RayEngine.cleanup();

	return 0;
}
