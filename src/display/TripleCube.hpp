//
//  TripleCube.hpp
//  globeRotation
//
//  Created by Duran Rose on 8/23/17.
//
//

#ifndef TripleCube_hpp
#define TripleCube_hpp
#include "ofMain.h"

class TripleCube : public ofBaseApp{
    
public:
    void setup();
    void setup( ofVec3f _pos);
    void update();
    void draw();

//    void drawTriple();
    void setLightPosition(int x, int y);
    
    ofBoxPrimitive sBox, mBox, lBox;
    
    int boxCount;
    float maxBoxSize, movementSpeed, spacing, delayAmount;
    ofVec3f pos;
    float angle;
    float sine;
    float cosine;
    float tangent;
    float rotationSpeed;
    
    int radius;
    ofLight spotLight, otherLight;
};


#endif /* TripleCube_hpp */
