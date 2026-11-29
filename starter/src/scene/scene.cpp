#include "scene.h"

constexpr int DefaultFOV = 75;
constexpr float PI = 3.14159265358979323842;

constexpr float DT = 0.5f;
constexpr int STEPS = 2;
constexpr float MAX_DISP = 0.75;
constexpr float GAMMA = 1.0f;

void Scene::init(std::shared_ptr<renderSettings> rS)
{
	m_lights = std::make_shared<std::vector<light>>();
	g_Camera = std::make_shared<lux::Camera>();
	m_settings = rS;
	m_currentFrame = 0;
	m_hasNoise = true;
	initCamera(m_currentFrame);

	light keyLight{ lux::Vector(0.0f, 8.0f, 0.0f), lux::Color(1.0f, 1.0f, 1.0f,0.0f), nullptr, 0.6, lightType::KEY };
	m_lights->push_back(std::move(keyLight));

	LLC = lux::Vector(-5.0, -5.0, -5.0);
	URC = lux::Vector(5.0, 5.0, 5.0);

	auto bunny = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/bunny/bunny_fixed.obj"), 1, 400);
	m_bunny = lux::ScalarField(bunny);

	auto nsettings = UTIL::NOISE::noiseParam();
	nsettings.octaves = 2.0;
	nsettings.fjump = 1.9;
	nsettings.frequency = 1.5;
	nsettings.roughness = 0.5;

	m_noise = lux::ScalarField(
		new NoiseVolume(nsettings)
	);

	lux::VectorField CPT = identity() - m_bunny * grad(m_bunny);

	m_warpedNoise = warp(m_noise, CPT);

	auto shift = [&](double x, double y, double z)
		{
			return warp(m_noise, identity() + lux::constant(lux::Vector(x, y, z)));
		};

	m_VectorField = lux::constant(lux::Vector(1.0, 0.0, 0.0)) * shift(0.0, 0.0, 0.0) +
		lux::constant(lux::Vector(0.0, 1.0, 0.0)) * shift(30.0, 0.0, 0.0) +
		lux::constant(lux::Vector(0.0, 0.0, 1.0)) * shift(0.0, 60.0, 0.0);


	m_density = m_bunny;

	m_color = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));
}

void Scene::update()
{
	initCamera(m_currentFrame);
		
	float magnitude{};

	if (m_currentFrame < 60)
	{
		magnitude = MAX_DISP * static_cast<float>(m_currentFrame) / 60.0f;
	}
	else
	{
		magnitude = MAX_DISP;
	}

	lux::ScalarField displaced = m_bunny + lux::constant(magnitude) * pow(abs(m_warpedNoise), GAMMA);

	lux::ScalarField current = displaced;
	const float TADV = 1.0f;
	const float GAIN = 3.0f;

	float tAdv = (m_currentFrame >= 60) ? (m_currentFrame - 60) / 60.0f : 0.0f;
	float dt = (TADV * tAdv) / static_cast<float>(STEPS);

	current = displaced;
	for (int i = 0; i < STEPS; i++)
		current = lux::ScalarField(new AdvectVolume(current, m_VectorField * lux::constant(GAIN), dt));

	auto density = new ClampVolume(new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(current),
		std::shared_ptr<lux::Volume<float>>(
			new lux::ConstantVolume(0.01f)
		)
	), 0.0f, 1.0f);
	/*
	auto newGrid = std::make_shared<ScalarGrid3D>(
		LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, 0);

	StampIt(*newGrid, *density, stampOps::REPLACE);

	m_scalarGrid = newGrid;

	m_density = lux::ScalarField(new GriddedVolume<float>(m_scalarGrid.get()));
	*/
	m_density = lux::ScalarField(density);
	m_currentFrame++;
}

void Scene::initCamera(const int frameNum)
{
	const float totalDeg = 360.0 * m_settings->numRot;
	const float DegPerFrame = totalDeg * ((float)frameNum / (float)m_settings->frameCount);

	const float rot = (180.0 + DegPerFrame) * PI / 180.0;

	lux::Vector target(0.0, 0.0, 0.0);

	lux::Vector eye(
		target.X() + m_settings->camR * sin(rot),
		m_settings->camH,
		target.Z() + m_settings->camR * cos(rot)
	);

	for (light& lt : *m_lights)
	{
		if (lt.type == lightType::RIM) {
			lt.pos[0] = target.X() - m_settings->camR * sin(rot);
			lt.pos[1] = target.Y();
			lt.pos[2] = target.Z() - m_settings->camR * cos(rot);
		}
	}

	lux::Vector curView = (target - eye).unitvector();
	lux::Vector upVec(0.0, 1.0, 0.0);

	g_Camera->setEyeViewUp(eye, curView, upVec);
	g_Camera->setFov(DefaultFOV);
	g_Camera->setAspectRatio((float)m_settings->width / (float)m_settings->height);
	g_Camera->setNearPlane((float)m_settings->sNear);
	g_Camera->setFarPlane((float)m_settings->sFar);
}

void Scene::expandBounds(const lux::Vector& P)
{
	LLC = lux::Vector(std::min(LLC.X(), P.X()),
		std::min(LLC.Y(), P.Y()),
		std::min(LLC.Z(), P.Z()));
	URC = lux::Vector(std::max(URC.X(), P.X()),
		std::max(URC.Y(), P.Y()),
		std::max(URC.Z(), P.Z()));
}

