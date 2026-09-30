#ifndef SCENE_H
#define SCENE_H

#include <memory>
#include <limits>

#include "mesh.h"
#include "lights.h"
#include "objParser.h"
#include "levelSet.h"
#include "primitives.h"
#include "operations.h"
#include "pbe.h"
#include "renderSettings.h"
#include "grid3d.h"

class Scene
{
public:
	void init(const renderSettings& rS);
	void update(); // Really just needed for camera position updates
	const lux::ScalarField& getDensityField() const { return m_density; }
	const lux::ColorField& getColorField() const { return m_color;  }
	std::shared_ptr<lux::Camera> getCamera() const { return g_Camera; }
	
	void expandBounds(const lux::Vector& P);

	const lux::Vector& getLLC() const { return LLC; }
	const lux::Vector& getURC() const { return URC; }
	const std::shared_ptr<std::vector<light>> getLights() const { return m_lights; }

private:
	void initCamera(const renderSettings& rS, const int frameNum);

	lux::Vector LLC{ std::numeric_limits<float>::max(),std::numeric_limits<float>::max(),std::numeric_limits<float>::max() };
	lux::Vector URC{ std::numeric_limits<float>::lowest(),std::numeric_limits<float>::lowest(),std::numeric_limits<float>::lowest() };

	std::shared_ptr<lux::Camera> g_Camera;
	lux::ScalarField m_density;
	lux::ColorField m_color;

	std::shared_ptr<std::vector<light>> m_lights;

	renderSettings m_settings;
	int m_currentFrame = 0;

	// density compositions

	// Store myHumanoid as a pair. Pair.first() = m_density and Pair.second() = m_color
	std::pair<lux::ScalarField, lux::ColorField> myHumanoid();
};

#endif // !SCENE_H