#include "scene/scene.h"

const int DefaultFOV = 75;

void Scene::init(const renderSettings& rS)
{
	g_Camera = std::make_shared<lux::Camera>();
	initCamera(rS.width, rS.height, rS.sNear, rS.sFar);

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
	auto forearmR = new EllipseVolume(lux::Vector(0.9, -4.2, 0.0), lux::Vector(0.0, 1.0, 0.0), 0.4, 0.18);
	auto handR = new lux::SphereVolume(lux::Vector(0.9, -4.6, 0.0), 0.22);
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
	auto gem = new IcosahedronVolume(lux::Vector(0.0, 0.0, 0.0));
	auto gemScaled = new ScaleVolume(gem, 0.25);
	auto gemHollow = new ShellVolume(gemScaled, 0.12);
	auto gemMoved = new TranslateVolume(gemHollow, lux::Vector(0.0, -3.3, -0.55));

	auto headDecoration = new SteinerPatchVolume(lux::Vector(0.0, 0.0, 0.0));
	auto headDecScaled = new ScaleVolume(headDecoration, 0.2);
	auto headDec = new TranslateVolume(headDecScaled, lux::Vector(0.0, -0.85, 0.0));

	auto decorations = new UnionVolume(new MaskVolume(gemMoved), new MaskVolume(headDec));

	//Combine Everything
	auto limbs = new UnionVolume(armL, new UnionVolume(armR, new UnionVolume(legL, legR)));
	auto body = new UnionVolume(torso, limbs);

	//Final Moves
	//auto movedBody = new TranslateVolume(body, lux::Vector(0.0, 3.4, 0.0));

	auto fullBody = new UnionVolume(fullHead, new UnionVolume(body, decorations));

	m_density = lux::ScalarField(fullBody);

	//Colors
	lux::ColorField Yellow(new lux::ConstantColor(lux::Color(1.0, 1.0, 0.0, 1.0)));
	lux::ColorField Black(new lux::ConstantColor(lux::Color(0.0, 0.0, 0.0, 1.0)));
	lux::ColorField Teal(new lux::ConstantColor(lux::Color(0.2, 0.7, 0.65, 1.0)));
	auto skinShapes = new UnionVolume(head, fullBody);
	auto featuresDecorations = new SelectColor(faceFeatures, decorations, Black, Teal);
	m_color = new SelectColor(skinShapes, new UnionVolume(faceFeatures, decorations), Yellow, featuresDecorations);
}

void Scene::update()
{
	
}

void Scene::initCamera(const int width, const int height, const float sNear, const float sFar)
{
	g_Camera->setEyeViewUp(lux::Vector(10.0, -3.0, 0.0), lux::Vector(-1.0, 0.0, 0.0), lux::Vector(0.0, 1.0, 0.0));
	g_Camera->setFov(DefaultFOV);
	g_Camera->setAspectRatio((double)width / (double)height);
	g_Camera->setNearPlane((double)sNear);
	g_Camera->setFarPlane((double)sFar);
}