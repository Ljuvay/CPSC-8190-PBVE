#include "renderer.h"

OIIO_NAMESPACE_USING

void Renderer::init(std::shared_ptr<renderSettings> rS)
{
	m_renderSettings = rS;
	if(!m_renderSettings->color)
		m_RayMarcher = std::make_unique<RayMarcher>(m_renderSettings->sNear, m_renderSettings->sFar, m_renderSettings->kappa, m_renderSettings->deltaS, m_renderSettings->Tmin);
	else
	{
		for (light& l : *g_Scene.getLights())
		{
			if(l.type != lightType::RIM && !g_Scene.m_hasNoise)
				l.dsm = std::make_unique<ScalarGrid3D>(UTIL::DSM::buildDSM(g_Scene.getDensityField(), m_renderSettings->sDeltaS, g_Scene.getLLC(), g_Scene.getURC(), m_renderSettings->dsmRes, l.pos));
		}
		m_RayMarcher = std::make_unique<ColoredRayMarcher>(m_renderSettings->sNear, m_renderSettings->sFar, m_renderSettings->kappa, m_renderSettings->skappa, m_renderSettings->deltaS, m_renderSettings->Tmin, g_Scene.getLLC(), g_Scene.getURC(), m_renderSettings->gridRes, g_Scene.getLights());
	}
}

void Renderer::RenderFrame(const std::string& filename)
{
	std::vector<float> pixels(m_renderSettings->width * m_renderSettings->height * 4);

	auto camera = g_Scene.getCamera();
	auto density = g_Scene.getDensityField();
	auto color = g_Scene.getColorField();

	for (light& l : *g_Scene.getLights())
	{
		if (l.type == lightType::RIM || g_Scene.m_hasNoise)
		{
			l.dsm = std::make_unique<ScalarGrid3D>(UTIL::DSM::buildDSM(g_Scene.getDensityField(), m_renderSettings->sDeltaS, g_Scene.getLLC(), g_Scene.getURC(), m_renderSettings->dsmRes, l.pos));
		}
	}

#pragma omp parallel for schedule(dynamic)
	for (int px = 0; px < m_renderSettings->width; px++) {
		for (int py = 0; py < m_renderSettings->height; py++) {
			double x = (px + 0.5) / m_renderSettings->width;
			double y = (py + 0.5) / m_renderSettings->height;

			lux::Vector direction = camera->view(x, 1.0 - y);
			Ray thisRay(camera->eye(), direction);
			lux::Color thisPixel = m_RayMarcher->RayMarchOnePixel(thisRay, density, color);

			int x2 = (py * m_renderSettings->width + px) * 4;
			pixels[x2 + 0] = thisPixel[0];
			pixels[x2 + 1] = thisPixel[1];
			pixels[x2 + 2] = thisPixel[2];
			pixels[x2 + 3] = thisPixel[3];
		}
	}

	auto out = ImageOutput::create(filename);
	if (!out) return; //Error
	ImageSpec spec(m_renderSettings->width, m_renderSettings->height, 4, TypeDesc::FLOAT);
	out->open(filename, spec);
	out->write_image(TypeDesc::FLOAT, pixels.data());
	out->close();
}
