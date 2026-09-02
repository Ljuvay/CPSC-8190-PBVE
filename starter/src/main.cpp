/*
Dylan Kauffman

Ray Marcher Entry Point

*/

#include "engine/engine.h" //Shorten with makefile

int main()
{
	Engine RayEngine;
	RayEngine.init();
	RayEngine.run();
	RayEngine.cleanup();
}