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

Vec3 Camera::getMouseVector(int x, int y){
	// we get width and height of current screen
	float width = ofGetWidth();
	float height = ofGetHeight();
	
	// we transform the screen size into a coordinate plane
	float mx = (2.0f * x) / width - 1.0f;
	float my = 1.0f - (2.0f * y) / height;
	
	Vec3 mouse_vec(mx, my, 0.0f);
	float mouse_mag = mouse_vec.magnitude();
	
	// calculate Z coordinate with pitagoras
	if (mouse_mag <= 1.0f) {
		mouse_vec.z = sqrt(1.0f - mouse_mag); // point is inside
	}
	else {
		mouse_vec = vec3_normal(mouse_vec); // point is outside, we project it
	}
	
	return mouse_vec;
}

void Camera::mouseDragged(int x, int y){
	// obtain current vector:
	current_vec = getMouseVector(x, y);
	
	// get rotation axis
	Vec3 axis = vec3_crossproduct(start_vec, current_vec);
	
	// get angle
	float dot = vec3_dotproduct(start_vec, current_vec);
	if (dot > 1.0f) dot = 1.0f;
	float angle = acos(dot);
	
	// temporal rotation matrix
	Mat4 temp_mat = mat4_rotationAxis(angle, axis);
	
	// accumulate rotation
	rotationMatrix = mat4_product(temp_mat, rotationMatrix);
	
	// update start vector
	start_vec = current_vec;
}

