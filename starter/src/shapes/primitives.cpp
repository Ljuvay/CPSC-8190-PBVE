#include <string>

#include "primitives.h"

//#define M_PI 3.14159265

/* Plane */

PlaneVolume::PlaneVolume(const lux::Vector& normal, const float distanceFromOrigin) :
	normal(normal), distanceFromOrigin(distanceFromOrigin) {}

const float PlaneVolume::eval(const lux::Vector& P) const
{
	return lux::dot_product(P, normal) + distanceFromOrigin;
}

const lux::Vector PlaneVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0f, 0.0f, 0.0f); // WIP
}

/* Torus */

TorusVolume::TorusVolume(const lux::Vector& cen, const lux::Vector& norm, const float Rmajor, const float Rminor) :
	center(cen), norm(norm), Rmajor(Rmajor), Rminor(Rminor) {}

const float TorusVolume::eval(const lux::Vector& P) const
{
	lux::Vector d = P - center;
	float Zn = lux::dot_product(d, norm);
	lux::Vector perp = d - norm * Zn;
	float perpSq = lux::dot_product(perp, perp);
	float distSq = lux::dot_product(d, d);
	float term1 = distSq + Rmajor * Rmajor - Rminor * Rminor;
	return 4 * Rmajor * Rmajor * perpSq - term1*term1;
}

const lux::Vector TorusVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0f); // WIP
}

ConeVolume::ConeVolume(const lux::Vector& cen, const lux::Vector& axis, float height, float angle) :
	cen(cen), axis(axis), height(height), angle(angle) {}

const float ConeVolume::eval(const lux::Vector& P) const
{
	lux::Vector d = P - cen;
	float len = std::sqrt(lux::dot_product(d, d));
	if (len < 1e-6f) return 0.0f;

	float Zn = lux::dot_product(d, axis);
	if (Zn > height) return height - Zn;
	if (Zn < 0.0f) return Zn;

	float cosAngle = Zn / len;
	cosAngle = std::max(-1.0f, std::min(1.0f, cosAngle));
	return angle - std::acos(cosAngle);
}

const lux::Vector ConeVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

EllipseVolume::EllipseVolume(const lux::Vector& cen, const lux::Vector& axis, const float Rmajor, const float Rminor) :
	cen(cen), axis(axis), Rmajor(Rmajor), Rminor(Rminor) {}

const float EllipseVolume::eval(const lux::Vector& P) const
{
	lux::Vector d = P - cen;
	float Zn = lux::dot_product(d, axis);
	lux::Vector perp = d - axis * Zn;
	float perpSq = lux::dot_product(perp, perp);
	return 1 - ((Zn * Zn) / (Rmajor * Rmajor)) - ((perpSq) / (Rminor * Rminor));
}

const lux::Vector EllipseVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

/* Box */

BoxVolume::BoxVolume(const lux::Vector& center, float R, float P) :
	center(center), R(R), power(P) {}

const float BoxVolume::eval(const lux::Vector& P) const
{
	lux::Vector x = P - center;
	float xp = std::pow(x.X(), power);
	float yp = std::pow(x.Y(), power);
	float zp = std::pow(x.Z(), power);
	return std::pow(R, 2 * power) - xp - yp - zp;
}

const lux::Vector BoxVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0); // WIP
}

/*
Icosahedron
*/

IcosahedronVolume::IcosahedronVolume(const lux::Vector& center) :
	center(center) {}

const float IcosahedronVolume::eval(const lux::Vector& P) const
{
	lux::Vector d = P - center;
	float len = std::sqrt(lux::dot_product(d, d));

	if (len > 1.8 * M_PI) return -1.8 * M_PI;

	float T = 1.61803399; //Golden Ratio
	float x = d.X(), y = d.Y(), z = d.Z();

	return std::cos(x + (T * y)) + std::cos(x - (T * y))
		+ std::cos(y + (T * z)) + std::cos(y - (T * z))
		+ std::cos(z - (T * x)) + std::cos(z + (T * x)) - 2.0;
}

const lux::Vector IcosahedronVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

/*
Steiner Patch
*/

SteinerPatchVolume::SteinerPatchVolume(const lux::Vector& center) :
	center(center) {}

const float SteinerPatchVolume::eval(const lux::Vector& P) const
{
	lux::Vector d = P - center;
	float x = d.X(), y = d.Y(), z = d.Z();
	float xx = x * x, yy = y * y, zz = z * z;
	return -((xx*yy)+(xx*zz)+(yy*zz)-(x*y*z));
}

const lux::Vector SteinerPatchVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

CylinderVolume::CylinderVolume(const lux::Vector& center, const lux::Vector& normal, const float radius)
	: center(center), normal(normal), radius(radius) {}

const float CylinderVolume::eval(const lux::Vector& P) const
{
	lux::Vector x = P - center;
	lux::Vector Xperp = x - (lux::dot_product(x, normal) * normal);
	float cylInf = radius - Xperp.magnitude();
	return cylInf;
}

const lux::Vector CylinderVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}
