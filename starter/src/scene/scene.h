#ifndef SCENE_H
#define SCENE_H

#include <memory>

#include "shapes/primitives.h"
#include "shapes/operations.h"
#include "pbe.h"
#include "renderSettings.h"

class Scene
{
public:
	void init(const renderSettings& rS);
	void update(); // Really just needed for camera position updates
	lux::ScalarField getDensityField() const { return m_density; }
	lux::ColorField getColorField() const { return m_color;  }
	std::shared_ptr<lux::Camera> getCamera() const { return g_Camera; }
private:
	void initCamera(const int width, const int height, const float sNear, const float sFar);

	std::shared_ptr<lux::Camera> g_Camera;
	lux::ScalarField m_density;
	lux::ColorField m_color;
};

#endif // !SCENE_H