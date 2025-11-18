//
//  TripleCube.cpp
//  globeRotation
//
//  Created by Duran Rose on 8/23/17.
//
//

#include "TripleCube.hpp"
void TripleCube::setup(){
    delayAmount = 0.25;
    maxBoxSize = 200.f;
    
    lBox.set(maxBoxSize);
    mBox.set(maxBoxSize * 0.85);
    sBox.set(maxBoxSize * 0.65);
    
//    pos = ofVec3f(ofGetWidth()*0.5, ofGetHeight()*0.5, 0.0);
    pos = ofVec3f(1.0, 1.0, 1.0);
    
    angle=0;
    cosine=0;
    sine=0;
    tangent=0;
    rotationSpeed=0.41f;
    radius = 180;
    
    lBox.setResolution(1);
    mBox.setResolution(1);
    sBox.setResolution(1);
    ofSetLineWidth(2);
    
    spotLight.setDiffuseColor( ofColor(255.f, 0.f, 0.f));
    spotLight.setSpecularColor( ofColor(255.f, 255.f, 255.f));
    
    otherLight.setDiffuseColor( ofColor(255.f, 0.f, 0.f));
    otherLight.setSpecularColor( ofColor(255.f, 255.f, 255.f));
    
    spotLight.setSpotlight();
    otherLight.setSpotlight();
    
    // size of the cone of emitted light, angle between light axis and side of cone //
    // angle range between 0 - 90 in degrees //
    spotLight.setSpotlightCutOff( 50 );
    otherLight.setSpotlightCutOff( 50 );
    
    // rate of falloff, illumitation decreases as the angle from the cone axis increases //
    // range 0 - 128, zero is even illumination, 128 is max falloff //
    spotLight.setSpotConcentration( 1 );
    otherLight.setSpotConcentration( 1 );
}

void TripleCube::setup( ofVec3f _pos){
    delayAmount = 0.25;
    maxBoxSize = 200.f;
    
    lBox.set(maxBoxSize);
    mBox.set(maxBoxSize * 0.85);
    sBox.set(maxBoxSize * 0.65);
    
    //    pos = ofVec3f(ofGetWidth()*0.5, ofGetHeight()*0.5, 0.0);
    pos = ofVec3f(1.0, 1.0, 1.0);
    
    angle=0;
    cosine=0;
    sine=0;
    tangent=0;
    rotationSpeed=0.41f;
    radius = 180;
    
    lBox.setResolution(1);
    mBox.setResolution(1);
    sBox.setResolution(1);
    ofSetLineWidth(2);
    
    spotLight.setDiffuseColor( ofColor(25.f, 10.f, 100.f));
    spotLight.setSpecularColor( ofColor(255.f, 255.f, 255.f));
    
    otherLight.setDiffuseColor( ofColor(0.f, 120.f, 30.f));
    otherLight.setSpecularColor( ofColor(255.f, 255.f, 255.f));
    
    spotLight.setSpotlight();
    otherLight.setSpotlight();
    
    // size of the cone of emitted light, angle between light axis and side of cone //
    // angle range between 0 - 90 in degrees //
    spotLight.setSpotlightCutOff( 50 );
    otherLight.setSpotlightCutOff( 60 );
    
    // rate of falloff, illumitation decreases as the angle from the cone axis increases //
    // range 0 - 128, zero is even illumination, 128 is max falloff //
    spotLight.setSpotConcentration( 1 );
    otherLight.setSpotConcentration( 0 );
    
//    spotLight.setPosition(_pos.x, _pos.y, _pos.z+pos.x );
    spotLight.setPosition(_pos.x, _pos.y, 45.0 );
    spotLight.lookAt(_pos);
    
    otherLight.setPosition(_pos.x, _pos.y, 250.0 );
    otherLight.lookAt(_pos);
}

void TripleCube::update(){
    
    angle+=rotationSpeed;
    if (angle>=TWO_PI) { //if the angle is more than or equal to two PI (a full rotation measured in Radians) then make it zero.
//        angle=0;
    }
    
    cosine=cos(angle);
    sine=sin(angle);
    tangent=tan(angle);
    
//    lBox.setPosition(pos);
//    mBox.setPosition(pos.x+delayAmount, pos.y+delayAmount, pos.z+delayAmount);
//    sBox.setPosition(pos.x+(delayAmount*2), pos.y+(delayAmount*2), pos.z+(delayAmount*2));
    
//    float deg = 360 * (ofGetElapsedTimef() * 0.001);
    lBox.rotate(0.50, pos);
    mBox.rotate(0.47, pos);
    sBox.rotate(0.45, pos);
    
}

void TripleCube::draw(){
//    lBox.drawWireframe();
//    mBox.drawWireframe();
//    sBox.drawWireframe();
    
//    lBox.draw();
//    mBox.draw();
//    sBox.draw();
    ofFill();
//    ofDrawSphere(100);
    spotLight.enable();
    otherLight.enable();
//    spotLight.draw();
//    otherLight.draw();
    ofNoFill();
//    ofPushMatrix();
//    ofRotate(cos(angle*1.8), pos.x, pos.y, pos.z);
    float bm = maxBoxSize;//(maxBoxSize * (ofGetElapsedTimef() * 0.1));
    ofPushMatrix();
    ofRotate((angle), pos.x, pos.y, pos.z);
    ofDrawBox(bm);
    ofPopMatrix();
    
    ofPushMatrix();
    ofRotate(-(angle*0.9), pos.x, pos.y, pos.z);
    ofDrawBox(bm*0.85);
    ofPopMatrix();
    
    ofPushMatrix();
    ofRotate((angle*0.8), pos.x, pos.y, pos.z);
    ofDrawBox(bm * 0.65);
    ofPopMatrix();
    spotLight.disable();
    otherLight.disable();
    
//    ofPopMatrix();
    
}

void TripleCube::setLightPosition(int x, int y){
    ofVec3f pos = otherLight.getPosition();
    otherLight.setPosition(pos.x, pos.y, x);
}
