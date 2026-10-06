#include "scene.h"

constexpr int DefaultFOV = 75;

void Scene::init(std::shared_ptr<renderSettings> rS)
{
	m_lights = std::make_shared<std::vector<light>>();
	g_Camera = std::make_shared<lux::Camera>();
	m_settings = rS;
	m_currentFrame = 0;
	initCamera(m_currentFrame);

	light keyLight{ lux::Vector(1.0f,5.0f, 1.0f), lux::Color(0.3f,0.03f,0.03f,0.0f), nullptr, 0.3, lightType::KEY };
	light rimLight{ lux::Vector(-7.0f, 0.0f, 0.0f), lux::Color(0.03f, 0.03f, 0.3f, 0.0f), nullptr,0.2, lightType::RIM };
	light fillLight{ lux::Vector(0.0f, -8.0f, 0.0f), lux::Color(0.03f, 0.17f, 0.03f, 0.0f), nullptr,0.1, lightType::FILL };
	m_lights->push_back(std::move(keyLight));
	m_lights->push_back(std::move(rimLight));
	m_lights->push_back(std::move(fillLight));
	
	Mesh bunnyMesh = UTIL::OBJ::loadObj("models/bunny/bunnytranslate.obj");
	auto bunnyVol = UTIL::LEVELSET::fromMesh(bunnyMesh, 3, m_settings->gridRes);
	Mesh AjaxMesh = UTIL::OBJ::loadObj("models/ajax/ajaxtranslate.obj");
	auto ajaxVol = UTIL::LEVELSET::fromMesh(AjaxMesh, 3, m_settings->gridRes);

	auto bunnyDensity = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(bunnyVol),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	auto ajaxDensity = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(ajaxVol),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	m_Humanoid = myHumanoid();
	auto density = new DivideField<float>(
		m_Humanoid.first,
		std::make_shared<lux::ConstantVolume>(1.0f)
	);

	lux::Vector lLc(-3.0f, -7.0f, -3.0f);
	lux::Vector uRc(3.0f, 3.0f, 3.0f);
	expandBounds(lLc - lux::Vector(1.0f, 1.0f, 1.0f));
	expandBounds(ajaxVol->getURC() + lux::Vector(1.0f, 1.0f, 1.0f));
	expandBounds(ajaxVol->getLLC() - lux::Vector(1.0f, 1.0f, 1.0f));
	expandBounds(ajaxVol->getURC() + lux::Vector(1.0f, 1.0f, 1.0f));
	expandBounds(bunnyVol->getLLC() - lux::Vector(1.0f, 1.0f, 1.0f));
	expandBounds(bunnyVol->getURC() + lux::Vector(1.0f, 1.0f, 1.0f));
	m_scalarGrid = std::make_shared<ScalarGrid3D>(LLC, URC, m_settings->gridRes, m_settings->gridRes, m_settings->gridRes, -1e8);
	StampIt(*m_scalarGrid, *density, stampOps::REPLACE);

	auto gridVolume = new GriddedVolume<float>(m_scalarGrid.get());
	auto humanDensity = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(gridVolume),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.2f))),
		0.0f, 1.0f);

	auto planeCut = new PlaneVolume(lux::Vector(0.0f, 1.0f, 0.0f), 2.2);
	auto cutHat = new CutoutVolume(ajaxDensity, planeCut);

	auto combined = new UnionVolume(humanDensity, new UnionVolume(bunnyDensity, cutHat));
	m_density = lux::ScalarField(combined);

	auto meshes = new UnionVolume(bunnyDensity, ajaxDensity);
	lux::ColorField meshesBase(new lux::ConstantColor(lux::Color(0.7,0.7,0.7,0.0)));
	m_color = lux::ColorField(new SelectColor(humanDensity, meshes, m_Humanoid.second, meshesBase));
	
	std::cout << "Scene init done\n";
	std::cout << "LLC: " << LLC.X() << " " << LLC.Y() << " " << LLC.Z() << "\nURC: " << URC.X() << " " << URC.Y() << " " << URC.Z() << std::endl;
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

	const float rot = (180.0 + DegPerFrame) * M_PI / 180.0;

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

std::pair<lux::ScalarField, lux::ColorField> Scene::myHumanoid()
{
	//Head
	auto head = new lux::SphereVolume(lux::Vector(0.0, -2.0, 0.0), 1.0);
	//Left Eye
	auto eye1 = new EllipseVolume(lux::Vector(-0.25, -1.9, -0.65), lux::Vector(0.0, 0.0, 1.0), 0.5, 0.2);
	auto eye1Cut = new BoxVolume(lux::Vector(0.0, 0.0, 0.0), 0.4, 8.0);
	auto eye1Scale = new ScaleVolume(eye1Cut, 2.0);
	auto eye1CutRot = new RotateVolume(eye1Scale, lux::Vector(0.0, 0.0, 1.0), 45.0);
	auto eye1Move = new TranslateVolume(eye1CutRot, lux::Vector(-0.7, -1.85, -0.65));
	auto eye1Final = new CutoutVolume(eye1, eye1Move);
	//RightEye
	auto eye2 = new EllipseVolume(lux::Vector(0.25, -1.9, -0.65), lux::Vector(0.0, 0.0, 1.0), 0.5, 0.2);
	auto eye2Cut = new BoxVolume(lux::Vector(0.0, 0.0, 0.0), 0.4, 8.0);
	auto eye2Scale = new ScaleVolume(eye2Cut, 2.0);
	auto eye2CutRot = new RotateVolume(eye2Scale, lux::Vector(0.0, 0.0, 1.0), 45.0);
	auto eye2Move = new TranslateVolume(eye2CutRot, lux::Vector(-0.16, -1.85, -0.65));
	auto eye2Final = new CutoutVolume(eye2, eye2Move);

	auto bothEyes = new UnionVolume(new MaskVolume(eye1Final), new MaskVolume(eye2Final));
	//auto bothEyes = new UnionVolume(eye1Final, eye2Final);
	auto bothEyesDense = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(bothEyes),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	//Mouth
	auto mouthTorus = new TorusVolume(lux::Vector(0.0, -2.3, -0.85), lux::Vector(0.0, 0.0, 1.0), 0.24, 0.1);
	auto mouthCutPlane = new PlaneVolume(lux::Vector(0.0, -1.0, 0.0), -2.3);
	auto mouthFinal = new IntersectionVolume(mouthTorus, mouthCutPlane);

	auto mouthFinaler = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(mouthFinal),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.01f))),
		0.0f, 1.0f);

	auto faceFeatures = new UnionVolume(new UnionVolume(eye1Final, eye2Final), mouthFinal);
	auto fullHead = new UnionVolume(head, faceFeatures);

	// Torso
	auto torso = new EllipseVolume(lux::Vector(0.0, -3.6, 0.0), lux::Vector(0.0, 1.0, 0.0), 1.3, 0.7);

	// Arms
	auto shoulderL = new lux::SphereVolume(lux::Vector(-0.9, -2.8, 0.0), 0.25);
	auto UpperArmL = new EllipseVolume(lux::Vector(-0.95, -3.15, -0.4), lux::Vector(-0.09, -0.65, -0.75), 0.55, 0.2);
	auto elbowL = new lux::SphereVolume(lux::Vector(-1.0, -3.5, -0.8), 0.2);
	auto forearmL = new EllipseVolume(lux::Vector(-0.95, -3.3, -1.2), lux::Vector(0.11, 0.44, -0.89), 0.4, 0.18);
	auto handL = new lux::SphereVolume(lux::Vector(-0.9, -3.1, -1.6), 0.22);
	auto armL = new UnionVolume(shoulderL, new UnionVolume(UpperArmL, new UnionVolume(elbowL, new UnionVolume(forearmL, handL))));

	auto shoulderR = new lux::SphereVolume(lux::Vector(0.9, -2.8, 0.0), 0.25);
	auto upperArmR = new EllipseVolume(lux::Vector(0.9, -3.3, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.5, 0.2);
	auto elbowR = new lux::SphereVolume(lux::Vector(0.9, -3.8, 0.0), 0.2);
	auto forearmR = new EllipseVolume(lux::Vector(1.1, -3.55, -0.25), lux::Vector(0.5, 0.615, -0.615), 0.4, 0.18);
	auto handR = new lux::SphereVolume(lux::Vector(1.3, -3.3, -0.5), 0.22);
	auto armR = new UnionVolume(shoulderR, new UnionVolume(upperArmR, new UnionVolume(elbowR, new UnionVolume(forearmR, handR))));

	// Legs
	auto hipL = new lux::SphereVolume(lux::Vector(-0.4, -4.9, 0.0), 0.3);
	auto thighL = new EllipseVolume(lux::Vector(-0.4, -5.4, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.5, 0.22);
	auto kneeL = new lux::SphereVolume(lux::Vector(-0.4, -5.9, 0.0), 0.22);
	auto shinL = new EllipseVolume(lux::Vector(-0.4, -6.3, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.4, 0.18);
	auto footL = new ConeVolume(lux::Vector(-0.4, -6.5, -0.4), lux::Vector(0.0, 0.0, 1.0), 0.4, 0.35);
	auto legL = new UnionVolume(hipL, new UnionVolume(thighL, new UnionVolume(kneeL, new UnionVolume(shinL, footL))));

	auto hipR = new lux::SphereVolume(lux::Vector(0.4, -4.9, 0.0), 0.3);
	auto thighR = new EllipseVolume(lux::Vector(0.4, -5.4, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.5, 0.22);
	auto kneeR = new lux::SphereVolume(lux::Vector(0.4, -5.9, 0.0), 0.22);
	auto shinR = new EllipseVolume(lux::Vector(0.4, -6.3, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.4, 0.18);
	auto footR = new ConeVolume(lux::Vector(0.4, -6.5, -0.4), lux::Vector(0.0, 0.0, 1.0), 0.4, 0.35);
	auto legR = new UnionVolume(hipR, new UnionVolume(thighR, new UnionVolume(kneeR, new UnionVolume(shinR, footR))));

	// Accessories for rest of primitives

	auto staffShaft = new EllipseVolume(lux::Vector(1.3, -4.5, -0.5), lux::Vector(0.0, 1.0, 0.0), 3.0, 0.05);

	auto orbPos = lux::Vector(1.3, -1.85, -0.5);
	auto orbCoreIco = new IcosahedronVolume(lux::Vector(0.0, 0.0, 0.0));
	auto orbCoreIcoScaled = new ScaleVolume(orbCoreIco, 0.1);
	auto orbCoreIcoMoved = new TranslateVolume(orbCoreIcoScaled, orbPos);

	auto orbCoreSteiner = new SteinerPatchVolume(lux::Vector(0.0, 0.0, 0.0));
	auto orbCoreSteinerScaled = new ScaleVolume(orbCoreSteiner, 0.5);
	auto orbCoreSteinerMoved = new TranslateVolume(orbCoreSteinerScaled, orbPos);

	auto orbGlassSphere = new lux::SphereVolume(lux::Vector(0.0, 0.0, 0.0), 1.0);
	auto orbGlassScaled = new ScaleVolume(orbGlassSphere, 0.2);
	auto orbGlassHollow = new ShellVolume(orbGlassScaled, 0.05);
	auto orbGlassMoved = new TranslateVolume(orbGlassHollow, orbPos);

	//auto orb = new UnionVolume(new MaskVolume(orbGlassMoved), new UnionVolume(new MaskVolume(orbCoreIcoMoved), new MaskVolume(orbCoreSteinerMoved)));
	//auto staff = new UnionVolume(new MaskVolume(staffShaft), new UnionVolume(new MaskVolume(orbCoreIcoMoved), new MaskVolume(orbCoreSteinerMoved)));
	auto orb = new UnionVolume(orbGlassMoved, new UnionVolume(orbCoreIcoMoved, orbCoreSteinerMoved));
	auto staff = new UnionVolume(staffShaft, new UnionVolume(orbCoreIcoMoved, orbCoreSteinerMoved));

	//Combine Everything
	auto limbs = new UnionVolume(armL, new UnionVolume(armR, new UnionVolume(legL, legR)));
	auto body = new UnionVolume(torso, limbs);

	//Final Moves
	//auto movedBody = new TranslateVolume(body, lux::Vector(0.0, 3.4, 0.0));

	auto fullBody = new UnionVolume(fullHead, new UnionVolume(body, staff));

	lux::ScalarField this_density = lux::ScalarField(fullBody); // Changed from m_density = ...

	//Colors
	lux::ColorField Yellow(new lux::ConstantColor(lux::Color(0.85, 0.75, 0.0, 1.0)));
	lux::ColorField Black(new lux::ConstantColor(lux::Color(0.2, 0.2, 0.2, 1.0)));
	lux::ColorField Teal(new lux::ConstantColor(lux::Color(0.2, 0.7, 0.65, 1.0)));
	lux::ScalarField zero(new lux::ConstantVolume(0.0f));
	lux::ScalarField margin(new lux::ConstantVolume(-0.05f));
	auto skin = new UnionVolume(head, body);
	lux::ColorField staffSkin = new SelectColor(skin, margin, Yellow, Teal);
	lux::ColorField this_color = new SelectColor(faceFeatures, zero, Black, staffSkin);

	std::pair<lux::ScalarField, lux::ColorField> humanoid;
	humanoid.first = this_density;
	humanoid.second = this_color;

	return humanoid;
}
