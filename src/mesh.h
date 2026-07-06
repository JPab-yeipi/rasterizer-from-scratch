#ifndef MESH_H
#define MESH_H

#pragma once

#include "ofMain.h"
#include "3Dmath.h"
#include <vector>
#include <string>

// estructura de malla indexada

// arreglo de vertices(vectores)
// arreglo de caras/faces (indices)

// leer archivo .obj
// lector manual (paser) que lea archivo linea por linea
// si la linea empieza por "v" --> guardarlo en arreglo de vertices
// si la linea empieza por "f" --> guardarlo en arreglo de indices, restarle 1 por que las caras empiezan en 1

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
	
	// constructor
	Mesh(std::string p): path(p){
		if (!load_OBJ()) {
			throw std::runtime_error(path + " was not added to scene"); // theres no construction of mesh
		}
		ofLogNotice("Mesh") << "Obj file uploaded to scene: " << path;
		computeNormals();
	}
	
private:
	bool load_OBJ();
	void computeNormals();
};

#endif // !MESH_H
