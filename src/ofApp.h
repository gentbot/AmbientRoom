#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include "SuperFormula.hpp"
#include "ofxXmlSettings.h"
#include "ofxDOF.h"
#include "ofxProcessFFT.h"
#include "TripleCube.hpp"
#include "ofxLibwebsockets.h"
#include "ofxAssimpModelLoader.h"
#include "ModelDisplay.hpp"
#include "ofxOscParameterSync.h"
#include "CenterDeform.hpp"
#include "ofxColorPalette.h"
#include "ofxRemoteUIServer.h"
#include "ofxRemoteUIofParamaterSync.h"
#include "CalculatorMethods.h"

#define NUM_MESSAGES 30 // how many past messages we want to keep
#define DOLLY_DISTANCE 1000
#define DOF_MIN 0.f
#define DOF_MAX 45.0
#define COUNTDOWN 2000

class ofApp : public ofBaseApp{
    protected:
    ofColor resetColor = ofColor(55, 121, 188);
    
	public:
		void setup();
        void afterSplashSetup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);
    
        void countdownTrigger();
    
        ofxOscParameterSync sync;
        ofxRemoteUIofParamaterSync ruiBridge;
    
        void setupOscSync();
        ofImage splash;
        ofEasyCam camera;
        void onConnect( ofxLibwebsockets::Event& args );
        void onOpen( ofxLibwebsockets::Event& args );
        void onClose( ofxLibwebsockets::Event& args );
        void onIdle( ofxLibwebsockets::Event& args );
        void onMessage( ofxLibwebsockets::Event& args );
        void onBroadcast( ofxLibwebsockets::Event& args );
    
        int countDowner = COUNTDOWN;
        bool motionDetected = false;
    
    private:
        void handleMotionData(const int & motion);
        void handleMotionColorData(const float & motion);
        void updateAudioConverter(const float & val);
        void generateTheColors();
        ofxColorPalette colorPallete;
        int startOpacityVal = 255;
        bool isSplashVisible = true;
        float cameraOrbitRadius;
        ofVec3f cameraOrbitPosition;
        void orbitCameraToggled(bool & orbitCameraPosition);
        void cameraDollyChanged(float & dollyVal);
        void baseColorParamChanged(ofColor & baseColorVal);
        void updateCentralMassColors();
        void rollCamera();
        void cutCamera();
    
        CalculatorMethods calculator;
        ofxLibwebsockets::Server server;
        ofxDOF depthOfField;
        ofxPanel gui;
    
        ofParameterGroup paramGroup, cameraGroup, fftGroup;
        ofParameter<float> truckParameter;
        ofParameter<bool> orbitCameraParam, dofParam;
        ofParameter<int> fftSourceParam, motionThreshold;
        ofParameter<float> fftLow, fftMid, fftHigh, dofFocus, dofRange, cameraDolly;
        ofParameter<ofColor> baseColorParam;
    
        float incrementDolly;
    
        ofPlanePrimitive flatPlane;
        TripleCube outliners;
        CenterDeform centralMass;
        ModelDisplay model;
    
        // websocket methods
        bool isSocketSetup;
    
        //queue of rec'd messages
        vector<string> messages;
        
        //string to send to clients
        string toSend;
        void setupSocketServer();
        void drawSocketCommunications();
    
        void drawModel();
        void setupGui();
        void updateGui();
        void drawGui();
    
        void drawLights();
        void updateFocalDistance();
    
        float getFftValue();
        void forceReset();
    
        bool showGui = false;
        int autoKiller = 20;
    bool killGui = false;
    
        ofLight ambientLight, directionalLight, spotLight;
        //create display items
        SuperFormula superFormula;
        ofxXmlSettings settings;
        void saveSettings();
        void loadSettings();
        void orbitCamera();
        ofVec2f window;
    
//        void audioIn(float * input, int bufferSize, int nChannels);
        void setupAudioInput();
        void updateAudioInput();
    
        int bufferCounter, drawCounter;
        float smoothedVol, scaledVol, largest;
        ofSoundStream soundStream;
        vector <float> left, right, volHistory;
        ProcessFFT fft;
        ofColor baseColor = resetColor;
        ofFloatColor baseFloatColor;
    
        ofFloatColor converToFloatColor(ofColor _col);
        ofFileDialogResult fileDialogResult;
    
        void updateBaseColor( ofColor newBase);
        void loadDefaultSettings();
};
