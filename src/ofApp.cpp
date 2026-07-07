#include "ofApp.h"
#include "mesh.h"

//--------------------------------------------------------------
void ofApp::setup(){
	// settings ------------------------------------------------
	
	// background color
	ofBackground(0, 0, 0); // color black
	
	// camera settings
	fov = 30.0; // in degrees
	
	// object in scene
	object = new Mesh("teapot.obj");
	
	// ---------------------------------------------------------
	
	float fov_rad = ofDegToRad(fov);
	float distance = object->radius / sin(fov_rad/2.0f);
	
	// camera position with distance so we can see the full object
	Vec3 cam_position(0.0f, 0.0f, distance);
	cam = Camera(fov, cam_position);
	
	// Calculate the farthest plane to display all objects on screen
	float max_distance = 0.1f; // security min distance
	
	// far plane calculation
	cam.farPlane = distance + (object->radius * 1.5f);
}

//--------------------------------------------------------------
void ofApp::update(){
	// calculate aspect ratio of screen
	float aspect = (float)ofGetWidth() / (float)ofGetHeight();
	
	// update camera matrices if there was a change in window or fov
	cam.updateViewMatrix();
	cam.updateProjectionMatrix(aspect);
	cam.updateViewportMatrix(ofGetWidth(), ofGetHeight());
	
	if(object != nullptr){
		object->transformToScreen(cam);
	}
}

//--------------------------------------------------------------
void ofApp::draw(){
	// debug: draw edges (wireframe)
	ofSetColor(255, 255, 255); // edge color = white
	
	// draw wireframe of object
	if (object != nullptr){
		for (const auto& face : object->faces) {
			
			Vec3 v1 = object->screen_vertices[face.v1];
			Vec3 v2 = object->screen_vertices[face.v2];
			Vec3 v3 = object->screen_vertices[face.v3];
			
			double edge_cross = (v2.x - v1.x) * (v3.y - v1.y) - (v2.y - v1.y) * (v3.x - v1.x);
			if (edge_cross <= 0) {
				continue;
			}
			
			ofDrawLine(v1.x, v1.y, v2.x, v2.y);
			ofDrawLine(v2.x, v2.y, v3.x, v3.y);
			ofDrawLine(v3.x, v3.y, v1.x, v1.y);
		}
	}
}

//--------------------------------------------------------------
void ofApp::exit(){
	// liberate memory when program is closed
	if (object != nullptr){
		delete object;
		object = nullptr;
	}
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
	if (object != nullptr) {
		object->mouseDragged(x, y);
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	if (object != nullptr) {
		object->mousePressed(x, y);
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
