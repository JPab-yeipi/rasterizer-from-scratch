#ifndef CAMERA_H
#define CAMERA_H

#pragma once

#include "ofMain.h"
#include "3Dmath.h"

class Camera{
public:
	float fov;
	float distance;
	float nearPlane, farPlane;
	
	Vec3 eye;
	Vec3 target = Vec3(0, 0, 0);
	Vec3 up = Vec3(0, 1, 0);
	
	// Transformations
	Mat4 viewMatrix; 		// transform world to camera space
	Mat4 projectionMatrix; 	// apply perspective and frustum
	Mat4 viewportMatrix; 	// transform to pixels in screen
	
	// empty constructor:
	Camera(){}
	
	// constructor with parameters
	Camera(float cam_fov, float obj_distance): fov(cam_fov), distance(obj_distance){
		eye = Vec3(0.0f, 0.0f, distance * 0.9f);
		
		nearPlane = 0.1f; 				// 0.1 starting at eye position
		farPlane = distance * 3.0f; 	// secure far plane until update
	}
	
	void updateViewMatrix();
	void updateProjectionMatrix(float aspect);
	void updateViewportMatrix(float width, float height);
};

#endif // !CAMERA_H
