#ifndef RENDERER_H
#define RENDERER_H

#include <omp.h>

#include <OpenImageIO/imageio.h>

#include "rayMarcher/rayMarcher.h"
#include "scene/scene.h"
#include "renderSettings.h"

class Renderer
{
public:
	Renderer(Scene& scene) :
		g_Scene(scene) {}
	void init(const renderSettings& rS);
	void RenderFrame(int width, int height, const std::string& filename);

private:
	Scene& g_Scene;
	std::unique_ptr<RayMarcher> m_RayMarcher;
};

#endif // !RENDERER_H
