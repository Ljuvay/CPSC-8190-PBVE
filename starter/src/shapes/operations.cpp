#include "operations.h"

/*
Union Volume
*/

const float UnionVolume::eval(const lux::Vector& P) const
{
	return std::max(e1->eval(P), e2->eval(P));
}

const lux::Vector UnionVolume::grad(const lux::Vector& P) const
{
	if (e1->eval(P) > e2->eval(P))
	{
		return e1->grad(P);
	}
	return e2->grad(P);
}

/*
Intersection Volume
*/

const float IntersectionVolume::eval(const lux::Vector& P) const
{
	return std::min(e1->eval(P), e2->eval(P));
}

const lux::Vector IntersectionVolume::grad(const lux::Vector& P) const
{
	if (e1->eval(P) < e2->eval(P))
	{
		return e1->grad(P);
	}
	return e2->grad(P);
}

/*
Cutout Volume
*/

const float CutoutVolume::eval(const lux::Vector& P) const
{
	return std::min(e1->eval(P), -e2->eval(P));
}

const lux::Vector CutoutVolume::grad(const lux::Vector& P) const
{
	if (e1->eval(P) < -e2->eval(P))
	{
		return e1->grad(P);
	}
	return -e2->grad(P);
}

/*
Dilation Volume
*/

const float DilationVolume::eval(const lux::Vector& P) const
{
	return e->eval(P) + d;
}

const lux::Vector DilationVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

/*
Shell Volume
*/

const float ShellVolume::eval(const lux::Vector& P) const
{
	return composed->eval(P);
}

const lux::Vector ShellVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

/*
Blinn Blend Volume
*/

const float BlinnBlendVolume::eval(const lux::Vector& P) const
{
	return std::exp(1.0 * e1->eval(P)) + std::exp(1.0 * e2->eval(P)) - 2;
}

const lux::Vector BlinnBlendVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0f, 0.0f, 0.0f);
// WIP
}

/*
Mask Volume
*/

const float MaskVolume::eval(const lux::Vector& P) const
{
	float eValue = e->eval(P);
	if (eValue > 0) return 1;
	else if (eValue <= 0) return 0;
	return 0.0;
}

const lux::Vector MaskVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0f, 0.0f, 0.0f);
}

/*
Clamp Volume
*/

const float ClampVolume::eval(const lux::Vector& P) const
{
	if (e->eval(P) <= fmin) { return fmin; }
	else if (e->eval(P) > fmin && e->eval(P) < fmax) { return e->eval(P); }
	else if (e->eval(P) >= fmax) { return fmax; }
	return 0.0;
}

const lux::Vector ClampVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0f, 0.0f, 0.0f); // WIP
}

/*
Translate Volume
*/

const float TranslateVolume::eval(const lux::Vector& P) const
{
	return e->eval(P - t);
}

const lux::Vector TranslateVolume::grad(const lux::Vector& P) const
{
	return e->grad(P - t);
}

/*
Scale Volume
*/

const float ScaleVolume::eval(const lux::Vector& P) const
{
	return e->eval(P / l);
}

const lux::Vector ScaleVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}

/*
Rotate Volume
*/

const float RotateVolume::eval(const lux::Vector& P) const
{
	const lux::Vector Q = R.transpose() * P;
	return e->eval(Q);
}

const lux::Vector RotateVolume::grad(const lux::Vector& P) const
{
	return lux::Vector(0.0, 0.0, 0.0);
}