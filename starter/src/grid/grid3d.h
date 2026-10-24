#ifndef GRID3D_H
#define GRID3D_H

#include "pbe.h"
#include <cstdint>
#include <limits>
#include <omp.h>

class ScalarGrid3D
{
public:
	ScalarGrid3D(const lux::Vector& LLC, const lux::Vector& URC, int nx, int ny, int nz, float defVal);
	~ScalarGrid3D() {}

	void set(int x, int y, int z, float value);
	float get(int x, int y, int z) const;
	const float eval(const lux::Vector& P) const;

	lux::Vector grid2Wrld(int x, int y, int z) const
	{
		return lux::Vector(LLC.X() + x * dx, LLC.Y() + y * dy, LLC.Z() + z * dz);
	}

	void wrld2Index(const lux::Vector& v, int& i, int& j, int& k) const;

	const int getNx() const { return Nx; }
	const int getNy() const { return Ny; }
	const int getNz() const { return Nz; }
	const float getdx() const { return dx; }
	const float getdy() const { return dy; }
	const float getdz() const { return dz; }

	const lux::Vector& getLLC() const { return LLC; }
	const lux::Vector& getURC() const { return URC; }

private:
	bool inGrid(int x, int y, int z) const;
	size_t index(int x, int y, int z) const { return x + Nx * (y + Ny * z); }
	float safeGet(int x, int y, int z) const;

	std::vector<float> Grid;
	lux::Vector LLC, URC;
	int Nx, Ny, Nz;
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
