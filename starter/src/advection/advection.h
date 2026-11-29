#ifndef ADVECTION_H
#define ADVECTION_H

#include "pbe.h"

class AdvectVolume : public lux::Volume<float>
{
public:
	AdvectVolume(const lux::ScalarField& v, const lux::VectorField& u, const float delt)
		: elem(v), velocity(u), dt(delt) { }
	~AdvectVolume(){}

	const float eval(const lux::Vector& P) const
	{
		lux::Vector X = P - (velocity->eval(P)) * dt;
		return elem->eval(X);
	}

	const lux::Vector grad(const lux::Vector& P) const
	{
		lux::Vector X = P - (velocity->eval(P)) * dt;
		lux::Matrix M = lux::unitMatrix() - (velocity->grad(P)) * dt;
		return (elem->grad(X)) * M;
	}

private:
	const lux::ScalarField elem;
	lux::VectorField velocity;
	float dt;
};



#endif // !ADVECTION_H
