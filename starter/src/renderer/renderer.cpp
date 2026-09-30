#include "renderer.h"

OIIO_NAMESPACE_USING

void Renderer::init(const renderSettings& rS)
{
	if(!rS.color)
		m_RayMarcher = std::make_unique<RayMarcher>(rS.sNear, rS.sFar, rS.kappa, rS.deltaS, rS.Tmin);
	else
	{
		for (light& l : *g_Scene.getLights())
		{
			l.dsm = std::make_unique<ScalarGrid3D>(DSM::buildDSM(g_Scene.getDensityField(), rS.deltaS, g_Scene.getLLC(), g_Scene.getURC(), rS.gridRes, l.pos));
		}
		m_RayMarcher = std::make_unique<ColoredRayMarcher>(rS.sNear, rS.sFar, rS.kappa, rS.deltaS, rS.Tmin, g_Scene.getLLC(), g_Scene.getURC(), rS.gridRes, g_Scene.getLights());
	}
}

void Renderer::RenderFrame(int width, int height, const std::string& filename)
{
	std::vector<float> pixels(width * height * 4);

	auto camera = g_Scene.getCamera();
	auto density = g_Scene.getDensityField();
	auto color = g_Scene.getColorField();

#pragma omp parallel for schedule(dynamic)
	for (int px = 0; px < width; px++) {
		for (int py = 0; py < height; py++) {
			double x = (px + 0.5) / width;
			double y = (py + 0.5) / height;

			lux::Vector direction = camera->view(x, 1.0 - y);
			Ray thisRay(camera->eye(), direction);
			lux::Color thisPixel = m_RayMarcher->RayMarchOnePixel(thisRay, density, color);

			int x2 = (py * width + px) * 4;
			pixels[x2 + 0] = thisPixel[0];
			pixels[x2 + 1] = thisPixel[1];
			pixels[x2 + 2] = thisPixel[2];
			pixels[x2 + 3] = thisPixel[3];
		}
	}

	auto out = ImageOutput::create(filename);
	if (!out) return; //Error
	ImageSpec spec(width, height, 4, TypeDesc::FLOAT);
	out->open(filename, spec);
	out->write_image(TypeDesc::FLOAT, pixels.data());
	out->close();
}
