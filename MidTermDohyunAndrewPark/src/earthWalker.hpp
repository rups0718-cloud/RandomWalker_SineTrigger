//
//  earthWalker.hpp
//  MidTermDohyunAndrewPark
//
//  Created by 박도현 on 3/12/26.
//

#ifndef earthWalker_hpp
#define earthWalker_hpp

#include <stdio.h>
#include "ofMain.h"
class earthWalker {
public:
	earthWalker();
	
	void setup(float startX, float startY, float stepAmount);
	void update();
	void display(float r, float g, float b, float size);
	
	float x;
	float y;
	float step;
	int hitTimer = 0;
	int maxHitTimer = 8;
};
#endif /* earthWalker_hpp */
