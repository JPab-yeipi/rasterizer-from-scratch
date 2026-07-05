#include "mesh.h"
#include "ofMain.h"
#include <fstream>
#include <sstream>

bool Mesh::load_OBJ(std::string path){
	// We ensure that the mesh is empty.
	vertices.clear();
	faces.clear();
	
	std::ifstream file(ofToDataPath(path));
	
	if (!file.is_open()) {
		ofLogError("Mesh") << "Error: The file could not be opened: " << path;
		return false;
	}
	
	std::string line; // current line
	while (std::getline(file, line)) {
		std::stringstream ss(line);
		std::string prefix;
		ss >> prefix;
		
		// classify line by vector or index
		if (prefix == "v"){
			Vec3 vec;
			ss >> vec.x >> vec.y >> vec.z;
			vertices.push_back(Vec3(vec));
		}
		else if (prefix == "f"){
			Face f;
			unsigned int i1, i2, i3;
			ss >> i1 >> i2 >> i3;
			
			f.v1 = i1 - 1;
			f.v2 = i2 - 1;
			f.v3 = i3 - 1;
			
			faces.push_back(f);
		}
	}
	
	file.close();
	
	ofLogNotice("Mesh") << "Model successfully loaded: "
						<< vertices.size() << " vertices and " << faces.size() << " faces";
	
	return true;
}

#include <iostream>
