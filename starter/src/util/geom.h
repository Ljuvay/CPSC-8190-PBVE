#ifndef GEOM_H
#define GEOM_H

#include <cmath>

#include "pbe.h"
#include "ray.h"

namespace UTIL
{
	namespace GEOM
	{
		inline float v_length(const lux::Vector& v);
		inline float testHit(const Ray& r, const lux::Vector& x0, const lux::Vector& x1, const lux::Vector& x2);

		inline float testHit(const Ray& r, const lux::Vector& x0, const lux::Vector& x1, const lux::Vector& x2)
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

		inline float v_length(const lux::Vector& v)
		{
			return std::sqrt((v.X() * v.X()) + (v.Y() * v.Y()) + (v.Z() * v.Z()));
		}

		// www.geometrictools.com/Documentation/DistancePoint3Triangle3.pdf
		inline float pt2Tri(const lux::Vector& P, const lux::Vector& p0, const lux::Vector& p1, const lux::Vector& p2)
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
	}
}

#endif // !GEOM_H
