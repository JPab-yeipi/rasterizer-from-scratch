#ifndef MATH3D_H
#define MATH3D_H

#pragma once

#include "ofMain.h"
#include <vector>
#include <cmath>

// 3D Vector --------------------------------------------------------------------------------
struct Vec3 {
public:
	// parameters:
	double x, y, z;
	
	// constructor:
	inline Vec3(double nx = 0, double ny = 0, double nz = 0): x(nx), y(ny), z(nz){}
	
	// for iteration (read values):
	const double& operator[](int index) const{
		if(index == 0) return x;
		if(index == 1) return y;
		return z;
	}
	
	// for iteration (edit values):
	inline double& operator[](int index) {
		if(index == 0) return x;
		if(index == 1) return y;
		return z;
	}
	
	// magnitude:
	inline double magnitude(){
		return sqrt(x*x + y*y + z*z);
	}
	
	inline friend std::ostream& operator<<(std::ostream& os, const Vec3& v){
		os << "[" << v.x << ", " << v.y << ", " << v.z << "]";
		return os;
	}
};

// get the normal of a 3d vector
inline Vec3 vec3_normal(const Vec3& v){
	double m = sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
	return Vec3(v.x/m, v.y/m, v.z/m);
}

// get a new vector with the sum of 2 vectors
inline Vec3 vec3_sum(const Vec3& a, const Vec3& b){
	return Vec3(a.x+b.x, a.y+b.y, a.z+b.z);
}

// get origin --> destination vector with a substraction: d = destiny, o = origin
inline Vec3 vec3_subtraction(const Vec3& d, const Vec3& o){
	return Vec3(d.x-o.x, d.y-o.y, d.z-o.z);
}

// product of a vector and a scalar
inline Vec3 vec3_product(const Vec3& a, double k){
	return Vec3(k*a.x, k*a.y, k*a.z);
}

// returns the result of the dot product between 2 vectors
inline double vec3_dotproduct(const Vec3& a, const Vec3& b){
	return (a.x*b.x)+(a.y*b.y)+(a.z*b.z);
}

// returns the result vector of the cross product of 2 vectors
inline Vec3 vec3_crossproduct(const Vec3& a, const Vec3& b){
	return Vec3((a.y*b.z) - (a.z*b.y), (a.z*b.x) - (a.x*b.z), (a.x*b.y) - (a.y*b.x));
}

// 4D Vector --------------------------------------------------------------------------------
struct Vec4 {
public:
	// parameters:
	double x, y, z, w; // w = 0 for direction, w = 1 for transformations
	
	// constructor:
	inline Vec4(double nx = 0, double ny = 0, double nz = 0, double nw = 0): x(nx), y(ny), z(nz), w(nw){}
	
	// for iteration:
	const double& operator[](int index) const{
		if(index == 0) return x;
		if(index == 1) return y;
		if(index == 2) return z;
		return w;
	}
	
	// magnitude:
	inline double magnitude(){
		return sqrt(x*x + y*y + z*z + w*w);
	}
};

// 4x4 Matrix -------------------------------------------------------------------------------
struct Mat4 {
	// 4x4 static array
	double m[4][4];
	
	// constructor, the matrix starts as a identity matrix
	inline Mat4(){
		for(int i = 0; i < 4; i++){
			for(int j = 0; j < 4; j++){
				if(i == j){
					m[i][j] = 1.0;
				}
				else {
					m[i][j] = 0.0;
				}
			}
		}
	}
	
	// constructor with parameters
	inline Mat4(double m00, double m01, double m02, double m03,
					double m10, double m11, double m12, double m13,
					double m20, double m21, double m22, double m23,
					double m30, double m31, double m32, double m33){
		
		m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
		m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
		m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
		m[3][0] = m30; m[3][1] = m31; m[3][2] = m32; m[3][3] = m33;
	}
	
	// read values
	inline const double* operator[](int i) const {
		return m[i];
	}

	// edit values
	inline double* operator[](int i) {
		return m[i];
	}
};

Vec4 mat4_vec4_product(const Mat4& mat, const Vec4& vec);
Mat4 mat4_transpose(const Mat4& mat);
Mat4 mat4_product(const Mat4& A, const Mat4& B);
double mat3_det(double a, double b, double c, double d, double e, double f, double g, double h, double i);
double mat4_determinant(const Mat4& mat);
Mat4 mat4_inverse(const Mat4& mat);

// Transformations -------------------------------------------------------------------------------

Mat4 mat4_translation(double tx, double ty, double tz);
Mat4 mat4_scale(double sx, double sy, double sz);
Mat4 mat4_rotationX(double angleX);
Mat4 mat4_rotationY(double angleY);
Mat4 mat4_rotationZ(double angleZ);
Mat4 mat4_rotationAxis(double angle, Vec3 axis);

#endif // !MATH3D_H
