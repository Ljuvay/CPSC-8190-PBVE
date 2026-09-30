#include "pbe.h"
#include "engine.h"

void Engine::init(const renderSettings& rS)
{
	std::cout << "Engine Initializing\n";
	g_scene = std::make_unique<Scene>();
	g_scene->init(rS);

	m_renderer = std::make_unique<Renderer>(*g_scene);
	m_renderer->init(rS);
	std::cout << "Initialization Done\n";
}

void Engine::run(const renderSettings& rS)
{
	std::cout << "Render Starting\n";
	for (int currFrame = 0; currFrame < rS.frameCount; currFrame++) {
		std::cout << "Rendering Frame " << currFrame << std::endl;
		g_scene->update();

		std::ostringstream frameName;
		frameName << "Dckauff_Bunny" << "." << std::setw(4) << std::setfill('0') << currFrame << ".exr";

		m_renderer->RenderFrame(rS.width, rS.height, frameName.str());
	}
	std::cout << "Render Finished\n";
}

void Engine::cleanup()
{
	std::cout << "Engine Closing\n";
	g_scene.release();
	m_renderer.release();
}