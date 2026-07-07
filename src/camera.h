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
	
	// empty constructor:
	Camera(){}
	
	// independent constructor for multiple objects in scene
	Camera(float cam_fov, Vec3 pos): fov(cam_fov){
		eye = pos;
		target = Vec3(0, 0, 0);
		up = Vec3(0, 1, 0);
		
		// distance between camera and center
		distance = vec3_subtraction(eye, target).magnitude();
		
		nearPlane = 0.1f;
		farPlane = distance * 10.0f; // secure far plane
		
		//initialize rotationMatrix as an identity matrix
		rotationMatrix = Mat4();
	}
	
	void updateViewMatrix();
	void updateProjectionMatrix(float aspect);
	void updateViewportMatrix(float width, float height);
	
	
	// borrar? -----------------------------------------------
	// interact with openframeworks
	void mouseDragged(int x, int y);
	Vec3 getMouseVector(int x, int y); // map 3D Arcball to 2D
	
	inline void mousePressed(int x, int y){
		start_vec = getMouseVector(x, y);
	}
	// -------------------------------------------------------
};

#endif // !CAMERA_H
