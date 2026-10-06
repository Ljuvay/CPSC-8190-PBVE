#ifndef RENDERER_H
#define RENDERER_H

#include <omp.h>
#include <memory>
#include <string>
#include <vector>

#include <OpenImageIO/imageio.h>

#include "rayMarcher.h"
#include "scene.h"
#include "renderSettings.h"
#include "grid3d.h"
#include "uTypes.h"
#include "pbe.h"

class Renderer
{
public:
	Renderer(Scene& scene) :
		g_Scene(scene) {}
	void init(std::shared_ptr<renderSettings> rS);
	void RenderFrame(const std::string& filename);

private:
	Scene& g_Scene;
	std::shared_ptr<renderSettings> m_renderSettings = nullptr;
	std::unique_ptr<RayMarcher> m_RayMarcher = nullptr;
};

#endif // !RENDERER_H
