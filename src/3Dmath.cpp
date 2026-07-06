#include "3Dmath.h"
#include <iostream>

// 4x4 Matrix -------------------------------------------------------------------------------

// get a product vec4 of a matrix and a vec4
Vec4 mat4_vec4_product(const Mat4& mat, const Vec4& vec){
	Vec4 res;
	
	res.x = (mat[0][0]*vec.x) + (mat[0][1]*vec.y) + (mat[0][2]*vec.z) + (mat[0][3]*vec.w);
	res.y = (mat[1][0]*vec.x) + (mat[1][1]*vec.y) + (mat[1][2]*vec.z) + (mat[1][3]*vec.w);
	res.z = (mat[2][0]*vec.x) + (mat[2][1]*vec.y) + (mat[2][2]*vec.z) + (mat[2][3]*vec.w);
	res.w = (mat[3][0]*vec.x) + (mat[3][1]*vec.y) + (mat[3][2]*vec.z) + (mat[3][3]*vec.w);
	
	return res;
}

// get the transpose of a 4x4 matrix
Mat4 mat4_transpose(const Mat4& mat) {
	Mat4 res;
	
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			res[i][j] = mat[j][i];
		}
	}
	
	return res;
}

// get the product between 2 4x4 matrix
Mat4 mat4_product(const Mat4& A, const Mat4& B) {
	Mat4 res;
	
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			res[i][j] = 0;
			for (int k = 0; k < 4; k++) {
				res[i][j] += A[i][k] * B[k][j];
			}
		}
	}
	
	return res;
}

// get the determinant of a 3x3 matrix
double mat3_det(double a, double b, double c,
					   double d, double e, double f,
					   double g, double h, double i) {
	
	return (a*(e*i - h*f)) - (b*(d*i - g*f)) + (c*(d*h - g*e));
}

// get the determinant of a 4x4 matrix with cofactors
double mat4_determinant(const Mat4& mat) {
	
	// get cofactors
	double c00 = mat3_det(mat[1][1], mat[1][2], mat[1][3],
						  mat[2][1], mat[2][2], mat[2][3],
						  mat[3][1], mat[3][2], mat[3][3]);

	double c01 = mat3_det(mat[1][0], mat[1][2], mat[1][3],
						  mat[2][0], mat[2][2], mat[2][3],
						  mat[3][0], mat[3][2], mat[3][3]);
	
	double c02 = mat3_det(mat[1][0], mat[1][1], mat[1][3],
						  mat[2][0], mat[2][1], mat[2][3],
						  mat[3][0], mat[3][1], mat[3][3]);
	
	double c03 = mat3_det(mat[1][0], mat[1][1], mat[1][2],
						  mat[2][0], mat[2][1], mat[2][2],
						  mat[3][0], mat[3][1], mat[3][2]);
	
	// get determinant with cofactors
	return (mat[0][0]*c00) - (mat[0][1]*c01) + (mat[0][2]*c02) - (mat[0][3]*c03);
}

// get the inverse of a 4x4 matrix
Mat4 mat4_inverse(const Mat4& mat){
	double det = mat4_determinant(mat);
	
	// if the determinant is 0, it doesnt have inverse
	if(abs(det) < 1e-9){
		return Mat4();
	}
	
	// make the cofactor matrix
	Mat4 co_mat;
	
	// 0
	co_mat[0][0] = mat3_det(mat[1][1], mat[1][2], mat[1][3],
							mat[2][1], mat[2][2], mat[2][3],
							mat[3][1], mat[3][2], mat[3][3]);
	
	co_mat[0][1] = (mat3_det(mat[1][0], mat[1][2], mat[1][3],
							 mat[2][0], mat[2][2], mat[2][3],
							 mat[3][0], mat[3][2], mat[3][3]))*(-1.0);
	
	co_mat[0][2] = mat3_det(mat[1][0], mat[1][1], mat[1][3],
							mat[2][0], mat[2][1], mat[2][3],
							mat[3][0], mat[3][1], mat[3][3]);
	
	co_mat[0][3] = (mat3_det(mat[1][0], mat[1][1], mat[1][2],
							 mat[2][0], mat[2][1], mat[2][2],
							 mat[3][0], mat[3][1], mat[3][2]))*(-1.0);
	
	// 1
	co_mat[1][0] = (mat3_det(mat[0][1], mat[0][2], mat[0][3],
							mat[2][1], mat[2][2], mat[2][3],
							mat[3][1], mat[3][2], mat[3][3]))*(-1.0);;
	
	co_mat[1][1] = mat3_det(mat[0][0], mat[0][2], mat[0][3],
							mat[2][0], mat[2][2], mat[2][3],
							mat[3][0], mat[3][2], mat[3][3]);
	
	co_mat[1][2] = (mat3_det(mat[0][0], mat[0][1], mat[0][3],
							 mat[2][0], mat[2][1], mat[2][3],
							 mat[3][0], mat[3][1], mat[3][3]))*(-1.0);
	
	co_mat[1][3] = mat3_det(mat[0][0], mat[0][1], mat[0][2],
							mat[2][0], mat[2][1], mat[2][2],
							mat[3][0], mat[3][1], mat[3][2]);
	
	// 2
	co_mat[2][0] = mat3_det(mat[0][1], mat[0][2], mat[0][3],
							mat[1][1], mat[1][2], mat[1][3],
							mat[3][1], mat[3][2], mat[3][3]);
	
	co_mat[2][1] = (mat3_det(mat[0][0], mat[0][2], mat[0][3],
							 mat[1][0], mat[1][2], mat[1][3],
							 mat[3][0], mat[3][2], mat[3][3]))*(-1.0);
	
	co_mat[2][2] = mat3_det(mat[0][0], mat[0][1], mat[0][3],
							mat[1][0], mat[1][1], mat[1][3],
							mat[3][0], mat[3][1], mat[3][3]);
	
	co_mat[2][3] = (mat3_det(mat[0][0], mat[0][1], mat[0][2],
							 mat[1][0], mat[1][1], mat[1][2],
							 mat[3][0], mat[3][1], mat[3][2]))*(-1.0);
	
	// 3
	co_mat[3][0] = (mat3_det(mat[0][1], mat[0][2], mat[0][3],
							 mat[1][1], mat[1][2], mat[1][3],
							 mat[2][1], mat[2][2], mat[2][3]))*(-1.0);
	
	co_mat[3][1] = mat3_det(mat[0][0], mat[0][2], mat[0][3],
							mat[1][0], mat[1][2], mat[1][3],
							mat[2][0], mat[2][2], mat[2][3]);
	
	co_mat[3][2] = (mat3_det(mat[0][0], mat[0][1], mat[0][3],
							 mat[1][0], mat[1][1], mat[1][3],
							 mat[2][0], mat[2][1], mat[2][3]))*(-1.0);
	
	co_mat[3][3] = mat3_det(mat[0][0], mat[0][1], mat[0][2],
							mat[1][0], mat[1][1], mat[1][2],
							mat[2][0], mat[2][1], mat[2][2]);
	
	// get the adjunt matrix ---> Transpose(co_mat)
	Mat4 adj_mat = mat4_transpose(co_mat);
	
	// inv_A = 1/|A| * adj(A);
	Mat4 inv;
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			inv[i][j] = (1.0/det) * adj_mat[i][j];
		}
	}
	
	return inv;
}

// Transformations -------------------------------------------------------------------------------

Mat4 mat4_translation(double tx, double ty, double tz) {
	Mat4 mat; // starts as an identity matrix
	
	// apply translation
	mat[0][3] = tx;
	mat[1][3] = ty;
	mat[2][3] = tz;
	
	return mat;
}

Mat4 mat4_scale(double sx, double sy, double sz) {
	Mat4 mat; // starts as identity matrix
	
	// apply scaling
	mat[0][0] = sx;
	mat[1][1] = sy;
	mat[2][2] = sz;
	mat[3][3] = 1.0;
	
	return mat;
}

// Rotation over x
Mat4 mat4_rotationX(double angleX) {
	double rad = ofDegToRad(angleX); // turn degrees to radians
	
	// starts as identity matrix
	Mat4 mat;
	
	// apply rotation on x
	mat[1][1] = cos(rad);
	mat[1][2] = -sin(rad);
	mat[2][1] = sin(rad);
	mat[2][2] = cos(rad);
	
	return mat;
}

// Rotation over y
Mat4 mat4_rotationY(double angleY) {
	double rad = ofDegToRad(angleY); // turn degrees to radians
	
	// starts as identity matrix
	Mat4 mat;
	
	// apply rotation on y
	mat[0][0] = cos(rad);
	mat[0][2] = sin(rad);
	mat[2][0] = -sin(rad);
	mat[2][2] = cos(rad);
	
	return mat;
}

// Rotation over z
Mat4 mat4_rotationZ(double angleZ) {
	double rad = ofDegToRad(angleZ); // turn degrees to radians
	
	// starts as identity matrix
	Mat4 mat;
	
	// apply rotation on z
	mat[0][0] = cos(rad);
	mat[0][1] = -sin(rad);
	mat[1][0] = sin(rad);
	mat[1][1] = cos(rad);
	
	return mat;
}

Mat4 mat4_rotationAxis(double angle, Vec3 axis){
	Vec3 n = vec3_normal(axis);
	float angle_rad = ofDegToRad(angle);
	
	float c = cos(angle_rad);
	float s = sin(angle_rad);
	float t = 1.0f - c;
	
	return Mat4(t * (n.x * n.x) + c,       t * (n.x * n.y) - s * n.z, t * (n.x * n.z) + s * n.y, 0.0,
				t * (n.x * n.y) + s * n.z, t * (n.y * n.y) + c,       t * (n.y * n.z) - s * n.x, 0.0,
				t * (n.x * n.z) - s * n.y, t * (n.y * n.z) + s * n.x, t * (n.z * n.z) + c,       0.0,
				0.0,                       0.0,                       0.0,                       1.0);
}
