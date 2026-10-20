#ifndef SCENE_H
#define SCENE_H

#include <memory>
#include <limits>
#include <vector>
#include <iostream>

#include "wedges.h"
#include "mesh.h"
#include "lights.h"
#include "uTypes.h"
#include "primitives.h"
#include "operations.h"
#include "pbe.h"
#include "renderSettings.h"
#include "grid3d.h"

class Scene
{
public:
	void init(std::shared_ptr<renderSettings> rS);
	void update();

	void expandBounds(const lux::Vector& P);

	const lux::ScalarField& getDensityField() const { return m_density; }
	const lux::ColorField& getColorField() const { return m_color;  }
	std::shared_ptr<lux::Camera> getCamera() const { return g_Camera; }
	std::shared_ptr<std::vector<light>> getLights() const { return m_lights; }
	const lux::Vector& getLLC() const { return LLC; }
	const lux::Vector& getURC() const { return URC; }

	bool m_hasNoise = false;
private:
	void initCamera(const int frameNum);

	std::shared_ptr<renderSettings> m_settings;

	std::pair<lux::ScalarField, lux::ColorField> myHumanoid();
	std::pair<lux::ScalarField, lux::ColorField> m_Humanoid;

	lux::Vector LLC{ std::numeric_limits<float>::max(),std::numeric_limits<float>::max(),std::numeric_limits<float>::max() };
	lux::Vector URC{ std::numeric_limits<float>::lowest(),std::numeric_limits<float>::lowest(),std::numeric_limits<float>::lowest() };

	std::vector<std::shared_ptr<pyroWedge>> m_nWedges; //stores varying wedges to be updated in the update loop

	std::shared_ptr<lux::Camera> g_Camera;
	std::shared_ptr<ScalarGrid3D> m_scalarGrid;
	lux::ScalarField m_density;
	lux::ColorField m_color;
	std::shared_ptr<std::vector<light>> m_lights;

	int m_currentFrame = 0;
};

#endif // !SCENE_H