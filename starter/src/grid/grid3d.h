#ifndef GRID3D_H
#define GRID3D_H

#include "pbe.h"

class ScalarGrid3D
{
public:
	ScalarGrid3D(const lux::Vector& LLC, const lux::Vector& URC, uint16_t Nx, uint16_t Ny, uint16_t Nz, float defVal);
	~ScalarGrid3D() {}

	void set(uint16_t x, uint16_t y, uint16_t z, float value);
	float get(uint16_t x, uint16_t y, uint16_t z) const;
	const float eval(const lux::Vector& P) const;

private:
	bool inGrid(uint16_t x, uint16_t y, uint16_t z) const;
	size_t index(uint16_t x, uint16_t y, uint16_t z) const { return x + Nx * (y + Ny * z); }

	std::vector<float> Grid;
	lux::Vector LLC, URC;
	uint16_t Nx, Ny, Nz;
	float dx, dy, dz;
	float emptyValue = 0.0f;
};

class SparseScalarGrid3D
{

};

template<typename T>
class GriddedVolume : public lux::Volume<T>
{
public:
	GriddedVolume(const ScalarGrid* g) : grid(g) {}
	const T eval(const lux::Vector& P) const override { return grid->eval(P); }
	const lux::Vector grad(const lux::Vector& P) const override {}
	virtual std::string typelabel() { return std::string("GriddedVolume"); }

private:
	const ScalarGrid* grid;
};

#endif // !GRID3D_H
