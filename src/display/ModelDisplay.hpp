//
//  ModelDisplay.hpp
//  AmbientRoom
//
//  Created by Duran on 9/16/17.
//
//

#ifndef ModelDisplay_hpp
#define ModelDisplay_hpp
#include "ofxAssimpModelLoader.h"
class ModelDisplay {
    
private:
    int currentModelindex = -1;
    bool shouldLoadNewModel = true;
    void loadModelFromFile();
    void setupLights();
    void setLightColors();
    void updateLightPositions();
    void enableLights();
    void disableLights();
    
    void ambientColorChanged(ofColor & ambientColor);
    void diffuseColorChanged(ofColor & spotColor);
    void specularColorChanged(ofColor & directionalColor);
    
    ofLight ambient, directionalLight, spotLight;
    ofTexture texture;
    ofxAssimpModelLoader model;
    vector<string> modelPaths = {
        "models/crystals/crystals.obj",
        "models/skull-anat.stl",
        "models/skull-salazar/model.dae",
        "models/demonskull.obj",
        "models/Skull.obj",
        "models/skull/craneo.obj"
    };
    
    vector<string> texturePaths = {
        "models/crystals/TEX_crystal.png",
        "models/skull-salazar/Rosa_material_albedo.jpeg",
        "models/skull-salazar/Rosa_material_albedo.jpeg",
        "models/skull/difuso_flip_oscuro.jpg",
        "models/skull/difuso_flip_oscuro.jpg",
        "models/skull/difuso_flip_oscuro.jpg"
    };
    
    vector<ofVec4f> rotationVals = {
        ofVec4f(0, 0, 0, 0),
        ofVec4f(185, 0.051, 0.622, 1),
        ofVec4f(25, 0.1, 0, 0),
        ofVec4f(-90, 0.1, 0, 0),
        ofVec4f(0, 0, 0, 0),
        ofVec4f(0, 0, 0, 0)
    };
    
    vector<ofVec3f> positionVals = {
        ofVec3f(0, 0, 0),
        ofVec3f(-40.81, 0, -142),
        ofVec3f(0, 0, 0),
        ofVec3f(0, 20, -50),
        ofVec3f(0, 61, -81),
        ofVec3f(0, 10, 81),
    };
public:
    ofParameterGroup loadModel, lightColors, lightPosition, modelParameters;
    ofParameter<int> angle, skullIndex = 0;
    ofParameter<float> xRot, yRot, zRot, xPos, yPos, zPos;
    ofParameter<ofColor> specularColor, ambientColor, diffuseColor;
    ofParameter<bool> useAmbient, useDirectional, useSpot;
    
    void setup();
    void update();
    void draw();
    ofVec3f getModelPosition();
    
    
};

#endif /* ModelDisplay_hpp */
