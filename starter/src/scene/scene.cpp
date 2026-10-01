#include "scene.h"

const int DefaultFOV = 75;

void Scene::init(const renderSettings& rS)
{
	m_lights = std::make_shared<std::vector<light>>();
	g_Camera = std::make_shared<lux::Camera>();
	m_settings = rS;
	m_currentFrame = 0;
	initCamera(rS, m_currentFrame);

	light keyLight{ lux::Vector(3.0f,0.0f, 0.0f), lux::Color(1.0f,0.1f,0.1f,1.0f), nullptr, lightType::KEY };
	light rimLight{ lux::Vector(-3.0f, 0.0f, 0.0f), lux::Color(0.1f, 0.1f, 1.0f, 1.0f), nullptr, lightType::RIM };
	light fillLight{ lux::Vector(0.0f, 3.0f, 0.0f), lux::Color(0.1f, 0.5f, 0.1f, 1.0f), nullptr, lightType::FILL };
	m_lights->push_back(std::move(keyLight));
	m_lights->push_back(std::move(rimLight));
	m_lights->push_back(std::move(fillLight));

	Mesh bunnyMesh = fileLoader::loadObj("models/bunny/bunny_fixed.obj");
	auto bunnyVol = levelSet::fromMesh(bunnyMesh, 3, rS.gridRes);

	expandBounds(bunnyVol->getLLC() - lux::Vector(1.0f,1.0f,1.0f));
	expandBounds(bunnyVol->getURC() + lux::Vector(1.0f,1.0f,1.0f));
	std::cout << "LLC: " << LLC.X() << " " << LLC.Y() << " " << LLC.Z() << "\nURC: " << URC.X() << " " << URC.Y() << " " << URC.Z() << std::endl;

	auto density = new ClampVolume(
		new DivideField<float>(
			std::shared_ptr<lux::Volume<float>>(bunnyVol),
			std::shared_ptr<lux::Volume<float>>(new lux::ConstantVolume(0.1f))),
		0.0f, 1.0f);

	m_density = lux::ScalarField(density);
	lux::ColorField Yellow(new lux::ConstantColor(lux::Color(1.0, 1.0, 1.0, 1.0)));
	m_color = Yellow;

	/*
	std::pair<lux::ScalarField, lux::ColorField> Humanoid = myHumanoid();
	m_density = Humanoid.first;
	m_color = Humanoid.second;
	*/
}

void Scene::update()
{
	initCamera(m_settings, m_currentFrame);
	m_currentFrame++;
}

void Scene::initCamera(const renderSettings& rS, const int frameNum)
{
	const float totalDeg = 360.0 * rS.numRot;
	const float DegPerFrame = totalDeg * ((float)frameNum / (float)rS.frameCount);

	const float rot = (180.0 + DegPerFrame) * M_PI / 180.0;

	lux::Vector target(0.0, rS.camH, 0.0);

	lux::Vector eye(
		target.X() + rS.camR * sin(rot),
		target.Y(),
		target.Z() + rS.camR * cos(rot)
	);

	for (light& lt : *m_lights)
	{
		if (lt.type == lightType::RIM) {
			lt.pos[0] = target.X() - rS.camR * sin(rot);
			lt.pos[1] = target.Y();
			lt.pos[2] = target.Z() - rS.camR * cos(rot);
		}
	}

	lux::Vector curView = (target - eye).unitvector();
	lux::Vector upVec(0.0, 1.0, 0.0);

	g_Camera->setEyeViewUp(eye, curView, upVec);
	g_Camera->setFov(DefaultFOV);
	g_Camera->setAspectRatio((float)rS.width / (float)rS.height);
	g_Camera->setNearPlane((float)rS.sNear);
	g_Camera->setFarPlane((float)rS.sFar);
}

void Scene::expandBounds(const lux::Vector& P)
{
	LLC = lux::Vector(std::min(LLC.X(), P.X()),
		std::min(LLC.Y(), P.Y()),
		std::min(LLC.Z(), P.Z()));
	URC = lux::Vector(std::max(URC.X(), P.X()),
		std::max(LLC.Y(), P.Y()),
		std::max(LLC.Y(), P.Y()));
}

std::pair<lux::ScalarField, lux::ColorField> Scene::myHumanoid()
{
	//Head
	auto head = new lux::SphereVolume(lux::Vector(0.0, -2.0, 0.0), 1.0);
	//Left Eye
	auto eye1 = new EllipseVolume(lux::Vector(-0.25, -1.9, -1.1), lux::Vector(0.0, 0.0, 1.0), 0.5, 0.2);
	auto eye1Cut = new BoxVolume(lux::Vector(0.0, 0.0, 0.0), 0.4, 8.0);
	auto eye1Scale = new ScaleVolume(eye1Cut, 2.0);
	auto eye1CutRot = new RotateVolume(eye1Scale, lux::Vector(0.0, 0.0, 1.0), 45.0);
	auto eye1Move = new TranslateVolume(eye1CutRot, lux::Vector(-0.7, -1.85, -1.1));
	auto eye1Final = new CutoutVolume(eye1, eye1Move);
	//RightEye
	auto eye2 = new EllipseVolume(lux::Vector(0.25, -1.9, -1.1), lux::Vector(0.0, 0.0, 1.0), 0.5, 0.2);
	auto eye2Cut = new BoxVolume(lux::Vector(0.0, 0.0, 0.0), 0.4, 8.0);
	auto eye2Scale = new ScaleVolume(eye2Cut, 2.0);
	auto eye2CutRot = new RotateVolume(eye2Scale, lux::Vector(0.0, 0.0, 1.0), 45.0);
	auto eye2Move = new TranslateVolume(eye2CutRot, lux::Vector(-0.16, -1.85, -1.1));
	auto eye2Final = new CutoutVolume(eye2, eye2Move);

	auto bothEyes = new UnionVolume(new MaskVolume(eye1Final), new MaskVolume(eye2Final));

	//Mouth
	auto mouthTorus = new TorusVolume(lux::Vector(0.0, -2.3, -0.95), lux::Vector(0.0, 0.0, 1.0), 0.24, 0.06);
	auto mouthCutPlane = new PlaneVolume(lux::Vector(0.0, -1.0, 0.0), -2.3);
	auto mouthFinal = new IntersectionVolume(mouthTorus, mouthCutPlane);

	auto faceFeatures = new UnionVolume(bothEyes, new MaskVolume(mouthFinal));
	auto fullHead = new UnionVolume(head, faceFeatures);

	// Torso
	auto torso = new EllipseVolume(lux::Vector(0.0, -3.6, 0.0), lux::Vector(0.0, 1.0, 0.0), 1.3, 0.7);

	// Arms
	auto shoulderL = new lux::SphereVolume(lux::Vector(-0.9, -2.8, 0.0), 0.25);
	auto UpperArmL = new EllipseVolume(lux::Vector(-0.9, -3.3, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.5, 0.2);
	auto elbowL = new lux::SphereVolume(lux::Vector(-0.9, -3.8, 0.0), 0.2);
	auto forearmL = new EllipseVolume(lux::Vector(-0.9, -4.2, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.4, 0.18);
	auto handL = new lux::SphereVolume(lux::Vector(-0.9, -4.6, 0.0), 0.22);
	auto armL = new UnionVolume(shoulderL, new BlinnBlendVolume(UpperArmL, new UnionVolume(elbowL, new UnionVolume(forearmL, handL))));

	auto shoulderR = new lux::SphereVolume(lux::Vector(0.9, -2.8, 0.0), 0.25);
	auto upperArmR = new EllipseVolume(lux::Vector(0.9, -3.3, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.5, 0.2);
	auto elbowR = new lux::SphereVolume(lux::Vector(0.9, -3.8, 0.0), 0.2);
	auto forearmR = new EllipseVolume(lux::Vector(1.1, -3.55, -0.25), lux::Vector(0.5, 0.615, -0.615), 0.4, 0.18);
	auto handR = new lux::SphereVolume(lux::Vector(1.3, -3.3, -0.5), 0.22);
	auto armR = new UnionVolume(shoulderR, new BlinnBlendVolume(upperArmR, new UnionVolume(elbowR, new UnionVolume(forearmR, handR))));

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

	auto staffShaft = new EllipseVolume(lux::Vector(1.3, -4.5, -0.5), lux::Vector(0.0, 1.0, 0.0), 2.5, 0.05);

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

	auto orb = new UnionVolume(new MaskVolume(orbGlassMoved), new UnionVolume(new MaskVolume(orbCoreIcoMoved), new MaskVolume(orbCoreSteinerMoved)));
	auto staff = new UnionVolume(new MaskVolume(staffShaft), new UnionVolume(new MaskVolume(orbCoreIcoMoved), new MaskVolume(orbCoreSteinerMoved)));

	//Combine Everything
	auto limbs = new UnionVolume(armL, new UnionVolume(armR, new UnionVolume(legL, legR)));
	auto body = new UnionVolume(torso, limbs);

	//Final Moves
	//auto movedBody = new TranslateVolume(body, lux::Vector(0.0, 3.4, 0.0));

	auto fullBody = new UnionVolume(fullHead, new UnionVolume(body, staff));

	lux::ScalarField this_density = lux::ScalarField(fullBody); // Changed from m_density = ...

	//Colors
	lux::ColorField Yellow(new lux::ConstantColor(lux::Color(0.85, 0.75, 0.0, 1.0)));
	lux::ColorField Black(new lux::ConstantColor(lux::Color(0.0, 0.0, 0.0, 1.0)));
	lux::ColorField Teal(new lux::ConstantColor(lux::Color(0.2, 0.7, 0.65, 1.0)));
	auto skinShapes = new UnionVolume(head, fullBody);
	auto featuresDecorations = new SelectColor(faceFeatures, staff, Black, Teal);
	lux::ColorField this_color = new SelectColor(skinShapes, new UnionVolume(faceFeatures, staff), Yellow, featuresDecorations); // Changed from m_color = ...

	std::pair<lux::ScalarField, lux::ColorField> humanoid;
	humanoid.first = this_density;
	humanoid.second = this_color;

	return humanoid;
}
