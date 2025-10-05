#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openFrameworks");

	ofBackground(239);
	ofEnableDepthTest();

	this->line.setMode(ofPrimitiveMode::OF_PRIMITIVE_LINES);
}

//--------------------------------------------------------------
void ofApp::update() {

}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();
	ofRotateX(90);

	this->face.clear();
	this->line.clear();

	auto radius = 250;
	auto phi_len = 15;
	auto theta_deg_step = 0.25;
	ofColor face_color;

	for (int i = 0; i < 7; i++) {

		auto start_deg = ofGetFrameNum() * 5 + i * 20;
		face_color.setHsb(ofMap(i, 0, 7, 0, 255), 130, 255);

		for (float theta_deg = 0; theta_deg < 180; theta_deg += theta_deg_step) {

			auto phi_deg = start_deg + theta_deg * 5;
			auto next_theta_deg = theta_deg + theta_deg_step;
			auto next_phi_deg = start_deg + next_theta_deg * 5;

			vector<glm::vec3> vertices;
			vertices.push_back(glm::vec3(
				radius * sin(theta_deg * DEG_TO_RAD) * cos((phi_deg - phi_len * 0.5) * DEG_TO_RAD),
				radius * sin(theta_deg * DEG_TO_RAD) * sin((phi_deg - phi_len * 0.5) * DEG_TO_RAD),
				radius * cos(theta_deg * DEG_TO_RAD)));
			vertices.push_back(glm::vec3(
				radius * sin(theta_deg * DEG_TO_RAD) * cos((phi_deg + phi_len * 0.5) * DEG_TO_RAD),
				radius * sin(theta_deg * DEG_TO_RAD) * sin((phi_deg + phi_len * 0.5) * DEG_TO_RAD),
				radius * cos(theta_deg * DEG_TO_RAD)));
			vertices.push_back(glm::vec3(
				radius * sin(next_theta_deg * DEG_TO_RAD) * cos((next_phi_deg + phi_len * 0.5) * DEG_TO_RAD),
				radius * sin(next_theta_deg * DEG_TO_RAD) * sin((next_phi_deg + phi_len * 0.5) * DEG_TO_RAD),
				radius * cos(next_theta_deg * DEG_TO_RAD)));
			vertices.push_back(glm::vec3(
				radius * sin(next_theta_deg * DEG_TO_RAD) * cos((next_phi_deg - phi_len * 0.5) * DEG_TO_RAD),
				radius * sin(next_theta_deg * DEG_TO_RAD) * sin((next_phi_deg - phi_len * 0.5) * DEG_TO_RAD),
				radius * cos(next_theta_deg * DEG_TO_RAD)));

			this->face.addVertices(vertices);
			this->face.addIndex(this->face.getNumVertices() - 1); this->face.addIndex(this->face.getNumVertices() - 2); this->face.addIndex(this->face.getNumVertices() - 3);
			this->face.addIndex(this->face.getNumVertices() - 1); this->face.addIndex(this->face.getNumVertices() - 3); this->face.addIndex(this->face.getNumVertices() - 4);

			this->line.addVertices(vertices);
			this->line.addIndex(this->line.getNumVertices() - 1); this->line.addIndex(this->line.getNumVertices() - 4);
			this->line.addIndex(this->line.getNumVertices() - 2); this->line.addIndex(this->line.getNumVertices() - 3);

			for (int k = 0; k < vertices.size(); k++) {

				this->face.addColor(face_color);
				this->line.addColor(ofColor(255));
			}
		}
	}

	this->face.draw();
	this->line.drawWireframe();

	this->cam.end();

	/*
	int start = 50;
	if (ofGetFrameNum() > start) {

		ostringstream os;
		os << setw(4) << setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}