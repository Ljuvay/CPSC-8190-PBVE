#include "scene.h"

constexpr int DefaultFOV = 75;
constexpr float PI = 3.14159265358979323842;

void Scene::init(std::shared_ptr<renderSettings> rS)
{
	m_lights = std::make_shared<std::vector<light>>();
	g_Camera = std::make_shared<lux::Camera>();
	m_settings = rS;
	m_currentFrame = 0;
	m_hasNoise = true;
	initCamera(m_currentFrame);
	std::ofstream log(m_settings->fileOut + ".txt", std::ios::trunc);
	
	light keyLight{ lux::Vector(0.0f, 30.0f, 0.0f), lux::Color(1.0f, 1.0f, 1.0f,0.0f), nullptr, 0.6, lightType::KEY };
	m_lights->push_back(std::move(keyLight));

	auto nsettings = UTIL::NOISE::noiseParam();
	nsettings.translate = lux::Vector(231.0, 0.0, 31312.0);
	nsettings.octaves = 6.0;
	nsettings.fjump = 1.9;
	nsettings.frequency = 0.052; 
	nsettings.roughness = 0.4;
	auto terrVol = new terrain(nsettings, lux::Vector(0.0,1.0,0.0), lux::Vector(0.0,0.0,0.0),
		0.45, 1.0, 20.0, 2.0, 0.5);

	auto sphereNoise = nsettings;
	sphereNoise.frequency = 0.3;
	auto pyro = new pyroWedge(sphereNoise, lux::Vector(7.5, 9.5, 19.0), 2.0, 1.5, 0.5);

	auto volcano = new CutoutVolume(terrVol, pyro);

	auto statueMesh = UTIL::OBJ::loadObj("models/ajax/ajax.obj");
	auto statue = UTIL::LEVELSET::fromMesh(statueMesh, 1, 200);
	auto statueRotateZ = new RotateVolume(statue, lux::Vector(0.0, 0.0, 1.0), -40.0 * (PI / 180.0));
	auto statueRotateX = new RotateVolume(statueRotateZ, lux::Vector(1.0, 0.0, 0.0), 40.0 * (PI / 180.0));
	auto statueRotateY = new RotateVolume(statueRotateX, lux::Vector(0.0, 1.0, 0.0), 180.0 * (PI / 180.0));
	auto statueScale = new ScaleVolume(statueRotateY, 2.0);
	auto statueTranslate = new TranslateVolume(statueScale, lux::Vector(-13.0, 2.5, -17.0));

	auto caveCyl = new CylinderVolume(lux::Vector(0.0, 5.0, 0.0), lux::Vector(0.0, 1.0, 0.0), 1.0);
	auto topPlane = new PlaneVolume(lux::Vector(0.0, -1.0, 0.0), 20.0);
	auto bottomPlane = new PlaneVolume(lux::Vector(0.0, 1.0, 0.0), 2.5);
	auto caveCylTop = new IntersectionVolume(lux::ScalarField(caveCyl), lux::ScalarField(topPlane));
	auto caveCylBottom = new IntersectionVolume(lux::ScalarField(caveCylTop), lux::ScalarField(bottomPlane));
	auto caveNoiseField = new noiseWedge(sphereNoise, -1.0, 0.0, 1.0, lux::Vector(0.0,0.0,0.0));
	auto caveNoise = new AddField<float>(lux::ScalarField(caveCylBottom), lux::ScalarField(caveNoiseField));
	auto caveRotateZ = new RotateVolume(caveNoise, lux::Vector(0.0, 0.0, 1.0), 78.0 * (PI / 180.0));
	auto caveRotateX = new RotateVolume(caveRotateZ, lux::Vector(1.0, 0.0, 0.0), -40.0 * (PI / 180.0));
	auto caveRotateY = new RotateVolume(caveRotateX, lux::Vector(0.0, 1.0, 0.0), 60.0 * (PI / 180.0));
	auto caveTranslate = new TranslateVolume(caveRotateY, lux::Vector(-14.0, 3.0, -12.0));

	auto landBridge = new TorusVolume(lux::Vector(0.0, 0.0, 0.0), lux::Vector(0.0, 0.0, 1.0), 8.0, 1.5);
	auto lbNoiseField = new noiseWedge(sphereNoise, -1.0, 40.0, 1000.0, lux::Vector(0.0, 0.0, 0.0));
	auto lbNoise = new AddField<float>(lux::ScalarField(landBridge), lux::ScalarField(lbNoiseField));
	auto lbTranslate = new TranslateVolume(lbNoise, lux::Vector(6.0, -5.0, -10.0));

	auto houseMesh = UTIL::OBJ::loadObj("models/house/lowpolyhouse.obj");
	auto house = UTIL::LEVELSET::fromMesh(houseMesh, 1, m_settings->gridRes);
	auto house1 = new RotateVolume(house, lux::Vector(0.0, 1.0, 0.0), 78.0 * (PI / 180.0));
	auto house1T = new TranslateVolume(house1, lux::Vector(-12.0, 0.0, 16.0));
	auto house1Color = new lux::ConstantColor(lux::Color(0.2, 0.15, 0.08, 1.0));
	auto house2 = new RotateVolume(house, lux::Vector(0.0, 1.0, 0.0), 14.0 * (PI / 180.0));
	auto house2T = new TranslateVolume(house2, lux::Vector(-13.0, 0.0, 9.0));
	auto house2Color = new lux::ConstantColor(lux::Color(0.1, 0.12, 0.25, 1.0));
	auto house12 = new UnionVolume(house1T, house2T);
	auto house12Color = new SelectColor(house1T, house2T, house1Color, house2Color);

	auto house3 = new RotateVolume(house, lux::Vector(0.0, 1.0, 0.0), 238.0 * (PI / 180.0));
	auto house3T = new TranslateVolume(house3, lux::Vector(-7.0, 0.0, 15.0));
	auto house3Color = new lux::ConstantColor(lux::Color(0.25, 0.07, 0.1, 1.0));
	auto house4 = new RotateVolume(house, lux::Vector(0.0, 1.0, 0.0), 152.0 * (PI / 180.0));
	auto house4T = new TranslateVolume(house4, lux::Vector(-3.0, 0.0, 12.0));
	auto house4Color = new lux::ConstantColor(lux::Color(0.25, 0.12, 0.1, 1.0));
	auto house34 = new UnionVolume(house3T, house4T);
	auto house34Color = new SelectColor(house3T, house4T, house3Color, house4Color);

	auto neighborhood = new UnionVolume(house34, house12);

	auto houseFat = new AddField<float>(
		std::shared_ptr<lux::Volume<float>>(neighborhood),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(1.5 * 40.0 / rS->gridRes)));
	auto houseDense = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(houseFat),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.0001f))),
		0.0f, 1.0f);

	
	auto gSettings = UTIL::NOISE::noiseParam();
	gSettings.translate = lux::Vector(0.0, 0.0, 0.0);
	gSettings.octaves = 6.0;
	gSettings.fjump = 1.9;
	gSettings.frequency = 200.0;
	gSettings.roughness = 0.4;
	lux::Vector gCenter = lux::Vector(0.0,0.0,0.0);
	auto grassFieldPlane = new terrain(gSettings, lux::Vector(0.0, 1.0, 0.0), gCenter,
		0.45, 1.0, 1.2, 0.8, 0.5);
	auto grassFieldBox = new BoxVolume(lux::Vector(-10.0, -2.5, 15.0), 50.0, 4.0);
	auto grassContained = new IntersectionVolume(grassFieldBox, grassFieldPlane);
	auto grassColor = new lux::ConstantColor(lux::Color(0.078, 0.18, 0.067, 1.0));

	auto cloudNoise = nsettings;
	cloudNoise.octaves = 4.0;
	cloudNoise.frequency = 0.40;
	cloudNoise.fjump = 1.8;
	cloudNoise.roughness = 0.6;

	auto plumeCenter = lux::Vector(7.5, 6.5, 19.0);
	auto plumeAxis = lux::Vector(0.1, 1.0, -0.15).unitvector();
	const float plumeHeight = 20.0;
	const float plumeAngle = 10.0;
	auto plumeConeContainer = new ConeVolume(plumeCenter, plumeAxis, plumeHeight + 4.0f,
		(plumeAngle + 15.0) * (PI / 180.0f));

	lux::ScalarField plumeSpheres;
	const int numPlumes = 16;
	for (int i{}; i < numPlumes; i++)
	{
		float t = i / static_cast<float>(numPlumes - 1);
		lux::Vector currCen = plumeCenter + plumeAxis * (t * 18.0f) +
			lux::Vector(-20.0f * t * t, 0.0f, -8.0 * t * t);
		float r = 1.2f + 5.0f * t;
		lux::ScalarField newPlume(new noiseWedge(cloudNoise, 2.0, r, 0.35, currCen));
		if (i == 0) plumeSpheres = newPlume;
		else plumeSpheres = lux::ScalarField(new UnionVolume(plumeSpheres, newPlume));
	}

	auto noisyFinContained = plumeSpheres;

	auto plumeDensity = new ClampVolume(new DivideField<float>(
		std::shared_ptr<lux::Volume<float>>(noisyFinContained),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(2.5f))), 0.0, 1.0);

	auto CaveVol = new CutoutVolume(volcano, caveTranslate);
	//auto CaveNoGrass = new CutoutVolume(CaveVol, grassFieldPlane);
	auto BridgeVol = new UnionVolume(CaveVol, lbTranslate);
	auto addStat = new UnionVolume(BridgeVol, statueTranslate);
	auto grassNoMountain = new CutoutVolume(grassContained, addStat);

	auto finalVol = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(addStat),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.1f))),
		0.0f, 1.0f);
	
	auto combined = new ClampVolume(
		new UnionVolume(new UnionVolume(new UnionVolume(finalVol, grassContained), plumeDensity), houseDense), 0.0, 1.0
	);

	lux::Vector lLc(-20.0f, -5.0f, -20.0f);
	lux::Vector uRc(20.0f, 45.0f, 20.0f);
	expandBounds(lLc);
	expandBounds(uRc);

	m_scalarGrid = std::make_shared<ScalarGrid3D>(LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, 0);
	StampIt(*m_scalarGrid, *combined, stampOps::REPLACE);

	auto gridVolume = new GriddedVolume<float>(m_scalarGrid.get());

	m_density = gridVolume;

	const float clearance = 2.5 * 40.0 / rS->gridRes;
	auto mountainColorMask = new AddField<float>(
		std::shared_ptr<lux::Volume<float>>(addStat),
		std::shared_ptr<lux::Volume<float>>(
			new lux::ConstantVolume(clearance)
		)
	);
	auto grassColorRegion = new CutoutVolume(grassContained, mountainColorMask);

	auto grassColorMask = new AddField<float>(std::shared_ptr<lux::Volume<float>>(grassContained),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(1.0f)));
	auto grassTopPlane = new PlaneVolume(lux::Vector(0.0, 1.0, 0.0), 1.0);
	auto grassTopMask = new IntersectionVolume(lux::ScalarField(grassColorMask), lux::ScalarField(grassTopPlane));
	auto houseColorMask = new AddField<float>(std::shared_ptr<lux::Volume<float>>(house1T),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.2f)));
	auto house2ColorMask = new AddField<float>(std::shared_ptr<lux::Volume<float>>(house2T),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.2f)));
	auto house3ColorMask = new AddField<float>(std::shared_ptr<lux::Volume<float>>(house3T),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.2f)));
	auto house4ColorMask = new AddField<float>(std::shared_ptr<lux::Volume<float>>(house4T),
		std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.2f)));

	auto white = new lux::ConstantColor(lux::Color(1.0f, 1.0f, 1.0f, 0.0));
	auto terrainColor = new SelectColor(grassColorMask, new lux::ConstantVolume(0.0f), grassColor, white);
	auto terrAndGrass = new UnionVolume(addStat, grassFieldPlane);

	auto house2Select = new SelectColor(house2ColorMask, new lux::ConstantVolume(0.0f), house2Color, terrainColor);
	auto house3Select = new SelectColor(house3ColorMask, new lux::ConstantVolume(0.0f), house3Color, house2Select);
	auto house4Select = new SelectColor(house4ColorMask, new lux::ConstantVolume(0.0f), house4Color, house3Select);

	auto color = new SelectColor(houseColorMask, new lux::ConstantVolume(0.0f), house1Color, house4Select);
	auto mountainPriority = new SelectColor(finalVol, new lux::ConstantVolume(0.1f), white, color);
	m_color = mountainPriority;
}

void Scene::update()
{
	initCamera(m_currentFrame);
	
	m_currentFrame++;
}

void Scene::initCamera(const int frameNum)
{
	const float totalDeg = 360.0 * m_settings->numRot;
	const float DegPerFrame = totalDeg * ((float)frameNum / (float)m_settings->frameCount);

	const float rot = (0.0 + DegPerFrame) * PI / 180.0;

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

