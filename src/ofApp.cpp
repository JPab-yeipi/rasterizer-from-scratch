#include "ofApp.h"
#include "mesh.h"

//--------------------------------------------------------------
void ofApp::setup(){
	
	// settings ------------------------------------------------
	
	// background color
	ofBackground(0, 0, 0);
	
	// camera settings
	fov = 10.0; // in degrees (0, 180)
	
	// object to rasterize
	object = new Mesh("teapot.obj");
	
	// light settings
	light_position = Vec3(0, 10, 0);
	
	// ---------------------------------------------------------
	
	// get camera distance
	float fov_rad = ofDegToRad(fov);
	float distance = object->radius / sin(fov_rad/2.0f);
	ofLogNotice("Camera") << "Distance from object: " << distance;
	
	// create camera with fov and distance
	cam = Camera(fov, distance);
	
	// far plane update on current object mesh
	cam.farPlane = distance + (object->radius * 1.5f);
	
	// initialize buffers
	colorBuffer.allocate(ofGetWidth(), ofGetHeight(), OF_IMAGE_COLOR);
	zBuffer.resize(ofGetWidth() * ofGetHeight());
	normalBuffer.allocate(ofGetWidth(), ofGetHeight(), OF_IMAGE_COLOR);
	rainbowBuffer.allocate(ofGetWidth(), ofGetHeight(), OF_IMAGE_COLOR);
}

//--------------------------------------------------------------
void ofApp::update(){
	// calculate aspect ratio of screen
	float aspect = (float)ofGetWidth() / (float)ofGetHeight();
	
	// update camera matrices
	cam.updateViewMatrix();
	cam.updateProjectionMatrix(aspect);
	cam.updateViewportMatrix(ofGetWidth(), ofGetHeight());
	
	if(object != nullptr){
		// transform object to screen so its visible, object can have wavy effect
		bool isWavy = (render_state == EFFECTS and effect_mode);
		object->transformToScreen(cam, ofGetElapsedTimef(), isWavy);
	}
}

//--------------------------------------------------------------
void ofApp::draw(){
	
	// clean buffers
	colorBuffer.getPixels().setColor(ofColor(0));
	normalBuffer.getPixels().setColor(ofColor(0));
	rainbowBuffer.getPixels().setColor(ofColor(0));
	
	// initialize z-Buffer in the far plane (1.0 represents far plane)
	std::fill(zBuffer.begin(), zBuffer.end(), 1.0);
		
	// if theres an object, rasterize it
	if (object != nullptr) {
		object->rasterize(colorBuffer, zBuffer, normalBuffer, rainbowBuffer, light_position,
						  lightning_mode, render_state == EFFECTS, effect_mode);
	}
	
	colorBuffer.update();
	normalBuffer.update();
	rainbowBuffer.update();
	
	// alternate between buffers
	bool showRainbow = rainbow_mode and (render_state == COLOR or (render_state == EFFECTS and effect_mode));

	if (render_state == NORMAL){
		normalBuffer.draw(0, 0);
	} else if (showRainbow){
		rainbowBuffer.draw(0, 0);
	} else {
		colorBuffer.draw(0, 0);
	}
	
	// show current mode:
	ofSetColor(ofColor::white);
	
	std::string info = "";

	switch (render_state){
		case COLOR:
			info = "Mode: ";
			info += (!lightning_mode) ? "Gouraud illumination" : "Phong illumination";
			info += rainbow_mode ? "\nBuffer: Rainbow" : "\nBuffer: Color";
			break;
		case EFFECTS:
			info = "Mode: ";
			if(!effect_mode){
				info += "Wireframe";
			} else {
				info += "Wavy / ";
				info += (!lightning_mode) ? "Gouraud illumination" : "Phong illumination";
			}
			if(!effect_mode){
				info += "\nBuffer: None";
			} else {
				info += rainbow_mode ? "\nBuffer: Rainbow" : "\nBuffer: Color";
			}
			break;
		case NORMAL:
			info = "Mode: None\nBuffer: Normal";
			break;
	}
	ofDrawBitmapString(info, 10, 20);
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
	
	if (key == '1' and render_state != NORMAL){
		if (render_state == COLOR){
			render_state = EFFECTS;
		} else {
			render_state = COLOR;
		}
	}

	if (key == '2'){
		if (render_state == COLOR){
			lightning_mode = !lightning_mode;
		} else if (render_state == EFFECTS){
			effect_mode = !effect_mode;
		}
	}

	if (key == '3'){
		if (render_state == NORMAL){
			render_state = COLOR;
		} else {
			render_state = NORMAL;
		}
	}
	
	if (key == '4'){
		rainbow_mode = !rainbow_mode;
	}
	
	if (key == OF_KEY_UP){
		cam.fov -= 2.0f;
		if (cam.fov < 5.0f) cam.fov = 5.0f;
	}

	if (key == OF_KEY_DOWN){
		cam.fov += 2.0f;
		if (cam.fov > 120.0f) cam.fov = 120.0f;
	}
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
