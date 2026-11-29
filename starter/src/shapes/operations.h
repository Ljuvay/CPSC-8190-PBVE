#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <pbe.h>
#include <cmath>

/*
Color Operations
*/

class SelectColor : public lux::Volume<lux::Color>
{
public:
	SelectColor(const lux::ScalarField& d1, const lux::ScalarField& d2,
		const lux::ColorField& c1, const lux::ColorField& c2) :
		density1(d1), density2(d2), color1(c1), color2(c2) {}
	const lux::Color eval(const lux::Vector& P) const
	{
		if (density1->eval(P) > density2->eval(P))
			return color1->eval(P);
		return color2->eval(P);
	}
	virtual std::string typelabel() { return "SelectColor"; }
private:
	lux::ScalarField density1, density2;
	lux::ColorField color1, color2;
};

/*
Volume Operations
*/

class UnionVolume : public lux::Volume<float>
{
public:
	UnionVolume(const lux::ScalarField& v1, const lux::ScalarField& v2) :
		e1(v1), e2(v2) {}
	~UnionVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel()
	{
		std::string str = "Union";
		str = str + "(";
		str = str + e1->typelabel();
		str = str + ",";
		str = str + e2->typelabel();
		str = str + ")";
		return str;
	}
private:
	const lux::ScalarField e1, e2;
};

class IntersectionVolume : public lux::Volume<float>
{
public:
	IntersectionVolume(const lux::ScalarField& v1, const lux::ScalarField& v2) :
		e1(v1), e2(v2) {}
	~IntersectionVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel()
	{
		std::string str = "Intersection";
		str = str + "(";
		str = str + e1->typelabel();
		str = str + ",";
		str = str + e2->typelabel();
		str = str + ")";
		return str;
	}
private:
	const lux::ScalarField e1, e2;
};

class CutoutVolume : public lux::Volume<float>
{
public:
	CutoutVolume(const lux::ScalarField& v1, const lux::ScalarField& v2) :
		e1(v1), e2(v2) {}
	~CutoutVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel()
	{
		std::string str = "Cutout";
		str = str + "(";
		str = str + e1->typelabel();
		str = str + ",";
		str = str + e2->typelabel();
		str = str + ")";
		return str;
	}
private:
	const lux::ScalarField e1, e2;
};

class DilationVolume : public lux::Volume<float>
{
public:
	DilationVolume(const lux::ScalarField& v, const float d) :
		e(v), d(d) {}
	~DilationVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "dialation"; }
private:
	const lux::ScalarField e;
	const float d;
};

class ShellVolume : public lux::Volume<float>
{
public:
	ShellVolume(const lux::ScalarField& v, const float d) :
		e(v), d(d) 
	{
		lux::ScalarField f1(new DilationVolume(e, d / 2));
		lux::ScalarField f2(new DilationVolume(e, -d / 2));
		composed = lux::ScalarField(new CutoutVolume(f1, f2));
	}
	~ShellVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Shell"; }
private:
	lux::ScalarField composed;
	const lux::ScalarField e;
	const float d;
};

class BlinnBlendVolume : public lux::Volume<float>
{
public:
	BlinnBlendVolume(const lux::ScalarField& v1, const lux::ScalarField& v2) :
		e1(v1), e2(v2) {}
	~BlinnBlendVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel()
	{
		std::string str = "BlinnBlend";
		str = str + "(";
		str = str + e1->typelabel();
		str = str + ",";
		str = str + e2->typelabel();
		str = str + ")";
		return str;
	}
private:
	const lux::ScalarField e1, e2;
};

class MaskVolume : public lux::Volume<float>
{
public:
	MaskVolume(const lux::ScalarField& v) :
		e(v) {}
	~MaskVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Mask"; }
private:
	const lux::ScalarField e;
};

class ClampVolume : public lux::Volume<float>
{
public:
	ClampVolume(const lux::ScalarField& v1, const float fmin, const float fmax) :
		e(v1), fmin(fmin), fmax(fmax) {}
	~ClampVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Clamp"; }
private:
	const lux::ScalarField e;
	const float fmin, fmax;
};

class TranslateVolume : public lux::Volume<float>
{
public:
	TranslateVolume(const lux::ScalarField& v, const lux::Vector& t) :
		e(v), t(t) {}
	~TranslateVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Translate"; }
private:
	const lux::ScalarField e;
	const lux::Vector t;
};

class ScaleVolume : public lux::Volume<float>
{
public:
	ScaleVolume(const lux::ScalarField& v, const float l) :
		e(v), l(l) {}
	~ScaleVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Scale"; }
private:
	const lux::ScalarField e;
	const float l;
};

class RotateVolume : public lux::Volume<float>
{
public:
	RotateVolume(const lux::ScalarField& v, const lux::Vector& axis, const float theta) :
		e(v), n(axis), t(theta), R(lux::rotation(axis, theta)) {}
	~RotateVolume() {}
	const float eval(const lux::Vector& P) const;
	const lux::Vector grad(const lux::Vector& P) const;
	virtual std::string typelabel() { return "Rotate"; }

private:
	const lux::ScalarField e;
	const lux::Vector n;
	const float t;
	const lux::Matrix R;
};

/*
Field Operations
*/

template <typename T>
class AddField : public lux::Volume<T>
{
public:
	AddField(const std::shared_ptr<lux::Volume<T>>& v1, const std::shared_ptr<lux::Volume<T>>& v2) :
		e1(v1), e2(v2) {}
	const T eval(const lux::Vector& P) const override { return e1->eval(P) + e2->eval(P); }
	
private:
	std::shared_ptr<lux::Volume<T>> e1, e2;
};

template <typename T>
class SubtractField : public lux::Volume<T>
{
public:
	SubtractField(const std::shared_ptr<lux::Volume<T>>& v1, const std::shared_ptr<lux::Volume<T>>& v2) :
		e1(v1), e2(v2) {}
	const T eval(const lux::Vector& P) const override { return e1->eval(P) - e2->eval(P); }
private:
	std::shared_ptr<lux::Volume<T>> e1, e2;
};

template <typename T>
class NegateField : public lux::Volume<T>
{
public:
	NegateField(const std::shared_ptr<lux::Volume<T>>& v) :
		e(v) {}
	const T eval(const lux::Vector& P) const override { return -e->eval(P); }
private:
	std::shared_ptr<lux::Volume<T>> e;
};

template <typename T>
class MultiplyField : public lux::Volume<T>
{
public:
	MultiplyField(const std::shared_ptr<lux::Volume<T>>& v1, const std::shared_ptr<lux::Volume<T>>& v2) :
		e1(v1), e2(v2) {}
	const T eval(const lux::Vector& P) const override { return e1->eval(P) * e2->eval(P); }
private:
	std::shared_ptr<lux::Volume<T>> e1, e2;
};

template <typename T>
class DivideField : public lux::Volume<T>
{
public:
	DivideField(const std::shared_ptr<lux::Volume<T>>& v1, const std::shared_ptr<lux::Volume<T>>& v2) :
		e1(v1), e2(v2) {}
	const T eval(const lux::Vector& P) const override { return e1->eval(P) / e2->eval(P); }
private:
	std::shared_ptr<lux::Volume<T>> e1, e2;
};

template <typename T>
class ExpField : public lux::Volume<T>
{
public:
	ExpField(const std::shared_ptr<lux::Volume<T>>& v) :
		e(v) {}
	const T eval(const lux::Vector& P) const override { return std::exp(e->eval(P)); }
private:
	std::shared_ptr<lux::Volume<T>> e;
};

template <typename T>
class LogField : public lux::Volume<T>
{
public:
	LogField(const std::shared_ptr<lux::Volume<T>>& v) :
		e(v) {}
	const T eval(const lux::Vector& P) const override { return std::log(e->eval(P)); }
private:
	std::shared_ptr<lux::Volume<T>> e;
};

template <typename T>
class SinField : public lux::Volume<T>
{
public:
	SinField(const std::shared_ptr<lux::Volume<T>>& v) :
		e(v) {}
	const T eval(const lux::Vector& P) const override { return std::sin(e->eval(P)); }
private:
	std::shared_ptr<lux::Volume<T>> e;
};

template <typename T>
class CosField : public lux::Volume<T>
{
public:
	CosField(const std::shared_ptr<lux::Volume<T>>& v) :
		e(v) {}
	const T eval(const lux::Vector& P) const override { return std::cos(e->eval(P)); }
private:
	std::shared_ptr<lux::Volume<T>> e;
};

template <typename T>
class PowField : public lux::Volume<T>
{
public:
	PowField(const std::shared_ptr<lux::Volume<T>>& v, const float c) :
		e(v), c(c) {}
	const T eval(const lux::Vector& P) const override { return std::pow(e->eval(P), c); }
private:
	std::shared_ptr<lux::Volume<T>> e;
	float c;
};

template <typename T>
class AbsField : public lux::Volume<T>
{
public:
	AbsField(const std::shared_ptr<lux::Volume<T>>& v) :
		e(v) {}
	const T eval(const lux::Vector& P) const override { return std::abs(e->eval(P)); }
private:
	std::shared_ptr<lux::Volume<T>> e;
};

#endif // !OPERATIONS_H