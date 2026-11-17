#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include "pbe.h"
#include <cmath>

/* SphereVolume From Starter Code
class SphereVolume : public lux::Volume<float>
{
public:
	SphereVolume(const lux::Vector& cen, const float rad);
	~SphereVolume() {}

	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;

	virtual std::string typelabel() { return std::string("Sphere"); }

private:
	lux::Vector center;
	float radius;
};
*/

class TorusVolume : public lux::Volume<float>
{
public:
	TorusVolume(const lux::Vector& cen, const lux::Vector& norm, const float Rmajor, const float Rminor);
	~TorusVolume() {}

	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;

	virtual std::string typelabel() { return std::string("Torus"); }

private:
	lux::Vector center, norm;
	float Rmajor, Rminor;
};

/*
Cone
*/

class ConeVolume : public lux::Volume<float>
{
public:
	ConeVolume(const lux::Vector& cen, const lux::Vector& axis, float height, float angle);
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return std::string("Cone"); }
private:
	lux::Vector cen, axis;
	float height, angle;
};

/*
Ellipse
*/

class EllipseVolume : public lux::Volume<float>
{
public:
	EllipseVolume(const lux::Vector& cen, const lux::Vector& axis, const float Rmajor, const float Rminor);
	~EllipseVolume() {}

	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;

	virtual std::string typelabel() { return std::string("Ellipse"); }
private:
	lux::Vector cen, axis;
	float Rmajor, Rminor;
};

class PlaneVolume : public lux::Volume<float>
{
public:
	PlaneVolume(const lux::Vector& normal, const float distanceFromOrigin);
	~PlaneVolume() {}

	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;

	virtual std::string typelabel() { return std::string("Plane"); }

private:
	lux::Vector normal;
	float distanceFromOrigin;
};

class BoxVolume : public lux::Volume<float>
{
public:
	BoxVolume(const lux::Vector& center, const float R, const float P);
	~BoxVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Box"; }
private:
	lux::Vector center;
	float R, power;
};

class IcosahedronVolume : public lux::Volume<float>
{
public:
	IcosahedronVolume(const lux::Vector& center);
	~IcosahedronVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Icosahedron"; }
private:
	lux::Vector center;
};

class SteinerPatchVolume : public lux::Volume<float>
{
public:
	SteinerPatchVolume(const lux::Vector& center);
	~SteinerPatchVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "SteinerPatch"; }
private:
	lux::Vector center;
};

class CylinderVolume : public lux::Volume<float>
{
public:
	CylinderVolume(const lux::Vector& center, const lux::Vector& normal, const float radius);
	~CylinderVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Cylinder"; }
private:
	lux::Vector center{};
	lux::Vector normal{};
	float radius{};
};

#endif // !PRIMITIVES_H