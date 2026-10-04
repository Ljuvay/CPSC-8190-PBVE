#include "levelSet.h"

namespace UTIL
{
	namespace LEVELSET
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
				float length = UTIL::GEOM::v_length(tx);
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

				for (int i = iMin; i <= iMax; i++)
					for (int j = jMin; j <= jMax; j++)
						for (int k = kMin; k <= kMax; k++) {
							lux::Vector current = grid->grid2Wrld(i, j, k);
							float dist = GEOM::pt2Tri(current, t.p0, t.p1, t.p2);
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
			uint32_t oddHitCounter = 0;
#pragma omp parallel for collapse(2) schedule(dynamic, 4)
			for (int j = 0; j < grid->getNy(); j++)
				for (int k = 0; k < grid->getNz(); k++) {
					Ray r(grid->grid2Wrld(0, j, k) + lux::Vector(0.0,0.0014,0.0029), lux::Vector(1.0, 0.0, 0.0));
					float rayY = r.origin.Y(), rayZ = r.origin.Z();
					std::vector<float> hits;

					for (const auto& tb : tBounds)
					{
						const triangle& t = tb.first;
						const bound& b = tb.second;

						if (rayY < b.LLC.Y() || rayY > b.URC.Y()) continue;
						if (rayZ < b.LLC.Z() || rayZ > b.URC.Z()) continue;
						
						float d = UTIL::GEOM::testHit(r, t.p0, t.p1, t.p2);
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
						if (nHits % 2 == 1) oddHitCounter++;
				}
			std::cout << "levelset done\n";
			std::cout << "Odd hit count: " << oddHitCounter << "\n";
			return new GriddedVolume<float>(grid);
		}
	}
}