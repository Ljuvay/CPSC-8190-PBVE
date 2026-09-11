#ifndef ENGINE_H
#define ENGINE_H

#include <memory>
#include <sstream>
#include <iomanip>

#include "scene/scene.h"
#include "renderer/renderer.h"
#include "renderSettings.h"

class Engine
{
public:
	void init(const renderSettings& rS);
	void run(const renderSettings& rS);
	void cleanup();

private:
	std::unique_ptr<Scene> g_scene;
	std::unique_ptr<Renderer> m_renderer;
};

#endif //!ENGINE_H