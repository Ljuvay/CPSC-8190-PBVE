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
			if(l.type != lightType::RIM)
				l.dsm = std::make_unique<ScalarGrid3D>(UTIL::DSM::buildDSM(g_Scene.getDensityField(), rS.deltaS, g_Scene.getLLC(), g_Scene.getURC(), rS.dsmRes, l.pos));
		}
		m_RayMarcher = std::make_unique<ColoredRayMarcher>(rS.sNear, rS.sFar, rS.kappa, rS.skappa, rS.deltaS, rS.Tmin, g_Scene.getLLC(), g_Scene.getURC(), rS.gridRes, g_Scene.getLights());
	}
}

void Renderer::RenderFrame(const renderSettings& rS, const std::string& filename)
{
	std::vector<float> pixels(rS.width * rS.height * 4);

	auto camera = g_Scene.getCamera();
	auto density = g_Scene.getDensityField();
	auto color = g_Scene.getColorField();

	for (light& l : *g_Scene.getLights())
	{
		if (l.type == lightType::RIM)
		{
			l.dsm = std::make_unique<ScalarGrid3D>(UTIL::DSM::buildDSM(g_Scene.getDensityField(), rS.deltaS, g_Scene.getLLC(), g_Scene.getURC(), rS.dsmRes, l.pos));
		}
	}

#pragma omp parallel for schedule(dynamic)
	for (int px = 0; px < rS.width; px++) {
		for (int py = 0; py < rS.height; py++) {
			double x = (px + 0.5) / rS.width;
			double y = (py + 0.5) / rS.height;

			lux::Vector direction = camera->view(x, 1.0 - y);
			Ray thisRay(camera->eye(), direction);
			lux::Color thisPixel = m_RayMarcher->RayMarchOnePixel(thisRay, density, color);

			int x2 = (py * rS.width + px) * 4;
			pixels[x2 + 0] = thisPixel[0];
			pixels[x2 + 1] = thisPixel[1];
			pixels[x2 + 2] = thisPixel[2];
			pixels[x2 + 3] = thisPixel[3];
		}
	}

	auto out = ImageOutput::create(filename);
	if (!out) return; //Error
	ImageSpec spec(rS.width, rS.height, 4, TypeDesc::FLOAT);
	out->open(filename, spec);
	out->write_image(TypeDesc::FLOAT, pixels.data());
	out->close();
}
