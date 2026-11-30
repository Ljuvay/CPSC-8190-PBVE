#include "scene.h"

constexpr int DefaultFOV = 75;
constexpr float PI = 3.14159265358979323842;

constexpr float DT = 0.25f;
constexpr int STEPS = 3;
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

	LLC = lux::Vector(-15.0, -15.0, -15.0);
	URC = lux::Vector(15.0, 15.0, 15.0);

	auto bunny = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/bunny/bunny_fixed.obj"), 1, 150);
	auto box = new BoxVolume(lux::Vector(0.0, 17.55, 0.0), 4.0, 2.0); // 10.6 with rad 3.0;

	m_ears = new IntersectionVolume(bunny, box);
	m_body = new CutoutVolume(bunny, box);

	auto nsettings = UTIL::NOISE::noiseParam();
	nsettings.octaves = 3.0;
	nsettings.fjump = 1.9;
	nsettings.frequency = 2.5;
	nsettings.roughness = 0.5;

	m_noise = lux::ScalarField(
		new NoiseVolume(nsettings)
	);

	//lux::VectorField CPT = identity() - m_bunny * grad(m_bunny);

	//m_warpedNoise = warp(m_noise, CPT);

	auto shift = [&](double x, double y, double z)
		{
			return warp(m_noise, identity() + lux::constant(lux::Vector(x, y, z)));
		};

	m_VectorField = lux::constant(lux::Vector(1.0, 0.0, 0.0)) * shift(0.0, 0.0, 0.0) +
		lux::constant(lux::Vector(0.0, 1.0, 0.0)) * shift(30.0, 0.0, 0.0) +
		lux::constant(lux::Vector(0.0, 0.0, 1.0)) * shift(0.0, 60.0, 0.0);


	m_density = m_ears;

	auto green = new lux::ConstantColor(lux::Color(0.0, 1.0, 0.0, 1.0));
	auto white = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));
	m_color = white;
}

void Scene::update()
{
	initCamera(m_currentFrame);

	const float TADV = 1.0f;
	const float GAIN = 4.0f;

	float tAdv = m_currentFrame / static_cast<float>(m_settings->frameCount);
	float dt = (TADV * tAdv) / static_cast<float>(STEPS);

	lux::ScalarField ears = m_ears;
	for (int i = 0; i < STEPS; i++)
		 ears = lux::ScalarField(new AdvectVolume(ears, m_VectorField * lux::constant(GAIN), dt));

	auto both = new UnionVolume(m_body, ears);

	auto density = new ClampVolume(new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(both),
		std::shared_ptr<lux::Volume<float>>(
			new lux::ConstantVolume(0.01f)
		)
	), 0.0f, 1.0f);
	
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

