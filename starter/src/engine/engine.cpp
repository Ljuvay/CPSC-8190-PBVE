#include "pbe.h"
#include "engine/engine.h"

void Engine::init(const renderSettings& rS)
{
	std::cout << "Engine Initializing\n";
	g_scene = std::make_unique<Scene>();
	m_renderer = std::make_unique<Renderer>(*g_scene);

	g_scene->init(rS);
	m_renderer->init(rS);
	std::cout << "Initialization Done\n";
}

void Engine::run(const renderSettings& rS)
{
	std::cout << "Render Starting\n";
	g_scene->update();
	m_renderer->RenderFrame(rS.width, rS.height, "output.exr");
	std::cout << "Render Finished\n";
}

void Engine::cleanup()
{
	std::cout << "Engine Closing\n";
	g_scene.release();
	m_renderer.release();
}