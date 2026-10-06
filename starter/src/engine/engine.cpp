#include "pbe.h"
#include "engine.h"

void Engine::init(const renderSettings& rS)
{
	m_renderSettings = std::make_shared<renderSettings>(rS);
	std::cout << "Engine Initializing\n";
	g_scene = std::make_unique<Scene>();
	g_scene->init(m_renderSettings);
	std::cout << "engine t1" << std::endl;
	m_renderer = std::make_unique<Renderer>(*g_scene);
	m_renderer->init(m_renderSettings);
	std::cout << "Initialization Done\n";
}

void Engine::run(const renderSettings& rS)
{
	std::cout << "Render Starting\n";
	for (int currFrame = 0; currFrame < rS.frameCount; currFrame++) {
		auto frameStart = std::chrono::high_resolution_clock::now();
		std::cout << "Rendering Frame " << currFrame << std::endl;
		g_scene->update();

		std::ostringstream frameName;
		frameName << "Dckauff_Ajax" << "." << std::setw(4) << std::setfill('0') << currFrame << ".exr";

		m_renderer->RenderFrame(frameName.str());
		auto frameEnd = std::chrono::high_resolution_clock::now();
		auto duration_min = std::chrono::duration_cast<std::chrono::minutes>(frameEnd - frameStart).count();
		auto duration_milli = std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - frameStart).count();
		std::cout << "Frame time was: " << duration_min << " minutes / " << duration_milli << " milliseconds\n";
	}
	std::cout << "Render Finished\n";
}

void Engine::cleanup()
{
	std::cout << "Engine Closing\n";
	g_scene.release();
	m_renderer.release();
}