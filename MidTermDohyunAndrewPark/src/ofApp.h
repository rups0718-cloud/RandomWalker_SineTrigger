#pragma once

#include "ofMain.h"
#include "earthWalker.hpp"
#include "ofxGui.h"
#include <vector>

class ofApp : public ofBaseApp{

	public:
	
	int currentRootMidi = 55; // G3
	int chordMode = 1; // 1 = maj9, 2 = min9, 3 = dominant7
	std::vector<int> currentIntervals = {0, 11, 14, 16, 19};

	void updateChordVoicing();
	float mtof(int midi){
		return 440.0 * pow(2.0, (midi - 69) / 12.0);
	}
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
			
		
		// Walker object


	std::vector<std::vector<earthWalker>> greenwalkerChains;
	std::vector<std::vector<earthWalker>> sandwalkerChains;
	std::vector<std::vector<earthWalker>> oceanwalkerChains;
	std::vector<std::vector<earthWalker>> oceanwalker2Chains;
	std::vector<std::vector<earthWalker>> desertwalkerChains;
	
	
	void splitChains(std::vector<std::vector<earthWalker>>& chains);
	//creates a chain
	std::vector<earthWalker> makeChain(float startX, float startY, int count);
	
	ofFbo fbo;

		int gridSize = 12;
		void drawOceanDots();
		void updateChain(std::vector<earthWalker>& walkers, float freq);
		void drawChain(std::vector<earthWalker>& walkers, int r, int g, int b, int size);
		void resetWalkers(int count);
		void onResetButtonPressed();
	
		ofxPanel gui;
		ofxFloatSlider backgroundAlpha;
		ofxIntSlider chainCount;
		ofxButton resetButton;
		int prevChainCount = 5;
	
		ofParameter<int> speed;
		int frameCounter = 0;
	
		
	//walls
	struct Wall{
		float x;
		float y;
		int boxId = -1;
		int hitTimer = 0;
		int maxHitTimer = 6;
		int type = 0;
	};
	void flashBox(int boxId);
	std::vector<Wall> walls;
	void setupWalls();
	void drawWalls();
	int getWallType(float x, float y);
	void moveLeaderWithWalls(earthWalker& leader, float freq);
	void addBox(int startX, int startY, int w, int h, int boxId, int type);
	

	// audio
	void audioOut(ofSoundBuffer &outBuffer) override;
	void triggerBeep(float freq);

	ofSoundStream soundStream;

	float sampleRate = 48000.0;
	float phase = 0.0;
	float amp = 0.0;
	float targetAmp = 0.0;
	float attack = 0.05;
	float decay = 0.999;
	float currentFreq = 440.0;

	// collision beep cooldown
	int beepCooldown = 0;
	int beepCooldownMax = 6;
	
	// simple 2-tap reverb
	float delayBuffer1[48000];
	float delayBuffer2[48000];

	int delayIndex1 = 0;
	int delayIndex2 = 0;

	int delaySamples1 = 12000;
	int delaySamples2 = 21000;

	float feedback1 = 0.55;
	float feedback2 = 0.45;
	float mix = 0.55;
	
	
};

