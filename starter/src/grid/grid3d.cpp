#include "grid3d.h"

ScalarGrid3D::ScalarGrid3D(const lux::Vector& LLC, const lux::Vector& URC, uint16_t Nx, uint16_t Ny, uint16_t Nz, float emptyValue)
	: LLC(LLC), URC(URC), Nx(Nx), Ny(Ny), Nz(Nz), emptyValue(emptyValue)
{
	dx = (URC.X() - LLC.X()) / Nx;
	dy = (URC.Y() - LLC.Y()) / Ny;
	dz = (URC.Z() - LLC.Z()) / Nz;
}

void ScalarGrid3D::set(uint16_t x, uint16_t y, uint16_t z, float value)
{
	if (inGrid(x, y, z))
	{
		Grid[index(x,y,z)] = value;
	}
}

float ScalarGrid3D::get(uint16_t x, uint16_t y, uint16_t z) const
{
	if (inGrid(x, y, z))
	{
		return Grid[index(x,y,z)];
	}
	return emptyValue;
}

bool ScalarGrid3D::inGrid(uint16_t x, uint16_t y, uint16_t z) const
{
	return (x < Nx) && (y < Ny) && (z < Nz);
}