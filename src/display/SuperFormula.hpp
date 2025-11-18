//
//  SuperFormula.hpp
//  AmbientRoom
//
//  Created by Duran on 9/6/17.
//
//
#ifndef SuperFormula_hpp
#define SuperFormula_hpp

#include "PingPong.h"
#include "ofxColorPalette.h"
#include "CalculatorMethods.h"

#define MAX_SEGMENTS 50.f
#define MIN_SEGMENTS 8.f
#define ROTATE_MIN 0.0
#define ROTATE_MAX 0.3

class SuperFormula {
    private:
        CalculatorMethods calculator;
        PingPong pingPong;
        ofShader updatePosition, render;
        ofVboMesh mesh;
    
        ofxColorPalette analogue;
        ofColor baseColor;
    
        bool countUp = true;
        bool pauseUpdateDraw = false;

        int texRes, halfRes, mode = 0;//, colorMode = 0;
        float stepX, stepY, degree, rotation, incrementSegments;
        int vertexNumber = 15000;
        int colorIndexCounter = 0;
        vector<ofColor> colorContainer;
    
        int swatchNumber = 20;
        void setFps();
        void incrementColorIndexCounter(int val);
        void calculateMeshColors();
        void setGlShadeModel();
        void setGlDrawMode();
    
        void glModeChanged(int & modeVal);
        void glDrawModeChanged(int & drawVal);
        void colorModeChanged(bool & colorVal);

    public:
        void setup();
        void update();
        void draw();
        void reset();
    
        void createMeshDisplayStructure();
        void resetMeshDisplayStructure();
    
        void updateParameterItem(string _name, int _value);
        void updateParameterItem(string _name, float _value);
    
        float getNumSegments();
        float getMinSegments();
    
        float getMinRotate();
        float getMaxRotate();
        ofParameterGroup formulaParameters, fpsParameters, shapeParameters, colorParameters, drawParameters, ofParameterGroup;
        ofParameter<string> fps;
        ofParameter<bool>colorMode;
        ofParameter<float>animationSpeed, rotate, radius, concave, segments, cohesion, spread, rounding;
        ofParameter<int> drawMode, shaderMode;
    
    
        void setBaseColor(ofColor base);
    
        template <class tex, class vals>
        void updateSetting(tex key, vals value){
//            cout<<"KEY "<<key<< " Value "<< value << endl;
            
            map<string, int>mapVal;
            mapVal["animate"] = 1;
            mapVal["rotate"] = 2;
            mapVal["radius"] = 3;
            mapVal["concave"] = 4;
            mapVal["segments"] = 5;
            mapVal["cohesions"] = 6;
            mapVal["spread"] = 7;
            mapVal["rounding"] = 8;
            mapVal["Color Mode"] = 9;
            mapVal["Draw Mode"] = 0;
            
            
            switch(mapVal[key]){
                case 1:
                    animationSpeed = value;
                    break;
                    
                case 2:
                    rotation = value;
                    break;
                    
                case 3:
                    radius = value;
                    break;
                    
                case 4:
                    concave = value;
                    break;
                    
                case 5:
                    segments = value;
                    break;
                    
                case 6:
                    cohesion = value;
                    break;
                    
                case 7:
                    spread = value;
                    break;
                    
                case 8:
                    rounding = value;
                    break;
                    
                case 9:
                    colorMode = value;
                    break;
                    
                case 0:
                    mode = value;
                    break;
            }
        }
};

#endif /* SuperFormula_hpp */
