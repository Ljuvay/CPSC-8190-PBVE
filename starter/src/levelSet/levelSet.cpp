#include "levelSet.h"

float v_length(const lux::Vector& v)
{
	return std::sqrt((v.X() * v.X()) + (v.Y() * v.Y()) + (v.Z() * v.Z()));
}

// www.geometrictools.com/Documentation/DistancePoint3Triangle3.pdf
float pt2Tri(const lux::Vector& P, const lux::Vector& p0, const lux::Vector& p1, const lux::Vector& p2)
{
	lux::Vector B = p0,
		E0 = p1 - p0,
		E1 = p2 - p0,
		D = B - P;
	float a = lux::dot_product(E0, E0);
	float b = lux::dot_product(E0, E1);
	float c = lux::dot_product(E1, E1);
	float d = lux::dot_product(E0, D);
	float e = lux::dot_product(E1, D);
	float f = lux::dot_product(D, D);

	float s = b * e - c * d;
	float t = b * d - a * e;
	float det = std::fabs(a * c - b * b);
	if (s + t <= det)
	{
		if (s < 0)
		{
			if (t < 0) 
			{
				// region 4
				if (d < 0)
				{
					t = 0;
					if (-d >= a)
					{
						s = 1;
					}
					else
					{
						s = -d / a;
					}
				}
				else
				{
					s = 0;
					if (e >= 0)
					{
						t = 0;
					}
					else if (-e >= c)
					{
						t = 1;
					}
					else
					{
						t = -e / c;
					}
				}
			}
			else
			{
				// region 3
				s = 0;
				if (e >= 0)
				{
					t = 0;
				}
				else if (-e >= c)
				{
					t = 1;
				}
				else
				{
					t = -e / c;
				}
			}
		}
		else if (t < 0)
		{
			// region 5
			t = 0;
			if (d >= 0)
			{
				s = 0;
			}
			else if (-d >= a)
			{
				s = 1;
			}
			else
			{
				s = -d / a;
			}
		}
		else
		{
			// region 0
			s /= det;
			t /= det;
		}
	}
	else
	{
		if (s < 0)
		{
			// region 2
			float tmp0 = b + d;
			float tmp1 = c + e;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a - 2 * b + c;
				if (numer >= denom)
				{
					s = 1;
				}
				else
				{
					s = numer / denom;
				}
				t = 1 - s;
			}
			else
			{
				s = 0;
				if (tmp1 <= 0)
				{
					t = 1;
				}
				else if (e >= 0)
				{
					t = 0;
				}
				else
				{
					t = -e / c;
				}
			}
		}
		else if (t < 0)
		{
			// region 6
			float tmp0 = b + e;
			float tmp1 = a + d;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a - 2 * b + c;
				if (numer >= denom)
				{
					t = 1;
				}
				else
				{
					t = numer / denom;
				}
				s = 1 - t;
			}
			else
			{
				t = 0;
				if (tmp1 <= 0)
				{
					s = 1;
				}
				else if (d >= 0)
				{
					s = 0;
				}
				else 
				{
					s = -d / a;
				}
			}

		}
		else
		{
			// region 1
			float numer = (c + e) - (b + d);
			if (numer <= 0)
			{
				s = 0;
			}
			else {
				float denom = a - 2 * b + c;
				if (numer >= denom)
				{
					s = 1;
				}
				else
				{
					s = numer / denom;
				}
			}
			t = 1 - s;
		}
	}

	lux::Vector closest(B.X() + s * E0.X() + t * E1.X(),
		B.Y() + s * E0.Y() + t * E1.Y(),
		B.Z() + s * E0.Z() + t * E1.Z());
	return v_length(closest - P);
}

float testHit(const Ray& r, const lux::Vector& x0, const lux::Vector& x1, const lux::Vector& x2)
{
	lux::Vector e1 = x1 - x0, e2 = x2 - x0;
	lux::Vector Nt = (lux::cross_product(e2, e1) / v_length(lux::cross_product(e2, e1)));
	
	if (std::fabs(lux::dot_product(Nt, r.direction)) < 1e-6f) return -1.0f;
	
	float d = lux::dot_product(Nt, (x0 - r.origin)) / lux::dot_product(Nt, r.direction);

	float u = (lux::dot_product(lux::cross_product(e2, r.origin - x0 + d * r.direction), (lux::cross_product(e2, e1))) / lux::dot_product(lux::cross_product(e2, e1), lux::cross_product(e2, e1)));
	float v = -(lux::dot_product(lux::cross_product(e1, r.origin - x0 + d * r.direction), (lux::cross_product(e2, e1))) / lux::dot_product(lux::cross_product(e2, e1), lux::cross_product(e2, e1)));

	if ((0 <= u && u <= 1) && (0 <= v && v <= 1) && (u + v <= 1))
		return d;
	return -1.0f;
}

namespace levelSet
{
	GriddedVolume<float>* fromMesh(const Mesh& mesh, float bandwidth, uint16_t resolution)
	{
		std::cout << "Building levelset\n";
		// Create triangles
		struct triangle
		{
			lux::Vector p0, p1, p2;
			lux::Vector normal;
		};
		std::vector<triangle> triangles;

		for (int i = 0; i < mesh.indices.size(); i += 3)
		{
			triangle t;
			t.p0 = mesh.vertices[mesh.indices[i]];
			t.p1 = mesh.vertices[mesh.indices[i + 1]];
			t.p2 = mesh.vertices[mesh.indices[i + 2]];
			lux::Vector tx = lux::cross_product(t.p1 - t.p0, t.p2 - t.p0);
			float length = v_length(tx);
			t.normal = lux::Vector(tx.X() / length, tx.Y() / length, tx.Z() / length);
			triangles.push_back(t);
		}

		/*
		Process A
		1) Find rectangular set of grid points bounding each triangle
		2) Expand grid points by bandwith in either direction
		3) For each gridpoint compute distance to triangle
		4) If that distance is less than the abs of the value at the
		   grid point then replace the grid point value w/ the distance
		*/
		struct bound { lux::Vector LLC, URC; };
		std::vector<std::pair<triangle, bound>> tBounds;
		float lowest = std::numeric_limits<float>::lowest();
		float highest = std::numeric_limits<float>::max();
		for (const triangle& t : triangles)
		{
			lux::Vector llc(highest, highest, highest), urc(lowest, lowest, lowest);
			bound B{ llc, urc };
			
			B.URC = lux::Vector(
				std::max({ B.URC.X(), t.p0.X(), t.p1.X(), t.p2.X() }),
				std::max({ B.URC.Y(), t.p0.Y(), t.p1.Y(), t.p2.Y() }),
				std::max({ B.URC.Z(), t.p0.Z(), t.p1.Z(), t.p2.Z() })
			);

			B.LLC = lux::Vector(
				std::min({ B.LLC.X(), t.p0.X(), t.p1.X(), t.p2.X() }),
				std::min({ B.LLC.Y(), t.p0.Y(), t.p1.Y(), t.p2.Y() }),
				std::min({ B.LLC.Z(), t.p0.Z(), t.p1.Z(), t.p2.Z() })
			);

			//Expand by bandwidth
			B.URC += lux::Vector(bandwidth, bandwidth, bandwidth);
			B.LLC -= lux::Vector(bandwidth, bandwidth, bandwidth);

			tBounds.push_back(std::pair<triangle, bound>(t, B));
		}

		lux::Vector meshLLC(highest, highest, highest), meshURC(lowest, lowest, lowest);

		for (const lux::Vector& v : mesh.vertices)
		{
			meshURC = lux::Vector(std::max(v.X(), meshURC.X()), std::max(v.Y(), meshURC.Y()), std::max(v.Z(), meshURC.Z()));
			meshLLC = lux::Vector(std::min(v.X(), meshLLC.X()), std::min(v.Y(), meshLLC.Y()), std::min(v.Z(), meshLLC.Z()));
		}

		meshURC += lux::Vector(bandwidth, bandwidth, bandwidth);
		meshLLC -= lux::Vector(bandwidth, bandwidth, bandwidth);

		ScalarGrid3D* grid = new ScalarGrid3D(meshLLC, meshURC, resolution, resolution, resolution, -1e8);

		for (std::pair<triangle, bound> tb : tBounds)
		{
			triangle& t = tb.first;
			bound& b = tb.second;

			int iMin, iMax, jMin, jMax, kMin, kMax;
			grid->wrld2Index(b.LLC, iMin, jMin, kMin);
			grid->wrld2Index(b.URC, iMax, jMax, kMax);
			iMin = std::max(iMin, 0);
			iMax = std::min(iMax, (int)grid->getNx() - 1);
			jMin = std::max(jMin, 0);
			jMax = std::min(jMax, (int)grid->getNy() - 1);
			kMin = std::max(kMin, 0);
			kMax = std::min(kMax, (int)grid->getNz() - 1);

			for(int i = iMin; i <= iMax; i++)
				for(int j = jMin; j <= jMax; j++)
					for (int k = kMin; k <= kMax; k++){
						lux::Vector current = grid->grid2Wrld(i, j, k);
						float dist = pt2Tri(current, t.p0, t.p1, t.p2);
						if (dist < std::fabs(grid->get(i, j, k)))
						{
							grid->set(i, j, k, dist);
						}
					}
		}

		/* 
		Process B
		Choose a bounding face of the grid, loop over the grid points on the face and do
		1) Cast a ray from the grid point into the volume along the axis line
		2) Compute the set of intersection points with the geometry
		3) At each grid point along the ray, set the sign of the grid value
		according to the number of intersections (negative for even intersections
		positive for odd intersections)
		*/

		//x = 0 is our face
		#pragma omp parallel for collapse(2) schedule(dynamic, 4)
		for(int j = 0; j < grid->getNy(); j++)
			for (int k = 0; k < grid->getNz(); k++) {
				Ray r(grid->grid2Wrld(0, j, k), lux::Vector(1.0, 0.0, 0.0));
				float rayY = r.origin.Y(), rayZ = r.origin.Z();
				std::vector<float> hits;

				for (const auto& tb : tBounds)
				{
					const triangle& t = tb.first;
					const bound& b = tb.second;

					if (rayY < b.LLC.Y() || rayY > b.URC.Y()) continue;
					if (rayZ < b.LLC.Z() || rayZ > b.URC.Z()) continue;

					float d = testHit(r, t.p0, t.p1, t.p2);
					if (d > 0)
						hits.push_back(r.origin.X() + d);
				}
				std::sort(hits.begin(), hits.end());

				uint32_t nHits = 0;
				for (int i = 0; i < grid->getNx(); i++)
				{
					float x = grid->grid2Wrld(i, j, k).X();
					while (nHits < hits.size() && hits[nHits] < x) nHits++;

					float v = std::fabs(grid->get(i, j, k));
					grid->set(i, j, k, (nHits % 2 == 1) ? v : -v);
				}
			}
		std::cout << "levelset done\n";
		return new GriddedVolume<float>(grid);
	}
}