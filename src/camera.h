#ifndef CAMERA_H
#define CAMERA_H

#pragma once

#include "ofMain.h"
#include "3Dmath.h"
#include "mesh.h"

class Camera{
public:
	float fov;
	float distance;
	float nearPlane, farPlane;
	
	Vec3 eye;
	Vec3 target; // center of the object of interest
	Vec3 up;
	
	// Transformations
	Mat4 viewMatrix; // transform world to camera space
	Mat4 projectionMatrix; // apply perspective and frustum
	Mat4 viewportMatrix; // scale to pixels in screen
	
	// Arcball controls
	Vec3 start_vec; // start on click point
	Vec3 current_vec; // actual position
	Mat4 rotationMatrix; // accumulated rotation
	
	// constructor:
	Camera(float cam_fov, const Mesh& object): fov(cam_fov){
		float fov_rad = ofDegToRad(fov);
		distance = object.radius/sin(fov_rad/2.0);
		
		target = object.center;
		up = Vec3(0, 1, 0);
		eye = vec3_sum(target, Vec3(0, 0, distance));
		
		nearPlane = distance - object.radius * 1.1f;
		if (nearPlane < 0.1f) nearPlane = 0.1f;
		
		farPlane = distance + object.radius * 1.1f;
	}
	
	void updateViewMatrix();
	void updateProjectionMatrix(float aspect);
	void updateViewportMatrix(float width, float height);
	
	// interact with openframeworks
	void mouseDragged(int x, int y);
	Vec3 getMouseVector(int x, int y); // map 3D Arcball to 2D
	
	inline void mousePressed(int x, int y){
		start_vec = getMouseVector(x, y);
	}
};

#endif // !CAMERA_H
