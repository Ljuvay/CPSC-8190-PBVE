#ifndef GRID3D_H
#define GRID3D_H

#include "pbe.h"
#include <cstdint>
#include <limits>

class ScalarGrid3D
{
public:
	ScalarGrid3D(const lux::Vector& LLC, const lux::Vector& URC, uint16_t nx, uint16_t ny, uint16_t nz, float defVal);
	~ScalarGrid3D() {}

	void set(uint16_t x, uint16_t y, uint16_t z, float value);
	float get(uint16_t x, uint16_t y, uint16_t z) const;
	const float eval(const lux::Vector& P) const;

	lux::Vector grid2Wrld(uint16_t x, uint16_t y, uint16_t z) const
	{
		return lux::Vector(LLC.X() + x * dx, LLC.Y() + y * dy, LLC.Z() + z * dz);
	}

	void wrld2Index(const lux::Vector& v, int& i, int& j, int& k) const;

	const uint16_t getNx() const { return Nx; }
	const uint16_t getNy() const { return Ny; }
	const uint16_t getNz() const { return Nz; }

	const lux::Vector& getLLC() const { return LLC; }
	const lux::Vector& getURC() const { return URC; }

private:
	bool inGrid(uint16_t x, uint16_t y, uint16_t z) const;
	size_t index(uint16_t x, uint16_t y, uint16_t z) const { return x + Nx * (y + Ny * z); }
	float safeGet(int x, int y, int z) const;

	std::vector<float> Grid;
	lux::Vector LLC, URC;
	uint16_t Nx, Ny, Nz;
	float dx, dy, dz;
	float emptyValue = -std::numeric_limits<float>::max();
};

class SparseScalarGrid3D
{

};

template<typename T>
class GriddedVolume : public lux::Volume<T>
{
public:
	GriddedVolume(const ScalarGrid3D* g) : grid(g) {}
	const T eval(const lux::Vector& P) const override { return grid->eval(P); }
	const lux::Vector grad(const lux::Vector& P) const override { return lux::Vector(0.0, 0.0, 0.0); }
	virtual std::string typelabel() { return std::string("GriddedVolume"); }

	const lux::Vector& getLLC() { return grid->getLLC(); }
	const lux::Vector& getURC() { return grid->getURC(); }

private:
	const ScalarGrid3D* grid;
};

enum class stampOps
{
	ADD,
	REPLACE,
	MAX,
	MIN,
	ALPHA
};

void StampIt(ScalarGrid3D& grid, lux::Volume<float>& field, stampOps sOp = stampOps::REPLACE);

#endif // !GRID3D_H
