#include "ofApp.h"
#include "mesh.h"

//--------------------------------------------------------------
void ofApp::setup(){
	// settings ------------------------------------------------
	
	// background color
	ofBackground(0, 0, 0); // color black
	
	// camera settings
	fov = 60.0;
	Vec3 cam_position(0.0f, 0.0f, 5.0f);
	
	cam = Camera(fov, cam_position);
	
	// objects in scene
	scene.emplace_back(Mesh("teapot.obj"));
	
	// ---------------------------------------------------------
	
	// Calculate the farthest plane to display all objects on screen
	float max_distance = 0.1f; // security min distance
	
	for (const auto& mesh : scene){
		// calculate the distance between the camera eye and the center of the object
		float dist_to_center = vec3_subtraction(mesh.center, cam.eye).magnitude();
		
		// calculate farthest plane for actual object
		float farthest_point = dist_to_center + mesh.radius;
		
		// update new farPlane
		if (farthest_point > max_distance){
			max_distance = farthest_point;
		}
	}
	
	// 20% security margin
	cam.farPlane = max_distance * 1.2f;
}

//--------------------------------------------------------------
void ofApp::update(){
	// calculate aspect ratio of screen
	float aspect = (float)ofGetWidth() / (float)ofGetHeight();
	
	// update camera matrices if there was a change in window or fov
	cam.updateViewMatrix();
	cam.updateProjectionMatrix(aspect);
	cam.updateViewportMatrix(ofGetWidth(), ofGetHeight());
	
	// transform every object into the screen
	for (auto& mesh : scene){
		mesh.transformToScreen(cam);
	}
}

//--------------------------------------------------------------
void ofApp::draw(){
	// debug: draw edges (wireframe)
	ofSetColor(255, 255, 255); // edge color = white
	
	// traverse every object in scene
	for (const auto& mesh : scene){
		// traverse all the faces of the current object
		for (const auto& face : mesh.faces) {
			
			// obtain transformed vertices to screen coordinates (2D)
			Vec3 v1 = mesh.screen_vertices[face.v1];
			Vec3 v2 = mesh.screen_vertices[face.v2];
			Vec3 v3 = mesh.screen_vertices[face.v3];
			
			// Backface Culling
			double edge_cross = (v2.x - v1.x) * (v3.y - v1.y) - (v2.y - v1.y) * (v3.x - v1.x);
			if (edge_cross <= 0) {
				continue;
			}
			
			// draw triangle in wireframe
			ofDrawLine(v1.x, v1.y, v2.x, v2.y);
			ofDrawLine(v2.x, v2.y, v3.x, v3.y);
			ofDrawLine(v3.x, v3.y, v1.x, v1.y);
		}
	}
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){
	if (!scene.empty()) {
		scene[0].mouseDragged(x, y);
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	if (!scene.empty()) {
		scene[0].mousePressed(x, y);
	}
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
