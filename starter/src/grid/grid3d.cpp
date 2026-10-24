#include "grid3d.h"

void StampIt(ScalarGrid3D& grid, lux::Volume<float>& field, stampOps sOp)
{
	#pragma omp parallel for collapse(3) schedule(static)
	for (int i = 0; i < grid.getNx(); i++) {
		for (int j = 0; j < grid.getNy(); j++) {
			for (int k = 0; k < grid.getNz(); k++) {
				lux::Vector P = grid.grid2Wrld(i, j, k);
				float fVal = field.eval(P);
				float gVal = grid.get(i, j, k);

				float result;
				switch (sOp)
				{
				case stampOps::ADD: result = fVal + gVal; break;
				case stampOps::REPLACE: result = fVal; break;
				case stampOps::MAX: result = std::max(fVal, gVal); break;
				case stampOps::MIN: result = std::min(fVal, gVal); break;
				case stampOps::ALPHA: result = 0; break;
				}

				grid.set(i, j, k, result);
			}
		}
	}
}


ScalarGrid3D::ScalarGrid3D(const lux::Vector& LLC, const lux::Vector& URC, int nx, int ny, int nz, float emptyValue)
	: LLC(LLC), URC(URC), Nx(nx), Ny(ny), Nz(nz), emptyValue(emptyValue)
{
	dx = (URC.X() - LLC.X()) / (Nx - 1);
	dy = (URC.Y() - LLC.Y()) / (Ny - 1);
	dz = (URC.Z() - LLC.Z()) / (Nz - 1);
	Grid.resize(size_t(Nx) * Ny * Nz, emptyValue);
}

void ScalarGrid3D::set(int x, int y, int z, float value)
{
	if (inGrid(x, y, z))
	{
		Grid[index(x,y,z)] = value;
	}
}

float ScalarGrid3D::get(int x, int y, int z) const
{
	if (inGrid(x, y, z))
	{
		return Grid[index(x,y,z)];
	}
	return emptyValue;
}

const float ScalarGrid3D::eval(const lux::Vector& P) const
{
	float x = P.X(), y = P.Y(), z = P.Z();

	float x0 = (P.X() - LLC.X()) / dx;
	float y0 = (P.Y() - LLC.Y()) / dy;
	float z0 = (P.Z() - LLC.Z()) / dz;

	int ix = static_cast<int>(std::floor(x0));
	int iy = static_cast<int>(std::floor(y0));
	int iz = static_cast<int>(std::floor(z0));

	float tx = x0 - ix;
	float ty = y0 - iy;
	float tz = z0 - iz;

	float cnr000 = safeGet(ix, iy, iz);
	float cnr100 = safeGet(ix+1, iy, iz);
	float cnr010 = safeGet(ix, iy+1, iz);
	float cnr001 = safeGet(ix, iy, iz+1);
	float cnr110 = safeGet(ix+1, iy+1, iz);
	float cnr101 = safeGet(ix+1, iy, iz+1);
	float cnr011 = safeGet(ix, iy+1, iz+1);
	float cnr111 = safeGet(ix+1, iy+1, iz+1);

	float cnr00 = cnr000 * (1 - tx) + cnr100 * tx;
	float cnr10 = cnr010 * (1 - tx) + cnr110 * tx;
	float cnr01 = cnr001 * (1 - tx) + cnr101 * tx;
	float cnr11 = cnr011 * (1 - tx) + cnr111 * tx;

	float cnr0 = cnr00 * (1 - ty) + cnr10 * ty;
	float cnr1 = cnr01 * (1 - ty) + cnr11 * ty;

	return cnr0 * (1 - tz) + cnr1 * tz;
}

void ScalarGrid3D::wrld2Index(const lux::Vector& v, int& i, int& j, int& k) const
{
	//World points -> grid
	i = static_cast<int>(std::floor((v.X() - LLC.X()) / dx));
	j = static_cast<int>(std::floor((v.Y() - LLC.Y()) / dy));
	k = static_cast<int>(std::floor((v.Z() - LLC.Z()) / dz));
}

bool ScalarGrid3D::inGrid(int x, int y, int z) const
{
	return x >= 0 && x < Nx &&
		y >= 0 && y < Ny &&
		z >= 0 && z < Nz;
}

float ScalarGrid3D::safeGet(int x, int y, int z) const
{
	if (x < 0 || y < 0 || z < 0) return emptyValue;
	return get(static_cast<size_t>(x), static_cast<size_t>(y), static_cast<size_t>(z));
}