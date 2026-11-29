#ifndef VECTORFIELD_H
#define VECTORFIELD_H

#include "pbe.h"

class IdentityVectorVolume : public lux::Volume<lux::Vector>
{
public:
	IdentityVectorVolume() {};

	const lux::Vector eval(const lux::Vector& P) const { return P; }

	const lux::Matrix grad(const lux::Vector& P) const { return lux::unitMatrix(); }
};

inline lux::VectorField identity()
{
	return lux::VectorField(new IdentityVectorVolume());
}

class GradientVectorVolume : public lux::Volume<lux::Vector>
{
public:
	GradientVectorVolume(const lux::ScalarField& v) : elem(v) {}

	const lux::Vector eval(const lux::Vector& P) const { return elem->grad(P); }

private:
	lux::ScalarField elem;
};

inline lux::VectorField grad(const lux::ScalarField& e) { return lux::VectorField(new GradientVectorVolume(e)); }

class WarpScalarVolume : public lux::Volume<float>
{
public:
	WarpScalarVolume(const lux::ScalarField& v, const lux::VectorField& map) : elem(v), mapX(map) {}
	const float eval(const lux::Vector& P) const
	{
		lux::Vector X = mapX->eval(P);
		return elem->eval(X);
	}

	const lux::Vector grad(const lux::Vector& P) const
	{
		lux::Vector X = mapX->eval(P);
		lux::Matrix gX = mapX->grad(P);
		return gX * elem->grad(X);
	}

private:
	const lux::ScalarField elem;
	lux::VectorField mapX;
};

class WarpVectorVolume : public lux::Volume<lux::Vector>
{
public:
	WarpVectorVolume(const lux::VectorField& v, const lux::VectorField& map) : elem(v), mapX(map) {}
	const lux::Vector eval(const lux::Vector& P) const
	{
		lux::Vector X = mapX->eval(P);
		return elem->eval(X);
	}

	const lux::Matrix grad(const lux::Vector& P) const
	{
		lux::Vector X = mapX->eval(P);
		lux::Matrix gX = mapX->grad(P);
		return gX * elem->grad(X);
	}

private:
	const lux::VectorField elem;
	lux::VectorField mapX;
};

inline lux::ScalarField warp(const lux::ScalarField& f, const lux::VectorField& map)
{
	return lux::ScalarField(new WarpScalarVolume(f, map));
}

inline lux::ScalarField pow(const lux::ScalarField& f, float c)
{
	return lux::ScalarField(new PowField<float>(f, c));
}

inline lux::ScalarField abs(const lux::ScalarField& f)
{
	return lux::ScalarField(new AbsField<float>(f));
}

inline lux::VectorField IteratedNPT(lux::ScalarField f, int N)
{
	lux::VectorField identity(new IdentityVectorVolume());
	lux::VectorField NPT = identity - f * grad(f) / (grad(f) * grad(f));
	lux::VectorField result(new IdentityVectorVolume());
	for (int i{ 0 }; i < N;i++)
	{
		result = lux::VectorField(new WarpVectorVolume(result, NPT));
	}
	return result;
}



#endif // !VECTORFIELD_H