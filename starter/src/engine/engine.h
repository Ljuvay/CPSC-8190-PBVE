#ifndef ENGINE_H
#define ENGINE_H

#include <memory>
#include <sstream>
#include <iomanip>
#include <chrono>

#include "scene.h"
#include "renderer.h"
#include "renderSettings.h"

class Engine
{
public:
	void init(const renderSettings& rS);
	void run(const renderSettings& rS);
	void cleanup();

private:
	std::shared_ptr<renderSettings> m_renderSettings;
	std::unique_ptr<Scene> g_scene;
	std::unique_ptr<Renderer> m_renderer;
};

#endif //!ENGINE_H