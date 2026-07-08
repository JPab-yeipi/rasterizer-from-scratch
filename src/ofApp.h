#pragma once

#include "ofMain.h"
#include "mesh.h"
#include "camera.h"
#include "3Dmath.h"

class ofApp : public ofBaseApp{
	
public:
	void setup() override;
	void update() override;
	void draw() override;
	void exit() override;
	
	void keyPressed(int key) override;
	void keyReleased(int key) override;
	void mouseMoved(int x, int y ) override;
	void mouseDragged(int x, int y, int button) override;
	void mousePressed(int x, int y, int button) override;
	void mouseReleased(int x, int y, int button) override;
	void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
	void mouseEntered(int x, int y) override;
	void mouseExited(int x, int y) override;
	void windowResized(int w, int h) override;
	void dragEvent(ofDragInfo dragInfo) override;
	void gotMessage(ofMessage msg) override;
	
	Mesh* object = nullptr; // .obj of visualization
	
	// camera settings
	float fov;
	Camera cam;
	
	// rasterization
	ofImage colorBuffer;
	
	// z-buffer and normal buffer
	std::vector<double> zBuffer; // depth buffer (distance to camera)
	ofImage normalBuffer; // RGB represents XYZ of the normal
	
	bool buffer_visualization; // false == color_buffer (defaul), true == normal_buffer
	
	// lightning type change: false == gouraud (default), true == phong
	bool lightning_mode = false;
	Vec3 light_position;
};
