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
	std::vector<Vec3> vertices; // Geometry
	std::vector<Face> faces; // Topology (Indexed mesh)
	
	bool load_OBJ(std::string path); // path to .obj file
};

#endif // !MESH_H
