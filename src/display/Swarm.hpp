//
//  Swarm.hpp
//  AmbientRoom
//
//  Created by Duran Rose on 9/17/17.
//
//
#pragma once
#ifndef Swarm_hpp
#define Swarm_hpp

#include "ofMain.h"

#define SPRING_CONSTANT 0.1f
#define MAX_VELOCITY 30.0f

// This 'swarm' object demonstrates a simple particle system
//  with 'simple harmonic motion'
class Swarm : public ofNode {
    struct particle {
        ofVec3f position;
        ofVec3f velocity;
        ofColor color;
    };
    
public:
    Swarm();
    void init(int nParticles, float positionDispersion, float velocityDispersion);
    void customDraw();
    ofLight light;
    
protected:
    // we call this update function ourselves
    //  at the beginning of customDraw
    void update();
    
    // objects
    vector<particle>particles;
    ofMesh particleDisplay;
};

#endif /* Swarm_hpp */
