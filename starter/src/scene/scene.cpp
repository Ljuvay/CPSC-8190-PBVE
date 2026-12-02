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

	/*
	Terrain
	*/

	auto terrainNoise = UTIL::NOISE::noiseParam();
	terrainNoise.translate = lux::Vector(231.0, 4813.0, 2.0);
	terrainNoise.octaves = 6.0;
	terrainNoise.fjump = 1.9;
	terrainNoise.frequency = 0.104;
	terrainNoise.roughness = 0.4;
	auto terrVol = new terrain(terrainNoise, lux::Vector(0.0, 1.0, 0.0), lux::Vector(0.0, 0.0, 0.0),
		0.45, 1.0, 20.0, 2.0, 0.5);
	auto terrainColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

	auto tree = [&](const lux::Vector& center)
		{
			auto cylinder = new CylinderVolume(center, lux::Vector(0.0, 1.0, 0.0), 0.2);
			auto topPlane = new PlaneVolume(lux::Vector(0.0, 7.0, 0.0), 5.0);
			auto bottomPlane = new PlaneVolume(lux::Vector(0.0, -3.0, 0.0), -1.0);
			auto cyl1 = new CutoutVolume(cylinder, topPlane);
			auto cyl12 = new CutoutVolume(cyl1, bottomPlane);

			auto cone1 = new ConeVolume(center + lux::Vector(0.0, 8.0, 0.0), lux::Vector(0.0, 1.0, 0.0), 1.0, 10.0 * PI / 180.0f);
			auto cone2 = new ConeVolume(center + lux::Vector(0.0, 4.0, 0.0), lux::Vector(0.0, 1.0, 0.0), 2.0, 10.0 * PI / 180.0f);
			auto cone3 = new ConeVolume(center + lux::Vector(0.0, 0.0, 0.0), lux::Vector(0.0, 1.0, 0.0), 3.5, 10.0 * PI / 180.0f);
			auto cone12 = new UnionVolume(cone1, cone2);
			auto cone123 = new UnionVolume(cone12, cone3);
			auto coneFi = new RotateVolume(cone123, lux::Vector(1.0, 0.0, 0.0), 90.0);

			auto fullTree = new UnionVolume(cyl12, coneFi);

			auto green = new lux::ConstantColor(lux::Color(0.224, 0.412, 0.192, 1.0));
			auto brown = new lux::ConstantColor(lux::Color(0.302, 0.208, 0.129, 1.0));
			auto color = new SelectColor(cyl12, cone123, brown, green);
			return std::pair<lux::ScalarField, lux::ColorField>(lux::ScalarField(fullTree), color);
		};

	auto tree1 = tree(lux::Vector(0.0, 0.0, 0.0));
	auto treeDensity = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(tree1.first),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	/*
	Santa Ajax
	*/

	auto puffNoise = UTIL::NOISE::noiseParam();
	puffNoise.octaves = 3.0;
	puffNoise.fjump = 1.9;
	puffNoise.frequency = 2.5;
	puffNoise.roughness = 0.5;

	//auto santahat = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/santahat/santahatnopuff.obj"), 1, 200); // commented out since hat takes awhile
	//auto ajax = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/ajax/smallerajax.obj"), 1, 200); // commented out since ajax takes awhile
	auto puffball = new pyroWedge(puffNoise, lux::Vector(0.0, 0.0, 0.0), 1.0, 1.0, 1.0);
	auto santahatColor = new lux::ConstantColor(lux::Color(1.0, 0.0, 0.0, 1.0));
	auto puffballColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

	/*
	Snowman
	*/

	auto snowman = [&](const lux::Vector& cen)
		{
			auto baseSphere = new lux::SphereVolume(cen + lux::Vector(0.0, 1.0, 0.0), 1.0);
			auto middleSphere = new lux::SphereVolume(cen + lux::Vector(0.0, 1.8, 0.0), 0.8);
			auto topSphere = new lux::SphereVolume(cen + lux::Vector(0.0, 2.4, 0.0), 0.6);
			auto snowballs1 = new UnionVolume(baseSphere, middleSphere);
			auto snowballs2 = new UnionVolume(snowballs1, topSphere);
			return snowballs2;
		};

	auto snowman1 = snowman(lux::Vector(5.0, 0.0, 0.0));

	/*
	Christmas Text
	*/
	//auto ChristmasTxt = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/MerryChristmas/MerryChristmasText.obj"), 1, 200); // commented out since big
	auto christmasTextColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 0.0, 1.0));

	/*
	Falling Snow
	*/

	/*
	Combine Volumes
	*/

	/*
	Combine Colors
	*/

	/*
	Velocity Field
	*/
	auto nsettings = UTIL::NOISE::noiseParam();
	nsettings.octaves = 3.0;
	nsettings.fjump = 1.9;
	nsettings.frequency = 2.5;
	nsettings.roughness = 0.5;

	m_noise = lux::ScalarField(
		new NoiseVolume(nsettings)
	);

	auto shift = [&](double x, double y, double z)
		{
			return warp(m_noise, identity() + lux::constant(lux::Vector(x, y, z)));
		};

	m_VectorField = lux::constant(lux::Vector(1.0, 0.0, 0.0)) * shift(0.0, 0.0, 0.0) +
		lux::constant(lux::Vector(0.0, 1.0, 0.0)) * shift(30.0, 0.0, 0.0) +
		lux::constant(lux::Vector(0.0, 0.0, 1.0)) * shift(0.0, 60.0, 0.0);

	m_density = treeDensity;

	m_color = tree1.second;
}

void Scene::update()
{
	initCamera(m_currentFrame);

	/*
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
	
	m_density = lux::ScalarField(density);*/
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

