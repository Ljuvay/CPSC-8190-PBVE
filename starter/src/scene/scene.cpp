#include "scene.h"
#include <random>
#include <algorithm>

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

	LLC = lux::Vector(-7.0, -2.0, -7.0);
	URC = lux::Vector(7.0, 12.0, 7.0);

	/*
	Terrain
	*/

	auto terrainNoise = UTIL::NOISE::noiseParam();
	terrainNoise.translate = lux::Vector(231.0, 4813.0, 2.0);
	terrainNoise.octaves = 3.0;
	terrainNoise.fjump = 0.4;
	terrainNoise.frequency = 0.208;
	terrainNoise.roughness = 0.4;
	auto terrVol = new terrain(terrainNoise, lux::Vector(0.0, 1.0, 0.0), lux::Vector(0.0, 0.0, 0.0),
		1.2, 1.0, 1.0, 0.0, 0.5);
	auto terrainColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

	auto tree = [&](const lux::Vector& center, float scale)
		{
			auto cylinder = new CylinderVolume(center + lux::Vector(0.0, 0.0, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.25);
			auto topPlane = new PlaneVolume(lux::Vector(0.0, 1.0, 0.0), -(center.Y() + 1.0));
			auto bottomPlane = new PlaneVolume(lux::Vector(0.0, -1.0, 0.0), center.Y() - 4.0);
			auto cyl1 = new CutoutVolume(cylinder, topPlane);
			auto cyl12 = new CutoutVolume(cyl1, bottomPlane);

			auto cone1 = new ConeVolume(center + lux::Vector(0.0, 3.0, 0.0), lux::Vector(0.0, -1.0, 0.0), 2.5, 10.0 * PI / 180.0f);
			auto cone2 = new ConeVolume(center + lux::Vector(0.0, 2.0, 0.0), lux::Vector(0.0, -1.0, 0.0), 3.0, 12.5 * PI / 180.0f);
			auto cone3 = new ConeVolume(center + lux::Vector(0.0, 1.0, 0.0), lux::Vector(0.0, -1.0, 0.0), 3.5, 15.0 * PI / 180.0f);
			auto cone12 = new UnionVolume(cone1, cone2);
			auto cone123 = new UnionVolume(cone12, cone3);
			auto coneFi = new RotateVolume(cone123, lux::Vector(1.0, 0.0, 0.0), 180.0 * PI / 180.0f);

			lux::ScalarField scaleCyl(new ScaleVolume(cyl12, scale));
			lux::ScalarField scaleCone(new ScaleVolume(cone123, scale));

			auto fullTree = new UnionVolume(scaleCyl, scaleCone);

			auto green = new lux::ConstantColor(lux::Color(0.224, 0.412, 0.192, 1.0));
			auto brown = new lux::ConstantColor(lux::Color(0.302, 0.208, 0.129, 1.0));
			
			auto cylMask = new MaskVolume(scaleCyl);
			auto coneMask = new MaskVolume(scaleCone);
			
			auto cylPriority = new DivideField<float>(
				std::shared_ptr<lux::Volume<float>>(cylMask),
				std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f)));

			auto color = new SelectColor(cylPriority, coneMask, brown, green);
			return std::pair<lux::ScalarField, lux::ColorField>(lux::ScalarField(fullTree), color);
		};

	const int TREE_COUNT = 40;
	const float MAX_XZ = 10.0f;
	std::random_device rd;
	std::mt19937 gen(1);
	std::uniform_real_distribution<float> dist(-1, 1);
	std::uniform_real_distribution<float> scaleDist(0.5f, 0.7f);
	lux::ScalarField forestVolume;
	lux::ColorField forestColor;
	for (int i{}; i < TREE_COUNT; i++)
	{
		float x{}, z{};

		do {
			x = dist(gen) * MAX_XZ;
			z = dist(gen) * MAX_XZ;
		} while (!(x < 3.0f || z < -5.0f || z > 5.0f));

		auto location = lux::Vector(x, 4.0, z);
		auto newtree = tree(location, scaleDist(gen));
		lux::ScalarField addTree(newtree.first);
		lux::ColorField addColor(newtree.second);
		if (i == 0) { forestVolume = addTree; forestColor = addColor; }
		else { 
			auto oldForest = forestVolume;
			forestVolume = lux::ScalarField(new UnionVolume(oldForest, addTree));
			forestColor = new SelectColor(addTree, oldForest, addColor, forestColor);
		}
	}

	auto treeDensity = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(forestVolume),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	/*
	Santa Ajax
	*/

	auto puffNoise = UTIL::NOISE::noiseParam();
	puffNoise.octaves = 3.0;
	puffNoise.fjump = 0.1;
	puffNoise.frequency = 2.5;
	puffNoise.roughness = 0.5;

	auto santahat = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/santahat/translatedsantahat.obj"), 1, 200); // commented out since hat takes awhile
	auto ajax = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/ajax/santaAjax.obj"), 1, 200); // commented out since ajax takes awhile
	
	const float AJAX_SCALE = 1.0f;
	const float HAT_SCALE = 1.0f;
	lux::ScalarField ajaxScaled(new ScaleVolume(ajax, AJAX_SCALE));
	lux::ScalarField ajaxTranslate(new TranslateVolume(ajaxScaled, lux::Vector(0.0, 0.0, 0.0)));
	lux::ScalarField hatScaled(new ScaleVolume(santahat, HAT_SCALE));
	lux::ScalarField hatTranslate(new TranslateVolume(hatScaled, lux::Vector(0.0, 0.0, 0.0)));

	lux::ScalarField puffball(new pyroWedge(puffNoise, lux::Vector(2.9, 1.9, 2.4), 0.1, 1.0, 1.0));
	auto ajaxColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));
	auto santahatColor = new lux::ConstantColor(lux::Color(1.0, 0.0, 0.0, 1.0));
	auto puffballColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

	lux::ScalarField hatAndPuff(new UnionVolume(hatTranslate, puffball));
	auto hatAndPuffColor = new SelectColor(hatTranslate, puffball, santahatColor, puffballColor);

	lux::ScalarField santaAjaxDensity(new UnionVolume(ajaxTranslate, hatAndPuff));
	
	auto santaDensityScaled = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(santaAjaxDensity),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	auto santaAjaxColor = new SelectColor(hatAndPuff, ajaxTranslate, hatAndPuffColor, ajaxColor);

	/*
	Snowman
	*/

	auto snowman = [&](const lux::Vector& cen, float theta, float scale)
		{
			auto baseSphere = new lux::SphereVolume(cen + lux::Vector(0.0, 1.0, 0.0), 0.7);
			auto middleSphere = new lux::SphereVolume(cen + lux::Vector(0.0, 1.8, 0.0), 0.6);
			auto topSphere = new lux::SphereVolume(cen + lux::Vector(0.0, 2.5, 0.0), 0.5);
			auto snowballs1 = new UnionVolume(baseSphere, middleSphere);
			auto snowballs2 = new UnionVolume(snowballs1, topSphere);
			auto snowballsColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

			auto carrot = new ConeVolume(cen + lux::Vector(0.0, 2.6, 1.0), lux::Vector(0.0, 0.0, -1.0), 0.5, 7.0 * PI / 180.0f);
			auto carrotColor = new lux::ConstantColor(lux::Color(1.0, 0.451, 0.0, 1.0));
			//auto carrotColor = new lux::ConstantColor(lux::Color(1.0, 0.0, 0.0, 1.0));

			auto eye1 = new lux::SphereVolume(cen + lux::Vector(0.15, 2.7, 0.4), 0.1);
			auto eye2 = new lux::SphereVolume(cen + lux::Vector(-0.15, 2.7, 0.4), 0.1);
			auto eyes = new UnionVolume(eye1, eye2);
			auto eyeColor = new lux::ConstantColor(lux::Color(0.0, 0.0, 0.0, 1.0));

			lux::ScalarField rotCarrot(new ScaleVolume(new RotateVolume(carrot, lux::Vector(0.0, 1.0, 0.0), theta), scale));
			lux::ScalarField rotSnowballs(new ScaleVolume(new RotateVolume(snowballs2, lux::Vector(0.0, 1.0, 0.0), theta), scale));
			lux::ScalarField rotEyes(new ScaleVolume(new RotateVolume(eyes, lux::Vector(0.0, 1.0, 0.0), theta), scale));

			lux::ScalarField rotSnowCarrot(new UnionVolume(rotCarrot, rotSnowballs));
			auto allCombined = new UnionVolume(rotSnowCarrot, rotEyes);

			auto carrotMask = new MaskVolume(rotCarrot);
			auto snowballsMask = new MaskVolume(rotSnowballs);
			auto eyesMask = new MaskVolume(rotEyes);
			auto bodyMask = new MaskVolume(rotSnowCarrot);

			auto carrotPriority = new DivideField<float>(
				std::shared_ptr<lux::Volume<float>>(carrotMask),
				std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f))
			);

			auto rotSnowCarrotColor = new SelectColor(carrotPriority, snowballsMask, carrotColor, snowballsColor);

			auto eyePriority = new DivideField<float>(
				std::shared_ptr<lux::Volume<float>>(eyesMask),
				std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f))
			);

			auto allColors = new SelectColor(eyePriority, bodyMask, eyeColor, rotSnowCarrotColor);

			return std::pair<lux::ScalarField, lux::ColorField>(lux::ScalarField(allCombined), allColors);
		};

	auto snowman1 = snowman(lux::Vector(2.0, -1.0, 3.0), 30.0, 1.0);
	auto snowmanDensity = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(snowman1.first),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	/*
	Christmas Text
	*/
	auto ChristmasTxt = UTIL::LEVELSET::fromMesh(UTIL::OBJ::loadObj("models/MerryChristmas/MerryChristmasText.obj"), 1, 200); // commented out since big
	auto christmasTextColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 0.0, 1.0));
	auto scaleText = new ScaleVolume(ChristmasTxt, 2.0);
	auto translateTxt = new TranslateVolume(scaleText, lux::Vector(0.0, 5.0, 0.0));
	auto txtColor = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));
	m_textBase = lux::ScalarField(translateTxt);
	m_textBaseColor = lux::ColorField(txtColor);

	/*
	Falling Snow
	*/

	auto snowNoise = UTIL::NOISE::noiseParam();
	snowNoise.octaves = 1.0;
	snowNoise.fjump = 1.8;
	snowNoise.frequency = 20.0;
	snowNoise.roughness = 0.5;
	
	auto snowNoise2 = snowNoise;
	snowNoise2.translate = lux::Vector(37.0, 19.0, 53.0);

	m_snowNoise1 = snowNoise;
	m_snowNoise2 = snowNoise2;

	auto snowWedge = new noiseWedge(snowNoise, 0.25, 20.0, 0.2, lux::Vector(0.0, 0.0, 0.0));
	auto snowWedge2 = new noiseWedge(snowNoise2, 0.25, 20.0, 0.2, lux::Vector(0.0, 0.0, 0.0));
	
	auto snow1 = new DilationVolume(snowWedge, -0.06f);
	auto snow2 = new DilationVolume(snowWedge2, -0.06f);

	auto snowIntersect = new IntersectionVolume(snow1, snow2);
	m_snowBase = lux::ScalarField(snowIntersect);

	/*
	Combine Volumes
	*/

	auto terrSnowMan = new UnionVolume(terrVol, snowmanDensity);
	auto terrForest = new UnionVolume(terrSnowMan, treeDensity);

	auto terrSanta = new UnionVolume(terrForest, santaDensityScaled);

	auto Environment = terrSanta;

	/*
	Combine Colors
	*/
	auto white = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

	auto snowmanMask = new MaskVolume(snowmanDensity);
	auto terrainMask = new MaskVolume(terrVol);

	auto snowmanPriority = new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(snowmanMask),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f))
	);

	auto terrSnowManColor = new SelectColor(snowmanPriority, terrainMask, snowman1.second, white);
	auto expandedTreeColor = new DilationVolume(forestVolume, 0.05f);
	auto treeMask = new MaskVolume(forestVolume);
	auto terrSnowManMask = new MaskVolume(terrSnowMan);
	auto treePriority = new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(treeMask),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f)));
	auto terrForestColor = new SelectColor(treePriority, terrSnowManMask, forestColor, terrSnowManColor);

	auto expandedSantaColor = new DilationVolume(santaAjaxDensity, 0.05f);
	auto santaMask = new MaskVolume(santaAjaxDensity);
	auto forestMask = new MaskVolume(terrForest);

	auto santaPriority = new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(santaMask),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f)));

	auto staticColor = new SelectColor(santaPriority, forestMask, santaAjaxColor, terrForestColor);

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

	m_scalarGrid = std::make_shared<ScalarGrid3D>(LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, 0);
	StampIt(*m_scalarGrid, *Environment, stampOps::REPLACE);

	m_dynGrid = std::make_shared<ScalarGrid3D>(LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, 0);
	m_dynDensity = lux::ScalarField(new GriddedVolume<float>(m_dynGrid.get()));

	auto gridVolume = new GriddedVolume<float>(m_scalarGrid.get());
	
	m_staticDensity = lux::ScalarField(gridVolume);
	m_staticColor = staticColor;

	auto initialScene = new UnionVolume(m_staticDensity, m_textBase);
	auto textMask = new MaskVolume(m_textBase);
	auto staticMask = new MaskVolume(m_staticDensity);

	auto textPriority = new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(textMask),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f)));
	auto initialColor = new SelectColor(textPriority, staticMask, m_textBaseColor, m_staticColor);
	auto snowMask = new MaskVolume(m_snowBase);
	auto snowPriority = new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(snowMask),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f)));

	auto initialMask = new MaskVolume(initialScene);

	m_density = new UnionVolume(initialScene, m_snowBase);
	m_color = new SelectColor(snowPriority, initialMask, white, initialColor);
	m_initDensity = m_density;
	m_initColor = m_color;
	}

void Scene::update()
{
	initCamera(m_currentFrame);

	const int ADVECT_START = 300;

	const float TADV = 1.0f;
	const float GAIN = 4.0f;

	lux::ScalarField animatedText = m_textBase;

	if (m_currentFrame >= ADVECT_START)
	{
		float t = std::clamp(static_cast<float>(m_currentFrame - ADVECT_START) / 59.0f, 0.0f, 1.0f);

		float dt = (TADV * t) / STEPS;
		for (int i = 0; i < STEPS; i++)
		{
			animatedText = lux::ScalarField(new AdvectVolume(animatedText, m_VectorField * lux::constant(GAIN), dt));
		}
	}

	float t = static_cast<float>(m_currentFrame) / static_cast<float>(m_settings->frameCount - 1);
	lux::Vector snowOffset(0.1f * t, -8.0f * t, 0.1f * t);

	auto snowSettings1 = m_snowNoise1;
	auto snowSettings2 = m_snowNoise2;

	snowSettings1.translate = m_snowNoise1.translate + snowOffset;
	snowSettings2.translate = m_snowNoise2.translate + snowOffset;

	auto snowWedge1 = new noiseWedge(snowSettings1, 0.25f, 20.0f, 0.2f, lux::Vector(0.0, 0.0, 0.0));
	auto snowWedge2 = new noiseWedge(snowSettings2, 0.25f, 20.0f, 0.2f, lux::Vector(0.0, 0.0, 0.0));

	auto snow1 = new DilationVolume(snowWedge1, -0.06f);
	auto snow2 = new DilationVolume(snowWedge2, -0.06f);

	lux::ScalarField animatedSnow(new IntersectionVolume(snow1, snow2));

	auto dynamicRaw(new UnionVolume(animatedText, animatedSnow));
	StampIt(*m_dynGrid, *dynamicRaw, stampOps::REPLACE);

	m_density = new UnionVolume(m_staticDensity, m_dynDensity);

	auto white = new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0));

	lux::ScalarField dynamicWhiteMask = new MaskVolume(m_dynDensity);
	lux::ScalarField staticMask = new MaskVolume(m_staticDensity);
	lux::ScalarField whitePriority = new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(dynamicWhiteMask),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.5f)));
	m_color = new SelectColor(whitePriority, staticMask, white, m_staticColor);

	m_currentFrame++;
}

void Scene::initCamera(const int frameNum)
{
	const float u = (float)frameNum / (float)(m_settings->frameCount - 1);

	const float rot = 90.0f * PI / 180.0f;

	float radius = m_settings->camR * (1.0f - 0.35f * u);

	float height = m_settings->camH;
	if (u > 0.7) 
	{ 
		float rise = std::clamp((u - 0.7f) / 0.3f, 0.0f, 1.0f);
		height = m_settings->camH + (7.0f - m_settings->camH) * rise;
	}

	lux::Vector target(0.0, height, 0.0);

	lux::Vector eye(radius * sin(rot), height, radius * cos(rot));

	for (light& lt : *m_lights)
	{
		if (lt.type == lightType::RIM) {
			lt.pos[0] = -radius * sin(rot);
			lt.pos[1] = target.Y();
			lt.pos[2] = -radius * cos(rot);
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

