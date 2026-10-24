#include "scene.h"

constexpr int DefaultFOV = 75;
constexpr float PI = 3.14159265358979;

void Scene::init(std::shared_ptr<renderSettings> rS)
{
	m_lights = std::make_shared<std::vector<light>>();
	g_Camera = std::make_shared<lux::Camera>();
	m_settings = rS;
	m_currentFrame = 0;
	m_hasNoise = true;
	initCamera(m_currentFrame);
	std::ofstream log(m_settings->fileOut + ".txt", std::ios::trunc);
	
	light keyLight{ lux::Vector(0.0f, 4.0f, 0.0f), lux::Color(1.0f, 1.0f, 1.0f,0.0f), nullptr, 0.3, lightType::KEY };
	light fillLight{ lux::Vector(0.0f, -4.0f, 0.0f), lux::Color(1.0f, 1.0f, 1.0f, 0.0f), nullptr, 0.08, lightType::FILL };
	m_lights->push_back(std::move(keyLight));
	m_lights->push_back(std::move(fillLight));

	auto nsettings = UTIL::NOISE::noiseParam();
	nsettings.octaves = 1.0;
	nsettings.fjump = 1.0;
	nsettings.frequency = 1.0; 
	nsettings.roughness = 0.5;
	auto nsettings2 = nsettings;
	auto nVol = std::make_shared<wispWedge>(5000000, 1.0, nsettings, nsettings2, 0.1, lux::Vector(1.0, 1.0, 1.0), lux::Vector(0.0, 0.0, 0.0),
		2.0, lux::Vector(1.0, 0.0, 0.0), lux::Vector(0.0,1.0,0.0), lux::Vector(0.0,0.0,1.0), 23);
	m_wWedges.push_back(nVol);

	lux::Vector lLc(-3.0f, -3.0f, -3.0f);
	lux::Vector uRc(3.0f, 3.0f, 3.0f);
	expandBounds(lLc);
	expandBounds(uRc);

	m_scalarGrid = std::make_shared<ScalarGrid3D>(LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, 0);

	auto color = new lux::ConstantColor(lux::Color(1.0f, 1.0f, 1.0f, 0.0));
	m_color = color;
}

constexpr float octaveVals[] = { 1.0, 3.0, 5.0, 7.0, 10.0 };
constexpr float fjumpVals[] = { 0.5, 0.75, 1.0, 1.25, 1.5 };
constexpr float freqVals[] = { 1.0, 2.0, 3.0, 4.0, 5.0 };
constexpr float clumpVals[] = { 0.1, 0.4, 0.7, 1.0, 1.3};

void Scene::update()
{
	initCamera(m_currentFrame);
	
	float roughness = 0.75;
	lux::Vector translation{ 0.0,0.0,0.0 };

	for (auto& nVol : m_wWedges)
	{

		int frameNum = m_currentFrame;

		int fjumpIndex = frameNum % 5;
		float currFjmp = fjumpVals[fjumpIndex];
		frameNum /= 5;

		int OctvIndex = frameNum % 5;
		float currOctv = octaveVals[OctvIndex];
		frameNum /= 5;

		int freqIndex = frameNum % 5;
		float currFreq = freqVals[freqIndex];
		frameNum /= 5;

		int clumpIndex = frameNum % 5;
		float currClump = clumpVals[clumpIndex];
		frameNum /= 5;

		auto newSettings = UTIL::NOISE::noiseParam{ translation, roughness, currOctv, currFreq, currFjmp };
		nVol->setNoiseParam(newSettings);
		nVol->setClump(currClump);
		static std::ofstream log(m_settings->fileOut + ".txt", std::ios::app);
		if (m_currentFrame == 0)
			log << "Frame,Octaves,Frequency,Fjump,Clump\n";

		log << m_currentFrame << ","
			<< currOctv << ","
			<< currFreq << ","
			<< currFjmp << ","
			<< currClump << "\n";
		log.flush();
		
		m_scalarGrid.reset();
		m_scalarGrid = std::make_shared<ScalarGrid3D>(LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, 0);
		
		nVol->bakeToGrid(*m_scalarGrid);
		auto gridVolume = new GriddedVolume<float>(m_scalarGrid.get());

		auto clamped = new ClampVolume(gridVolume, 0.0, 10000.0);
		
		m_density = lux::ScalarField(clamped);
	}
	
	m_currentFrame++;
}

void Scene::initCamera(const int frameNum)
{
	const float totalDeg = 360.0 * m_settings->numRot;
	const float DegPerFrame = totalDeg * ((float)frameNum / (float)m_settings->frameCount);

	const float rot = (180.0 + DegPerFrame) * PI / 180.0;

	lux::Vector target(0.0, m_settings->camH, 0.0);

	lux::Vector eye(
		target.X() + m_settings->camR * sin(rot),
		target.Y(),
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

