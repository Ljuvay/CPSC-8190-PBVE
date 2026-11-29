
#include "ImplicitVolumeShapes.h"
#include "ImplicitVectorShapes.h"
#include "ImplicitMatrixShapes.h"
#include "ImplicitColors.h"
#include "Fields.h"


using namespace std;
namespace lux
{


const float  evaluate( const ScalarField& v, const Vector& P ) { return v->eval(P); }
const Vector evaluate( const VectorField& v, const Vector& P ) { return v->eval(P); }
const Color  evaluate( const ColorField&  v, const Vector& P ) { return v->eval(P); }
const Matrix evaluate( const MatrixField& v, const Vector& P ) { return v->eval(P); }

ScalarField ScalarField::operator+( const ScalarField& e2 ) { return add(*this,e2); }
ColorField ColorField::operator+( const ColorField& e2 ) { return add(*this,e2); }
VectorField VectorField::operator+( const VectorField& e2 ) { return add(*this,e2); }
MatrixField MatrixField::operator+( const MatrixField& e2 ) { return MatrixField( new AddMatrixVolume(*this,e2) ); }



ScalarField constant( const float v ) { return ScalarField( new ConstantVolume(v) ); }
VectorField constant( const Vector& v ) { return VectorField(new ConstantVectorVolume(v)); }
ColorField  constant( const Color& v ) { return ColorField(new ConstantColor(v)); }
MatrixField constant( const Matrix& v ) { return MatrixField( new ConstantMatrixVolume(v) ); }

VectorField VectorField::operator-(const VectorField& e2) { return subtract(*this, e2); }
//VectorField VectorField::operator^(const VectorField& e2) { return cross(*this, e2); }
VectorField VectorField::operator/(const ScalarField& e2) { return divide(*this, e2); }
VectorField VectorField::operator*(const ScalarField& e2) { return multiply(*this, e2); }
//ScalarField VectorField::operator*(const VectorField& e1) { return multiply(*this, e1); }
ScalarField VectorField::operator*(const VectorField& e2) { return dot(*this, e2); }

ScalarField exp( const ScalarField& v ) { return ScalarField(new ExpVolume(v)); }
MatrixField exp( const MatrixField& m ) { return MatrixField( new ExpMatrixVolume( m ) ); }

ScalarField dot(const VectorField& e1, const VectorField& e2) { return ScalarField(new DotVectorVolume(e1, e2)); }

ScalarField add( const ScalarField&  v1, const ScalarField& v2 ) { return ScalarField(new AddVolume(v1,v2));}
VectorField add( const VectorField&  v1, const VectorField& v2 ) { return VectorField(new AddVectorVolume(v1,v2)); }
ColorField  add( const ColorField&  v1, const ColorField& v2 )   { return ColorField(new AddColor(v1,v2)); }
MatrixField add( const MatrixField&  v1, const MatrixField& v2 ) { return MatrixField( new AddMatrixVolume( v1, v2 )); }

VectorField subtract(const VectorField& v, const VectorField& u) { return VectorField(new SubtractVectorVolume(v, u)); }
VectorField multiply(const VectorField& v, const ScalarField& u) { return VectorField(new MultiplyVectorScalarVolume(v, u)); }
//VectorField cross(const VectorField& e1, const VectorField& e2) { return VectorField(new CrossProductVectorVolume(e1, e2)); }
VectorField divide(const VectorField& v, const ScalarField& u) { return VectorField(new DivideVectorScalarVolume(v, u)); }
VectorField multiply(const ScalarField& u, const VectorField& v) { return VectorField(new MultiplyVectorScalarVolume(v, u)); }
VectorField ScalarField::operator*(const VectorField& e2) { return multiply(*this, e2); }

ScalarField multiply(const ScalarField& v, const ScalarField& u) { return ScalarField(new MultiplyVolume(v, u)); }
ScalarField Sphere( const Vector& cen, const float rad ) { return ScalarField( new SphereVolume(cen, rad) ); }

VectorField negate(const VectorField& v) { return VectorField(new NegateVectorVolume(v)); }
VectorField VectorField::operator-() { return negate(*this); }
//VectorField negate( const VectorField& v );

ScalarField ScalarField::operator*(const ScalarField& e2) { return multiply(*this, e2); }

}
