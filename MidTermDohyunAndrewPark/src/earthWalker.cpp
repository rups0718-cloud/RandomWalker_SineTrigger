//
//  earthWalker.cpp
//  MidTermDohyunAndrewPark
//
//  Created by 박도현 on 3/12/26.
//

#include "earthWalker.hpp"

earthWalker::earthWalker(){
	
}

//--------------------------------------------------------------
void earthWalker::setup(float startX, float startY, float stepAmount){
	x = startX;
	y = startY;
	step = stepAmount;
}

//--------------------------------------------------------------
void earthWalker::update(){
	int maxX = ((int)ofGetWidth() - 1) / (int)step * (int)step;
	int maxY = ((int)ofGetHeight() - 1) / (int)step * (int)step;

	float nextX = x;
	float nextY = y;

	int direction = floor(ofRandom(4));

	if (direction == 0) nextX -= step;
	else if (direction == 1) nextX += step;
	else if (direction == 2) nextY += step;
	else nextY -= step;

	if (nextX >= 0 && nextX <= maxX) x = nextX;
	if (nextY >= 0 && nextY <= maxY) y = nextY;
}

//--------------------------------------------------------------
void earthWalker::display(float r, float g, float b, float size){
	ofSetColor(r, g, b);
	ofDrawCircle(x, y, size);
}

