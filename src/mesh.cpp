#include "mesh.h"
#include "ofMain.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool Mesh::load_OBJ(){
	// We ensure that the mesh is empty.
	vertices.clear();
	faces.clear();
	
	std::ifstream file(ofToDataPath(path));
	
	if (!file.is_open()) {
		ofLogError("Mesh") << "Error: The file could not be opened: " << path;
		return false;
	}
	
	int v_size = 0;
	
	std::string line;
	while (std::getline(file, line)) {
		std::stringstream ss(line);
		std::string prefix;
		ss >> prefix;
		
		// classify line by vector or index
		if (prefix == "v"){
			Vec3 vec;
			ss >> vec.x >> vec.y >> vec.z;
			
			vertices.push_back(std::move(vec));
			
			if (v_size == 0){
				p_min = vec;
				p_max = vec;
			}
			else {
				for (int i = 0; i < 3; i++){
					if (vec[i] < p_min[i]){
						p_min[i] = vec[i];
					}
					if (vec[i] > p_max[i]){
						p_max[i] = vec[i];
					}
				}
			}
			v_size++;
		}
		else if (prefix == "f"){
			Face f;
			std::string tokens[3];
			unsigned int indices[3];
				
			for (int i = 0; i < 3; i++) {
				ss >> tokens[i];
				std::stringstream ts(tokens[i]);
				ts >> indices[i];
			}
						
			f.v1 = indices[0] - 1;
			f.v2 = indices[1] - 1;
			f.v3 = indices[2] - 1;
						
			faces.push_back(f);
		}
	}
	
	file.close();
	
	// calculate center and radius of object
	center = vec3_product(vec3_sum(p_min, p_max), 0.5);
	radius = vec3_subtraction(p_max, p_min).magnitude()/2.0;
	
	ofLogNotice("Mesh") << "Model successfully loaded: "
						<< v_size << " vertices and " << faces.size() << " faces" << std::endl
						<< "Bounding box:  p_min = " << p_min << "  p_max = " << p_max << std::endl
						<< "center = " << center << "  radius = " << radius;
	
	return true;
}

void Mesh::computeNormals(){
	normals.assign(vertices.size(), Vec3(0, 0, 0));
	
	for (const auto& face : faces){
		// vertices foarming a triangle
		Vec3 v0 = vertices[face.v1];
		Vec3 v1 = vertices[face.v2];
		Vec3 v2 = vertices[face.v3];
		
		// calculate edge vectors
		Vec3 e1 = vec3_subtraction(v1, v0);
		Vec3 e2 = vec3_subtraction(v2, v0);
		
		// face normal is the cross product of edges
		Vec3 face_normal = vec3_normal(vec3_crossproduct(e1, e2));
		
		// sum face_normal to the vertices normals
		normals[face.v1] = vec3_sum(normals[face.v1], face_normal);
		normals[face.v2] = vec3_sum(normals[face.v2], face_normal);
		normals[face.v3] = vec3_sum(normals[face.v3], face_normal);
	}
	
	// normalize each vector to obtain the average
	for (size_t i = 0; i < normals.size(); ++i){
		normals[i] = vec3_normal(normals[i]);
	}
	
	ofLogNotice("Mesh") << "Normals successfully calculated";
}
