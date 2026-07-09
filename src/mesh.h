#ifndef MESH_H
#define MESH_H

#pragma once

#include "ofMain.h"
#include "3Dmath.h"
#include <vector>
#include <string>

class Camera;

struct Face {
	unsigned int v1, v2, v3;
};

class Mesh {
public:
	std::string path; // path to .obj file
	
	std::vector<Vec3> vertices;
	std::vector<Face> faces;
	std::vector<Vec3> normals;
	
	// find limits of object for bounding box
	Vec3 p_min;
	Vec3 p_max;
	
	// center an radius of object
	Vec3 center;
	double radius;
	
	// transform vertices from 3d to 2d (screen coordinates)
	std::vector<Vec3> screen_vertices; 		// vertices in x and y for screen representation
	std::vector<Vec3> transformed_normals;  // for ilumination
	
	// rainbow mode
	std::vector<ofColor> rainbowColors;
	
	Mat4 modelMatrix;
	Vec3 start_vec;
	Vec3 current_vec;
	
	// constructor
	Mesh(std::string p): path(p){
		modelMatrix = Mat4();
		
		if (!load_OBJ()) {
			throw std::runtime_error(path + " was not added to scene"); // theres no construction of mesh
		}
		ofLogNotice("Mesh") << "Obj file uploaded to scene: " << path;
		computeNormals();
		computeRainbowColors();
	}
	
	void transformToScreen(const Camera& act_cam, float time = 0.0f, bool isWavy = false);
	
	void mouseDragged(int x, int y);
	Vec3 getMouseVector(int x, int y);
	inline void mousePressed(int x, int y){
		start_vec = getMouseVector(x, y);
	}
	
	void drawZline(ofPixels& pixels, std::vector<double>& z_buffer, int width, Vec3 p0, Vec3 p1);
	
	// rasterization
	void rasterize(ofImage& c_buffer, std::vector<double>& z_buffer, ofImage& normal_buffer, ofImage& rainbow_buffer,
				   Vec3 light_pos, bool l_mode, bool effects, bool e_mode);
	
private:
	bool load_OBJ();
	void computeNormals();
	
	void computeRainbowColors();
	
	inline double lineFunction(double x, double y, const Vec3& pi, const Vec3& pj) {
		// divides 2d plane in 2 parts, if == 0 -> we are over the line, otherwhise, we are inside or outside the triangle
		return (pi.y - pj.y) * x + (pj.x - pi.x) * y + pi.x * pj.y - pj.x * pi.y;
	}
};

#endif // !MESH_H
