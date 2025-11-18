//
//  CenterDeform.hpp
//  AmbientRoom
//
//  Created by Duran Rose on 9/20/17.
//
//

#ifndef CenterDeform_hpp
#define CenterDeform_hpp
#include "ofMain.h"
#include "ofxColorPalette.h"
#include "CalculatorMethods.h"

#define SPHERE_RESOLUTION 256
#define SURFACE_RESOLUTION 25
#define MOVE_RATIO 2.1



class CenterDeform {
public:
    void setup();
    void update();
    void draw();
    
    ofParameterGroup centerDeformGroup, colorGroup, shapeGroup, toggleGroup;
    ofParameter<float> radius, deformVal, deformFreq, xRot, yRot, zRot, opacity, spotCutoff, spotConcentration, areaAttenuation;
    ofParameter<ofColor> backColor, topColor, ambientColor, internalColor;
    ofParameter<ofVec3f> lightPosition;
    ofParameter<bool> displace, deformer, glowRay, godRay, drawLightToggle, doBreath;
    void setBaseColor(const ofColor& base);
    
    void updateParameterItem(string _name, int _value);
    void updateParameterItem(string _name, float _value);
    
private:
    CalculatorMethods calculator;
    float incrementDeform;
    bool lightItUp = true, atentive = true, radiCha = true;
    ofSpherePrimitive corona, surface, wires;
    ofMesh mCorona, mSurface, mWires;
    ofColor primeColor, baseColor;
    
    ofLight backLight, topLight, ambientLight, internalLight, bigTopLight;
    ofMaterial materialPlane;
    ofxColorPalette analogue;
    
    vector<ofPoint> surfaceVector, coronaVector;
    float largest = 0;
    ofShader shader;
    
    void startShaderDraw();
    void endShaderDraw();
    void setupLights();
    void drawLights();
    
    void loadShaders();
    void attenuationChanged( float & atten );
    
    void ambientColorChanged( ofColor & lightsColor);
    void internalColorChanged( ofColor & lightsColor);
    void backColorChanged( ofColor & lightsColor);
    void topColorChanged( ofColor & lightsColor);
    
    void radiusChanged( float &radiusUpdate);
    void deformChanged( float &deformAmount );
    void lightPositionChanged( ofVec3f &position );
    void deformLoop();
    void moveLights();
    void updateLightColors();
    
    void enableLights();
    void disableLights();
    
    ofFloatColor converToFloatColor(ofColor _col);
};
#endif /* CenterDeform_hpp */
