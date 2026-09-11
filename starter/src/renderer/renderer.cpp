#include "renderer/renderer.h"

void Renderer::init(const renderSettings& rS)
{
	m_RayMarcher = std::make_unique<RayMarcher>(rS.sNear, rS.sFar, rS.kappa, rS.deltaS, rS.Tmin);
}

void Renderer::RenderFrame(int width, int height, const std::string& filename)
{
	Imf::Array2D<Imf::Rgba> pixels;
	pixels.resizeErase(height, width);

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

			pixels[py][px] = Imf::Rgba(thisPixel[0], thisPixel[1], thisPixel[2], thisPixel[3]);
		}
	}

	Imf::RgbaOutputFile file(filename.c_str(), width, height, Imf::WRITE_RGBA);
	file.setFrameBuffer(&pixels[0][0], 1, width);
	file.writePixels(height);
}
