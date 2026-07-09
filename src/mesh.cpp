#include "mesh.h"
#include "ofMain.h"
#include "camera.h"
#include <cmath>
#include <fstream>
#include <sstream>
#include <iostream>

bool Mesh::load_OBJ(){
	// We ensure that the mesh is empty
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
		
		// classify line by vector or face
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
			std::string tokens[3]; // "n/n/n"
			unsigned int indices[3];
				
			for (int i = 0; i < 3; i++) {
				ss >> tokens[i];
				std::stringstream ts(tokens[i]);
				ts >> indices[i]; // indices[i] = n
			}
						
			f.v1 = indices[0] - 1;
			f.v2 = indices[1] - 1;
			f.v3 = indices[2] - 1;
						
			faces.push_back(f);
		}
	}
	
	file.close();
	
	// calculate center and radius of object
	center = vec3_product(vec3_sum(p_min, p_max), 0.5f);
	radius = vec3_subtraction(p_max, p_min).magnitude()/2.0f;
	
	ofLogNotice("Mesh") << "Model successfully loaded: "
						<< v_size << " vertices and " << faces.size() << " faces" << std::endl
						<< "Bounding box:  p_min = " << p_min << "  p_max = " << p_max << std::endl
						<< "center = " << center << "  radius = " << radius;
	
	// center object to the world center = (0, 0, 0)
	for (auto& v : vertices) {
		v.x -= center.x;
		v.y -= center.y;
		v.z -= center.z;
	}
	
	p_min.x -= center.x;
	p_min.y -= center.y;
	p_min.z -= center.z;

	p_max.x -= center.x;
	p_max.y -= center.y;
	p_max.z -= center.z;
		
	center = Vec3(0.0, 0.0, 0.0);
	
	return true;
}

void Mesh::computeNormals(){
	normals.assign(vertices.size(), Vec3(0, 0, 0));
	
	for (const auto& face : faces){
		// vertices foarming a triangle
		Vec3 v1 = vertices[face.v1];
		Vec3 v2 = vertices[face.v2];
		Vec3 v3 = vertices[face.v3];
		
		// calculate edge vectors
		Vec3 e1 = vec3_subtraction(v2, v1);
		Vec3 e2 = vec3_subtraction(v3, v1);
		
		// face normal is the cross product of edges
		Vec3 face_normal = vec3_normal(vec3_crossproduct(e1, e2));
		
		// sum face_normal to the vertices normals
		normals[face.v1] = vec3_sum(normals[face.v1], face_normal);
		normals[face.v2] = vec3_sum(normals[face.v2], face_normal);
		normals[face.v3] = vec3_sum(normals[face.v3], face_normal);
	}
	
	// normalize each vector to obtain the average of all normals affecting it
	for (size_t i = 0; i < normals.size(); ++i){
		normals[i] = vec3_normal(normals[i]);
	}
	
	ofLogNotice("Mesh") << "Normals successfully calculated";
}

// auxiliar function to get rainbow colors
void Mesh::computeRainbowColors(){
	// Rainbow Mode
	rainbowColors.resize(vertices.size());
	
	for (size_t i = 0; i < vertices.size(); ++i){
		float t = (vertices[i].y - p_min.y) / (p_max.y - p_min.y);
		rainbowColors[i] = ofColor::fromHsb(t * 255, 255, 255);
	}
	
	/*
	// Marmol texture
	rainbowColors.resize(vertices.size());
	
	float frequency = 8.0f / radius;
	float turbulence = 4.0f;
	
	for (size_t i = 0; i < vertices.size(); ++i){
		Vec3 p = vertices[i];
		
		float noise = ofNoise(p.x * frequency, p.y * frequency, p.z * frequency);
		float marble = sin((p.x + p.y + p.z) * frequency + noise * turbulence);
		
		float t = (marble + 1.0f) * 0.5f;
		unsigned char shade = 100 + t * 155;
		
		rainbowColors[i] = ofColor(shade, shade, shade);
	}
	*/
}

// iterate through each vertex and apply the camera transformation
void Mesh::transformToScreen(const Camera& act_cam, float time, bool isWavy){
	// We ensure that our vectors are empty
	screen_vertices.clear();
	transformed_normals.clear();
	
	// apply transformation to every vertex and save it
	for (size_t i = 0; i < vertices.size(); ++i){
		Vec3 vPos = vertices[i];
		
		// Wavy effect (Procedural Displacement)
		if (isWavy) {
			// use object radius so bigger objects can have the same effect
			float amplitude = 0.02f * radius; // how high the wave is
			float frequency = 2.0f; // how fast the wave moves
			float wave_scale = 5.0f / radius;
			
			// Use the original position so the wave "travels" through the object
			double offset = std::sin(vPos.y * wave_scale + time * frequency) * amplitude;
					
			// Displace the vertex along its original normal
			vPos.x += normals[i].x * offset;
			vPos.y += normals[i].y * offset;
			vPos.z += normals[i].z * offset;
		}
		
		Vec4 v(vPos.x, vPos.y, vPos.z, 1.0f);
				
		// apply camera transformations
		Vec4 vClip = mat4_vec4_product(mat4_product(act_cam.projectionMatrix,
													mat4_product(act_cam.viewMatrix, modelMatrix)), v);
		
		// apply perspective to the vertex homogenizing the vector
		Vec3 vNDC(vClip.x / vClip.w, vClip.y / vClip.w, vClip.z / vClip.w);
		
		// apply viewportMatrix to get final vector in screen
		Vec4 vFinal = mat4_vec4_product(act_cam.viewportMatrix, Vec4(vNDC.x, vNDC.y, vNDC.z, 1.0f));
		
		screen_vertices.push_back(Vec3(vFinal.x, vFinal.y, vFinal.z));
		
		Vec4 n_vec4 = mat4_vec4_product(modelMatrix, Vec4(normals[i].x, normals[i].y, normals[i].z, 0.0f));
		Vec3 n = vec3_normal(Vec3(n_vec4.x, n_vec4.y, n_vec4.z));
		transformed_normals.push_back(n);
	}
}

// get point where we click with the mouse
Vec3 Mesh::getMouseVector(int x, int y){
	// get height and width
	float width = ofGetWidth();
	float height = ofGetHeight();
	
	// transform width and height into x and y coordinates
	float mx = (2.0f * x) / width - 1.0f;
	float my = 1.0f - (2.0f * y) / height;
	
	Vec3 mouse_vec(mx, my, 0.0f);
	float mouse_mag = mouse_vec.magnitude();
	
	if (mouse_mag <= 1.0f) {
		mouse_vec.z = sqrt(1.0f - mouse_mag);
	} else {
		mouse_vec = vec3_normal(mouse_vec);
	}
	
	return mouse_vec;
}

void Mesh::mouseDragged(int x, int y){
	current_vec = getMouseVector(x, y);
	Vec3 axis = vec3_crossproduct(start_vec, current_vec);
	
	if (axis.magnitude() < 0.0001f) {
		return;
	}
	
	float dot = vec3_dotproduct(start_vec, current_vec);
	if (dot > 1.0f) dot = 1.0f;
	if (dot < -1.0f) dot = -1.0f;
	
	float sensitivity = 0.3f; // slower object rotation
	float angle = ofRadToDeg(acos(dot)) * sensitivity;
	
	Mat4 temp_mat = mat4_rotationAxis(angle, axis);
	modelMatrix = mat4_product(temp_mat, modelMatrix);
	
	start_vec = current_vec;
}

// auxiliar function for drawing a line with Bresenham between pixels with z-test
void Mesh::drawZline(ofPixels& pixels, std::vector<double>& z_buffer, int width, Vec3 p0, Vec3 p1){
	int x0 = (int)p0.x, y0 = (int)p0.y;
	int x1 = (int)p1.x, y1 = (int)p1.y;

	int dx = abs(x1 - x0);
	int sx;
	if (x0 < x1) {
		sx = 1;
	} else {
		sx = -1;
	}

	int dy = -abs(y1 - y0);
	int sy;
	if (y0 < y1) {
		sy = 1;
	} else {
		sy = -1;
	}

	int err = dx + dy;
	int e2;

	int steps = std::max(dx, abs(dy));
	if (steps == 0) return;

	for (int i = 0; i <= steps; i++) {
		if (x0 >= 0 and x0 < width and y0 >= 0 and y0 < (int)z_buffer.size()/width) {
			// lineal interpolation from Z through all the line
			double t = (double)i / steps;
			double z_frag = (1.0 - t) * p0.z + t * p1.z;

			int index = y0 * width + x0;
			// only paint if its closer
			if (z_frag <= z_buffer[index]) {
				z_buffer[index] = z_frag;
				pixels.setColor(x0, y0, ofColor(255, 255, 255));
			}
		}
		if (x0 == x1 and y0 == y1) break;
		e2 = 2 * err;
		if (e2 >= dy) { err += dy; x0 += sx; }
		if (e2 <= dx) { err += dx; y0 += sy; }
	}
}

void Mesh::rasterize(ofImage& c_buffer, std::vector<double>& z_buffer, ofImage& normal_buffer, ofImage& rainbow_buffer,
					 Vec3 light_pos, bool l_mode, bool effects, bool e_mode){
	
	int width = c_buffer.getWidth();
	int height = c_buffer.getHeight();
	
	ofPixels& color_pixels = c_buffer.getPixels();
	ofPixels& normal_pixels = normal_buffer.getPixels();
	ofPixels& rainbow_pixels = rainbow_buffer.getPixels();
	
	if (effects and !e_mode){ // wireframe mode
		for (const auto& face : faces) {
			Vec3 v0 = screen_vertices[face.v1];
			Vec3 v1 = screen_vertices[face.v2];
			Vec3 v2 = screen_vertices[face.v3];
				
			// dont process back faces
			double edge_cross = (v1.x - v0.x) * (v2.y - v0.y) - (v1.y - v0.y) * (v2.x - v0.x);
			if (edge_cross <= 0) continue;

			// draw 3 edges with z-test
			drawZline(color_pixels, z_buffer, width, v0, v1);
			drawZline(color_pixels, z_buffer, width, v1, v2);
			drawZline(color_pixels, z_buffer, width, v2, v0);
		}
		return;
	}
	
	Vec3 view_direction(0, 0, 1); // camera looks to the object
	double ka = 0.2; // ambient coeficient
	double kd = 0.7; // diffuse coeficient
	double ks = 0.2; // specular coeficient
	int shininess = 32;
	
	for (const auto& face : faces){
		//obtain projection vertices
		Vec3 v0 = screen_vertices[face.v1];
		Vec3 v1 = screen_vertices[face.v2];
		Vec3 v2 = screen_vertices[face.v3];
		
		// transform normals
		Vec3 n0 = transformed_normals[face.v1];
		Vec3 n1 = transformed_normals[face.v2];
		Vec3 n2 = transformed_normals[face.v3];
		
		// rainbow colors
		ofColor r0 = rainbowColors[face.v1];
		ofColor r1 = rainbowColors[face.v2];
		ofColor r2 = rainbowColors[face.v3];
		
		// calculate 2d bounding box of the current triangle
		int x_min = std::max(0, (int)std::floor(std::min({v0.x, v1.x, v2.x})));
		int x_max = (int)std::fmin((float)width - 1, std::ceil(std::max({v0.x, v1.x, v2.x})));
		int y_min = std::max(0, (int)std::floor(std::min({v0.y, v1.y, v2.y})));
		int y_max = (int)std::fmin((float)height - 1, std::ceil(std::max({v0.y, v1.y, v2.y})));
		
		// denominators for barycentric coordinates
		double den0 = lineFunction(v0.x, v0.y, v1, v2);
		double den1 = lineFunction(v1.x, v1.y, v2, v0);
		double den2 = lineFunction(v2.x, v2.y, v0, v1);
		
		// avoid division by 0
		if (std::fabs(den0) < 1e-6 or std::fabs(den1) < 1e-6 or std::fabs(den2) < 1e-6) continue;
		
		// get the ligthning per vertex
		Vec3 c0, c1, c2;
		
		if (!l_mode){
			// auxiliar function to calculate lightning
			auto computeVertexLight =[&](const Vec3& normal){
				Vec3 n = vec3_normal(normal);
				Vec3 l = vec3_normal(light_pos);
								
				double diffuse = max(0.0, vec3_dotproduct(n, l));
								
				// Specular (Blinn-Phong)
				Vec3 h = vec3_normal(vec3_sum(l, view_direction));
				double specular = pow(max(0.0, vec3_dotproduct(n, h)), shininess);
								
				double intensity = ka + kd * diffuse + ks * specular;
				return intensity * 255.0; // range of color
			};
			
			// get the lightning in each vertex so we can then use baricentric coordinates to find the colors
			c0 = computeVertexLight(n0);
			c1 = computeVertexLight(n1);
			c2 = computeVertexLight(n2);
		}
		
		// traverse bounding box
		for (int y = y_min; y <= y_max; y++) {
			for (int x = x_min; x <= x_max; x++) {
				
				// get baricentric elements in the pixel center
				double alpha = lineFunction(x + 0.5, y + 0.5, v1, v2) / den0;
				double beta  = lineFunction(x + 0.5, y + 0.5, v2, v0) / den1;
				double gamma = lineFunction(x + 0.5, y + 0.5, v0, v1) / den2;
				
				// are we inside the triangle? (all 3 must be positive)
				if (alpha >= 0 && beta >= 0 && gamma >= 0) {
					// interpolate depth
					double z_frag = alpha * v0.z + beta * v1.z + gamma * v2.z;
					
					int index = y * width + x;
					// is the current fragment closer than the current depth
					if (z_frag < z_buffer[index]) {
						z_buffer[index] = z_frag; // we replace the current depth
						
						Vec3 n0_alpha = vec3_product(n0, alpha);
						Vec3 n1_beta = vec3_product(n1, beta);
						Vec3 n2_gamma = vec3_product(n2, gamma);
						// interpolate normal
						Vec3 n_frag = vec3_normal(vec3_sum(n0_alpha, vec3_sum(n1_beta, n2_gamma)));
						
						ofColor finalColor; // final pixel color including lightning
						
						double shade;
						
						if (!l_mode) { // Gouraud lightning
							double r = alpha * c0.x + beta * c1.x + gamma * c2.x;
							finalColor.set(r, r, r); // gray scale
							shade = r / 255.0f;
						}
						else { // Phong lightning
							Vec3 l = vec3_normal(light_pos); // Direction to the light
							Vec3 v = vec3_normal(view_direction); // Direction to the camera

							// diffuse component
							double diff = max(0.0, vec3_dotproduct(n_frag, l));

							// calculate half vector between light and view
							Vec3 h = vec3_normal(vec3_sum(l, v));
							
							// specular component
							double spec = pow(max(0.0, vec3_dotproduct(n_frag, h)), shininess);

							// combine components: I = ka + kd*diff + ks*spec)
							double intensity = ka + kd * diff + ks * spec;
												   
							// secure the color doesnt pass the limit of 255
							double res = fmin(255.0, intensity * 255.0);
							finalColor.set(res, res, res);
							shade = res / 255.0f;
						}
						
						// update color buffer
						color_pixels.setColor(x, y, finalColor);
						
						// update normal buffer: RGB = XYZ
						normal_pixels.setColor(x, y, ofColor((n_frag.x * 0.5 + 0.5) * 255,
															 (n_frag.y * 0.5 + 0.5) * 255,
															 (n_frag.z * 0.5 + 0.5) * 255));
						
						// update rainbow buffer
						ofColor rainbowColor;
						rainbowColor.r = (alpha * r0.r + beta * r1.r + gamma * r2.r) * shade;
						rainbowColor.g = (alpha * r0.g + beta * r1.g + gamma * r2.g) * shade;
						rainbowColor.b = (alpha * r0.b + beta * r1.b + gamma * r2.b) * shade;
						rainbow_pixels.setColor(x, y, rainbowColor);
					}
				}
			}
		}
	}
}
