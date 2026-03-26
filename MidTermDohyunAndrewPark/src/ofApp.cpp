#include "ofApp.h"
#include <cctype>
//--------------------------------------------------------------
void ofApp::setup(){
	ofBackground(255);

	fbo.allocate(ofGetWidth(), ofGetHeight(), GL_RGBA);

	fbo.begin();
	ofClear(0, 0, 0, 0);
	fbo.end();

	gui.setup();
	gui.add(backgroundAlpha.setup("Background Alpha", 5, 0, 255));
	gui.add(chainCount.setup("Chain Count", 70, 1, 100));
	gui.add(speed.set("Speed", 1, 1, 8));
	gui.add(resetButton.setup("Reset"));
	resetButton.addListener(this, &ofApp::onResetButtonPressed);
	resetWalkers(chainCount);
	prevChainCount = chainCount;
	
	setupWalls();
	
	ofSoundStreamSettings settings;
	settings.setOutListener(this);
	settings.sampleRate = sampleRate;
	settings.numOutputChannels = 2;
	settings.numInputChannels = 0;
	settings.bufferSize = 256;
	soundStream.setup(settings);
	
	//delay buffer reset
	for (int i = 0; i < 48000; i++){
		delayBuffer1[i] = 0.0;
		delayBuffer2[i] = 0.0;
	}
	
	updateChordVoicing();
}


//--------------------------------------------------------------
//-------------------draw mechanism-------------------------------
void ofApp::draw(){
	// Draw the walker INTO the fbo (this accumulates, creating the trail)
	ofBackground(255);

	fbo.begin();

	ofEnableAlphaBlending();
	ofSetColor(255, 255, 255, backgroundAlpha); // trail fade
	ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());
	drawOceanDots();
	for (int i = 0; i < oceanwalkerChains.size(); i++){
		drawChain(oceanwalkerChains[i], 58, 224, 116, 3);
	}

	for (int i = 0; i < oceanwalker2Chains.size(); i++){
		drawChain(oceanwalker2Chains[i], 58, 224, 165, 3);
	}

	for (int i = 0; i < desertwalkerChains.size(); i++){
		drawChain(desertwalkerChains[i], 117, 224, 223, 3);
	}

	for (int i = 0; i < sandwalkerChains.size(); i++){
		drawChain(sandwalkerChains[i], 185, 224, 58, 3);
	}

	for (int i = 0; i < greenwalkerChains.size(); i++){
		drawChain(greenwalkerChains[i], 58, 175, 224, 3);
	}
	//walker.display(0, 0, 0, 4);
	fbo.end();
	

	// ofSetColor(255) resets the tint to white
	// Without this, the fbo might be tinted by previous ofSetColor calls
	// (like the walker's color), making the image darker or colored
	ofSetColor(255);
	
	// fbo.draw(x, y)
	// Draws the fbo contents to the screen at position x, y
	// This comes AFTER fbo.end() because:
	// 1. First we draw INTO the fbo (begin/end) — like painting on a canvas backstage
	// 2. Then we draw THE fbo to the screen — like showing the canvas to the audience
	fbo.draw(0, 0);
	gui.draw();
	drawWalls();
}

void ofApp::drawOceanDots(){
	for (int y = 0; y < ofGetHeight(); y += gridSize){
		for (int x = 0; x < ofGetWidth(); x += gridSize){
			float jitterX = ofRandom(-1.5, 1.5);
			float jitterY = ofRandom(-1.5, 1.5);
			float radius = ofRandom(1.0, 2.5);
			float alpha = ofRandom(30, 90);

			ofSetColor(140, 140, 140, 120);
			ofDrawCircle(x + jitterX, y + jitterY, radius);
		}
	}
}
void ofApp::drawChain(std::vector<earthWalker>& walkers, int r, int g, int b, int size){
	for (int i = 0; i < walkers.size(); i++){
		float t = ofMap(i, 0, walkers.size() - 1, 1.4, 0.5, true);

		float baseSize = size * t * 1.3;

		if (walkers[i].hitTimer > 0){

			float hitAmount = (float)walkers[i].hitTimer / walkers[i].maxHitTimer;
			// hitAmount:


			// color: red -> original color
			int drawR = ofLerp(r, 255, hitAmount);
			int drawG = ofLerp(g, 0, hitAmount);
			int drawB = ofLerp(b, 0, hitAmount);

			// size
			float pulseSize = baseSize * ofLerp(1.0, 1.8, hitAmount);

			walkers[i].display(drawR, drawG, drawB, pulseSize);

			walkers[i].hitTimer--;
		} else {
			walkers[i].display(r, g, b, baseSize);
		}
	}
}
void ofApp::updateChain(std::vector<earthWalker>& walkers, float freq){
	if (walkers.empty()) return;

	std::vector<float> oldX(walkers.size());
	std::vector<float> oldY(walkers.size());

	for (int i = 0; i < walkers.size(); i++){
		oldX[i] = walkers[i].x;
		oldY[i] = walkers[i].y;
	}

	moveLeaderWithWalls(walkers[0], freq);

	for (int i = 1; i < walkers.size(); i++){
		walkers[i].x = oldX[i - 1];
		walkers[i].y = oldY[i - 1];
	}
}
void ofApp::splitChains(std::vector<std::vector<earthWalker>>& chains){
	std::vector<std::vector<earthWalker>> newChains;

	for(auto& chain : chains){
		if(chain.empty()) continue;

		float leaderX = chain[0].x;
		float leaderY = chain[0].y;

		newChains.push_back(chain);


		newChains.push_back(makeChain(leaderX, leaderY, chainCount));
		newChains.push_back(makeChain(leaderX, leaderY, chainCount));
	}

	chains = newChains;
}
void ofApp::resetWalkers(int count){

	greenwalkerChains.clear();
	sandwalkerChains.clear();
	oceanwalkerChains.clear();
	oceanwalker2Chains.clear();
	desertwalkerChains.clear();

	int centerX = (ofGetWidth() / 2 / gridSize) * gridSize;
	int centerY = (ofGetHeight() / 2 / gridSize) * gridSize;


	int offsetX = gridSize * 9;
	int offsetY = gridSize * 6;


	greenwalkerChains.push_back(makeChain(centerX - offsetX, centerY - offsetY, count));
	sandwalkerChains.push_back(makeChain(centerX + offsetX, centerY - offsetY, count));
	oceanwalkerChains.push_back(makeChain(centerX - offsetX, centerY + offsetY, count));
	oceanwalker2Chains.push_back(makeChain(centerX + offsetX, centerY + offsetY, count));
	desertwalkerChains.push_back(makeChain(centerX, centerY - offsetY * 2, count));
}
void ofApp::update(){
	if (beepCooldown > 0) beepCooldown--;

	if (chainCount != prevChainCount){
		resetWalkers(chainCount);
		prevChainCount = chainCount;
	}

	frameCounter++;

	if (frameCounter % speed == 0){
		for(auto& chain : greenwalkerChains)  updateChain(chain, mtof(currentRootMidi + currentIntervals[0]));
		for(auto& chain : sandwalkerChains)   updateChain(chain, mtof(currentRootMidi + currentIntervals[1]));
		for(auto& chain : oceanwalkerChains)  updateChain(chain, mtof(currentRootMidi + currentIntervals[2]));
		for(auto& chain : oceanwalker2Chains) updateChain(chain, mtof(currentRootMidi + currentIntervals[3]));
		for(auto& chain : desertwalkerChains) updateChain(chain, mtof(currentRootMidi + currentIntervals[4]));
	}
}
std::vector<earthWalker> ofApp::makeChain(float startX, float startY, int count){
	std::vector<earthWalker> chain;

	for(int i = 0; i < count; i++){
		earthWalker w;
		w.setup(startX, startY, gridSize);
		chain.push_back(w);
	}

	return chain;
}

void ofApp::onResetButtonPressed(){
	resetWalkers(chainCount);

	fbo.begin();
	ofClear(0, 0, 0, 0);
	fbo.end();
}

//---------------audio--------------------
void ofApp::triggerBeep(float freq){
	if (beepCooldown > 0) return;

	currentFreq = freq;
	targetAmp = 0.25;
	beepCooldown = beepCooldownMax;
}
void ofApp::audioOut(ofSoundBuffer &outBuffer){
	for (size_t i = 0; i < outBuffer.getNumFrames(); i++){

		// envelope
		amp += (targetAmp - amp) * attack;
		targetAmp *= decay;

		// dry sine
		float dry = sin(phase) * amp;

		phase += TWO_PI * currentFreq / sampleRate;
		if (phase > TWO_PI) phase -= TWO_PI;

		// read delayed signals
		float delayed1 = delayBuffer1[delayIndex1];
		float delayed2 = delayBuffer2[delayIndex2];

		// write back with feedback
		delayBuffer1[delayIndex1] = dry + delayed1 * feedback1;
		delayBuffer2[delayIndex2] = dry + delayed2 * feedback2;

		// move indices
		delayIndex1++;
		delayIndex2++;

		if (delayIndex1 >= delaySamples1) delayIndex1 = 0;
		if (delayIndex2 >= delaySamples2) delayIndex2 = 0;

		// combine wet signal
		float wet = delayed1 * 0.6 + delayed2 * 0.4;

		// dry/wet mix
		float output = dry * (1.0 - mix) + wet * mix;

		// stereo out
		outBuffer[i * 2] = output;
		outBuffer[i * 2 + 1] = output;
	}
}
float mtof(int midi){
	return 440.0 * pow(2.0, (midi - 69) / 12.0);
}

void ofApp::updateChordVoicing(){
	if (chordMode == 3){
		// maj9
		currentIntervals = {0, 11, 14, 16, 19};
	}
	else if (chordMode == 1){
		// min9
		currentIntervals = {0, 10, 14, 15, 19};
	}
	else if (chordMode == 2){
		// dominant 9 b6
		currentIntervals = {0, 10, 14, 16, 20};
	}
}
//=========physical ====================
void ofApp::setupWalls(){
	walls.clear();

	int maxX = ((int)ofGetWidth() - 1) / gridSize * gridSize;
	int maxY = ((int)ofGetHeight() - 1) / gridSize * gridSize;

	int centerX = (ofGetWidth() / 2 / gridSize) * gridSize;
	int centerY = (ofGetHeight() / 2 / gridSize) * gridSize;

	int boxCols = 5;
	int boxRows = 4;

	int boxW = boxCols * gridSize;
	int boxH = boxRows * gridSize;

	// boxId 0 ~ 4
	addBox(centerX - (boxCols / 2) * gridSize, gridSize * 2, boxW, boxH, 0, 1); // 위
	addBox(centerX - (boxCols / 2) * gridSize, centerY - (boxRows / 2) * gridSize, boxW, boxH, 1, 1); // 가운데
	addBox(centerX - (boxCols / 2) * gridSize, maxY - gridSize * 4, boxW, boxH, 2, 1); // 아래
	addBox(gridSize * 2, centerY - (boxRows / 2) * gridSize, boxW, boxH, 3, 1); // 왼쪽
	addBox(maxX - gridSize * 5, centerY - (boxRows / 2) * gridSize, boxW, boxH, 4, 1); // 오른쪽
	
	// pink boxes
	int pinkW = gridSize * 3;
	int pinkH = gridSize * 2;

	addBox(centerX - gridSize * 16, centerY - gridSize * 15, pinkW, pinkH, 5, 2); // 좌상
	addBox(centerX + gridSize * 13, centerY - gridSize * 15, pinkW, pinkH, 6, 2); // 우상
	addBox(centerX - gridSize * 16, centerY + gridSize * 15, pinkW, pinkH, 7, 2); // 좌하
	addBox(centerX + gridSize * 13, centerY + gridSize * 15, pinkW, pinkH, 8, 2); // 우하
}
void ofApp::drawWalls(){
	for (int i = 0; i < walls.size(); i++){
		
		if (walls[i].hitTimer > 0){
			float t = (float)walls[i].hitTimer / walls[i].maxHitTimer;
			
			int baseR, baseG, baseB;
			
			if (walls[i].type == 1){
				baseR = 0;   baseG = 180; baseB = 255;   // 기존 네온 블루
			} else {
				baseR = 255; baseG = 80;  baseB = 180;   // 핑크
			}
			int r = ofLerp(baseR, 80, t);
			int g = ofLerp(baseG, 200, t);
			int b = ofLerp(baseB, 255, t);
			
			ofSetColor(r, g, b);
			walls[i].hitTimer--;
		}
		else {
			if (walls[i].type == 1){
				ofSetColor(180, 180, 255);   // 블루
			} else {
				ofSetColor(255, 80, 180);  // 핑크
			}
		}
		
		float size = gridSize;

		if (walls[i].hitTimer > 0){
			float t = (float)walls[i].hitTimer / walls[i].maxHitTimer;

			float shrink = ofLerp(1.0, 0.6, t);;
			size = gridSize * shrink;

			walls[i].hitTimer--;
		}

		ofSetRectMode(OF_RECTMODE_CENTER);

		ofDrawRectangle(
			walls[i].x + gridSize * 0.2,
			walls[i].y + gridSize * 0.2,
			size,
			size
		);

		ofSetRectMode(OF_RECTMODE_CORNER);
	}
}

void ofApp::addBox(int startX, int startY, int w, int h, int boxId, int type){
	for (int y = startY; y < startY + h; y += gridSize){
		for (int x = startX; x < startX + w; x += gridSize){
			Wall wall;
			wall.x = x;
			wall.y = y;
			wall.boxId = boxId;
			wall.hitTimer = 0;
			wall.maxHitTimer = 6;
			wall.type = type;
			walls.push_back(wall);
		}
	}
}
int ofApp::getWallType(float x, float y){
	for (int i = 0; i < walls.size(); i++){
		if (walls[i].x == x && walls[i].y == y){
			flashBox(walls[i].boxId);
			return walls[i].type;   // 1 or 2
		}
	}
	return 0;
}
void ofApp::flashBox(int boxId){
	for (int i = 0; i < walls.size(); i++){
		if (walls[i].boxId == boxId){
			walls[i].hitTimer = walls[i].maxHitTimer;
		}
	}
}
void ofApp::moveLeaderWithWalls(earthWalker& leader, float freq){
	float nextX = leader.x;
	float nextY = leader.y;

	int direction = floor(ofRandom(4));

	if (direction == 0) nextX -= gridSize;
	else if (direction == 1) nextX += gridSize;
	else if (direction == 2) nextY += gridSize;
	else nextY -= gridSize;

	int maxX = ((int)ofGetWidth() - 1) / gridSize * gridSize;
	int maxY = ((int)ofGetHeight() - 1) / gridSize * gridSize;

	// window only blocks
	if (nextX < 0 || nextX > maxX || nextY < 0 || nextY > maxY){
		return;
	}

	// box collision
	int wallType = getWallType(nextX, nextY);

	if (wallType != 0){
		leader.hitTimer = leader.maxHitTimer;

		if (wallType == 1){
			triggerBeep(freq);        // original pitch
		}
		else if (wallType == 2){
			triggerBeep(freq * 2.0);  // octave up
		}

		return;
	}

	leader.x = nextX;
	leader.y = nextY;
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	int k = std::tolower(key);

	if (k == 'c') currentRootMidi = 48; // C3
	else if (k == 'd') currentRootMidi = 50; // D3
	else if (k == 'e') currentRootMidi = 52; // E3
	else if (k == 'f') currentRootMidi = 53; // F3
	else if (k == 'g') currentRootMidi = 55; // G3
	else if (k == 'a') currentRootMidi = 57; // A3
	else if (k == 'b') currentRootMidi = 59; // B3

	else if (key == OF_KEY_UP){
		currentRootMidi += 1;
	}
	else if (key == OF_KEY_DOWN){
		currentRootMidi -= 1;
	}
	
	else if (key == '1'){
	 chordMode = 1;
	 updateChordVoicing();
	 }
	 else if (key == '2'){
		 chordMode = 2;
		 updateChordVoicing();
	 }
	 else if (key == '3'){
		 chordMode = 3;
		 updateChordVoicing();
	 }

	std::cout << "key: " << key
			  << " currentRootMidi: " << currentRootMidi
			  << std::endl;
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	if(greenwalkerChains.size() >= 20) return;

	splitChains(greenwalkerChains);
	splitChains(sandwalkerChains);
	splitChains(oceanwalkerChains);
	splitChains(oceanwalker2Chains);
	splitChains(desertwalkerChains);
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
