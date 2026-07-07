#ifndef MESH_H
#define MESH_H

#pragma once

#include "ofMain.h"
#include "3Dmath.h"
#include "camera.h"
#include <vector>
#include <string>

struct Face {
	unsigned int v1, v2, v3;
};

class Mesh {
public:
	std::string path; // path to .obj file
	
	std::vector<Vec3> vertices; // Geometry
	std::vector<Face> faces; // Index
	std::vector<Vec3> normals;
	
	// find limits of object for bounding box
	Vec3 p_min;
	Vec3 p_max;
	
	// center an radius of object
	Vec3 center;
	double radius;
	
	// transform vertices from 3d to 2d (screen coordinates)
	std::vector<Vec3> screen_vertices; // vertices in x and y for screen representation
	std::vector<Vec3> transformed_normals; // for ilumination
	
	// constructor
	Mesh(std::string p): path(p){
		if (!load_OBJ()) {
			throw std::runtime_error(path + " was not added to scene"); // theres no construction of mesh
		}
		ofLogNotice("Mesh") << "Obj file uploaded to scene: " << path;
		computeNormals();
	}
	
	void transformToScreen(const Camera& act_cam);
	
private:
	bool load_OBJ();
	void computeNormals();
};

#endif // !MESH_H
