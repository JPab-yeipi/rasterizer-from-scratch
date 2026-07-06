#include "camera.h"
#include "mesh.h"
#include "ofMain.h"
#include <fstream>
#include <sstream>
#include <iostream>

// transforms world points into the camera space ---> M_cam
void Camera::updateViewMatrix(){
	Vec3 gaze = vec3_subtraction(target, eye);
	
	// orthogonal basis
	Vec3 w = vec3_normal(vec3_product(gaze, -1.0f)); // w = -g
	Vec3 u = vec3_normal(vec3_crossproduct(up, w));
	Vec3 v = vec3_normal(vec3_crossproduct(w, u));
	
	viewMatrix = Mat4(u.x, u.y, u.z, -vec3_dotproduct(u, eye),
					  v.x, v.y, v.z, -vec3_dotproduct(v, eye),
					  w.x, w.y, w.z, -vec3_dotproduct(w, eye),
					  0.0f, 0.0f, 0.0f, 1.0f);
}

// creates perspective effect for objects ---> M_per
void Camera::updateProjectionMatrix(float aspect){
	float fov_rad = ofDegToRad(fov);
	
	// limits of frustum in nearPlane
	float t = tan(fov_rad / 2.0f) * abs(nearPlane);
	float r = t * aspect;
	
	float n = nearPlane;
	float f = farPlane;
	
	projectionMatrix = Mat4(n/r,  0.0f, 0.0f, 0.0f,
							0.0f, n/t,  0.0f, 0.0f,
							0.0f, 0.0f, (f+n)/(n-f), (2.0f*f*n)/(f-n),
							0.0f, 0.0f, 1.0f, 0.0f);
}

// turns coordinates into window pixels ---> M_vp
void Camera::updateViewportMatrix(float width, float height){
	float nx = width;
	float ny = height;
	
	viewportMatrix = Mat4(nx/2.0f, 0.0f, 0.0f, (nx - 1.0f)/2.0f,
						  0.0f, ny/2.0f, 0.0f, (ny - 1.0f)/2.0f,
						  0.0f, 0.0f, 1.0f, 0.0f,
						  0.0f, 0.0f, 0.0f, 1.0f);
}

// process to transform every vertex of the object to screen:
// screen_point = M_vp X M_per X M_cam X Edge
