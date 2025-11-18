#include "ofApp.h"

void ofApp::setupOscSync(){
    //sync.setup((ofParameterGroup&)gui.getParameter(),6666,"localhost",6667);
    sync.setup( fftGroup, 8080, "loclahost", 8081 );
}

void ofApp::setupSocketServer() {
    // setup a server with default options on port 9092
    // - pass in true after port to set up with SSL
    //bSetup = server.setup( 9093 );
    
    ofxLibwebsockets::ServerOptions options = ofxLibwebsockets::defaultServerOptions();
    options.protocol = "https";
    options.port = 9092;
    options.bUseSSL = true; // you'll have to manually accept this self-signed cert if 'true'!
    isSocketSetup = server.setup( options );
    
    // this adds your app as a listener for the server
    server.addListener(this);
}

void ofApp::drawSocketCommunications(){
    ofVec2f pos = ofVec2f(250, 20);
    if ( isSocketSetup ){
        ofDrawBitmapString("WebSocket server setup at "+ofToString( server.getPort() ) + ( server.usingSSL() ? " with SSL" : " without SSL"), pos.x, pos.y);
        
//        ofSetColor(150);
//        ofDrawBitmapString("Click anywhere to open up client example", 20, 40);
    } else {
        ofDrawBitmapString("WebSocket setup failed :(", pos.x, pos.y);
    }
    
    int x = pos.x;
    int y = pos.y+80;
    
    ofSetColor(0,150,0);
//    ofDrawBitmapString("Console", x, y);
    
    ofSetColor(255);
//    for (int i = messages.size() -1; i >= 0; i-- ){
//        ofDrawBitmapString( messages[i], x, y );
////        cout<<messages[i]<<endl;
//        y += 90;
//    }
    if (messages.size() > NUM_MESSAGES) messages.erase( messages.begin() );
}

void ofApp::setupGui(){
    
    cameraGroup.setName("Camera Properties");
    cameraGroup.add(dofParam.set("DOF", false));
    cameraGroup.add(orbitCameraParam.set("Orbit", false));
    cameraGroup.add(dofFocus.set("Focal distance", 0, DOF_MIN, DOF_MAX));
    
    cameraGroup.add(dofRange.set("Focal Range", 5.0, 0.f, 100.0));
    cameraGroup.add( motionThreshold.set("Motion Thresh ", 200, 0, 2000));
    cameraGroup.add(cameraDolly.set("Dolly", 0, 0, DOLLY_DISTANCE ));
    cameraGroup.add( baseColorParam.set("Base Color", ofColor(0),ofColor(0,0),ofColor(255)) );
    baseColorParam.set( baseColor );
    
    fftGroup.setName("FFT Source");
    fftGroup.add( fftSourceParam.set("FFT SRC", 0, 0, 2) );
    fftGroup.add( fftLow.set("LOW Freq", 0, 0, 1) );
    fftGroup.add( fftMid.set("MID Freq", 0, 0, 1) );
    fftGroup.add( fftHigh.set("High Freq", 0, 0, 1) );
    
    paramGroup.add(superFormula.formulaParameters);
    paramGroup.add(cameraGroup);
    paramGroup.add(fftGroup);
    paramGroup.add(centralMass.centerDeformGroup);
//    paramGroup.add(model.modelParameters);
    
    gui.setup(paramGroup);
    orbitCameraParam.addListener(this, &ofApp::orbitCameraToggled);
    cameraDolly.addListener(this, &ofApp::cameraDollyChanged);
    baseColorParam.addListener(this, &ofApp::baseColorParamChanged);
    
    //setup the RemoteUIServer
//    RUI_SETUP(9000);
//    OFX_REMOTEUI_SERVER_SET_DRAWS_NOTIF(false);
    
    //setup the syncing among them
//    ruiBridge.setup(paramGroup);
//    cout<<"PARAMS "<<paramGroup.toString()<<endl;
    
    loadDefaultSettings();
    
    camera.reset();
    camera.dolly(cameraDolly.get());
}

void ofApp::generateTheColors(){
    colorPallete.setBaseColor(baseColor);
//    colorPallete.generateAnalogous();
    colorPallete.generateComplementaryTriad();
}

void ofApp::updateBaseColor( ofColor newBase){
    baseColor = newBase;
    generateTheColors();
    
    updateCentralMassColors();
//    centralMass.setBaseColor(baseColor);
    superFormula.setBaseColor(baseColor);
}

void ofApp::updateFocalDistance(){
    depthOfField.setFocalDistance( dofFocus );
    depthOfField.setFocalRange( dofRange );
}

void ofApp::updateGui(){
    
}

void ofApp::drawGui() {
    if(showGui){
        drawSocketCommunications();
        gui.draw();
    }
}

void ofApp::drawLights(){
    ambientLight.draw();
    directionalLight.draw();
    spotLight.draw();
}

void ofApp::orbitCamera(){
    if( orbitCameraParam ){
        float time = ofGetElapsedTimef();
//        float longitude = superFormula.animationSpeed*time;
//        float latitude = 10*sin(time*0.8);
//        float latitude = superFormula.rotate*sin(time*superFormula.rotate);
        
        float longitude = 10*time;
        float latitude = 10*sin(time*0.8);
//        float radius = 600 + 50*cos(time*0.4);
        incrementDolly = calculator.calculateChangeAmount(incrementDolly, cameraDolly.get());
        float radius = cameraOrbitRadius + incrementDolly  + 1*cos(time * 0.4);
//        float radius = 600 + 50 * cos(time*superFormula.rotate);
//        camera.orbit( longitude, latitude, radius, ofPoint(0,0,truckParameter.get()) );
//        camera.orbit( longitude, latitude, radius, ofPoint(0,0, 0) );
        camera.orbit( longitude, latitude, radius, cameraOrbitPosition );
//        camera.orbit( longitude, 15.0, radius, ofPoint(0,0, -500) );
//        camera.orbit( longitude, latitude, radius, sphere.getPosition() );
    }
}

void ofApp::setupAudioInput(){
    // 0 output channels,
    // 2 input channels
    // 44100 samples per second
    // 256 samples per buffer
    // 4 num buffers (latency)
    
    soundStream.printDeviceList();
    
    //if you want to set a different device id
    soundStream.setDeviceID(2); //bear in mind the device id corresponds to all audio devices, including  input-only and output-only devices.
    
    int bufferSize = 256;
    
    
    left.assign(bufferSize, 0.0);
    right.assign(bufferSize, 0.0);
    volHistory.assign(400, 0.0);
    
    bufferCounter   = 0;
    drawCounter     = 0;
    smoothedVol     = 0.0;
    scaledVol       = 0.0;
    
    soundStream.setup(this, 0, 2, 44100, bufferSize, 4);
}

void ofApp::updateAudioInput(){
    //lets scale the vol up to a 0-1 range
    float volumeVal = ofMap(smoothedVol, 0.0, 0.17, 0.0, 1.0, true);
    scaledVol = ofNormalize(volumeVal, 0.0, 1.0);
    
    //lets record the volume into an array
    volHistory.push_back( scaledVol );
    
    //if we are bigger the the size we want to record - lets drop the oldest value
    if( volHistory.size() >= 400 ){
        volHistory.erase(volHistory.begin(), volHistory.begin()+1);
    }
}

float ofApp::getFftValue(){
    float sendVal;
    
    switch(fftSourceParam){
        case 0:
        default:
            sendVal = fft.getLowVal();
            break;
        case 1:
            sendVal = fft.getMidVal();
            break;
        case 2:
            sendVal = fft.getHighVal();
            break;
    }
    return sendVal;
}
//--------------------------------------------------------------
void ofApp::setup(){
    ofSetDataPathRoot("../Resources/data/");
    ofSetEscapeQuitsApp(false);
    ofSetVerticalSync(true);
    ofToggleFullscreen();
    ofSetFrameRate(60);
    
    if(!showGui){
        ofHideCursor();
    }
    
    splash.load("Ambient-solid.png");
    calculator.setup();
}

void ofApp::afterSplashSetup(){
    isSplashVisible = false;
    
    baseFloatColor = converToFloatColor(resetColor);
    
    generateTheColors();
    
    centralMass.setBaseColor(baseColor);
    superFormula.setBaseColor(baseColor);
    
    depthOfField.setup(ofGetWidth(), ofGetHeight());
    depthOfField.setBlurAmount(0.9);
    depthOfField.setFocalDistance(20.0);
    
    setupSocketServer();
    setupOscSync();
    //    model.setup();
    
    glEnable(GL_POINT_SMOOTH);
    ofSetBackgroundColor(0);
    
    
    //    ofEnableLighting();
    ofEnableAlphaBlending();
    ofEnableSmoothing();
    
    fft.setup();
    fft.setNumFFTBins(256);
    fft.setNormalize(true);
    
    camera.setupPerspective();
    //    camera.setTarget( model.getModelPosition() );
    camera.setDistance(300);
    ofSetBackgroundColor(0,0,0);
    
    superFormula.setup();
    centralMass.setup();
    
    updateCentralMassColors();
    
    
    //    window = ofVec2f(ofGetWidth(), ofGetHeight());
    //    outliners.setup( ofVec3f(0, 0, 0) );
    
    //    flatPlane.set(ofGetWidth(), ofGetHeight(), 100, 100);
    //    setupAudioInput();
    
    setupGui();
}

void ofApp::updateCentralMassColors(){
    centralMass.ambientColor = colorPallete[0];
    centralMass.topColor = colorPallete[1];
    centralMass.backColor = colorPallete[2];
    centralMass.internalColor = colorPallete[0];
}

//--------------------------------------------------------------
void ofApp::update(){
    if(isSplashVisible){
        //splash is visible update nothing?
    }else{
        fft.update();
        fftLow = fft.getLowVal();
        fftMid = fft.getMidVal();
        fftHigh = fft.getHighVal();
        
        if(motionDetected && dofParam){
            countdownTrigger();
        }
        
        if(killGui){
            autoKiller--;
            if(autoKiller <= 0){
                autoKiller = 20;
                killGui = false;
                showGui = false;
            }
        }
        
        superFormula.segments.set( ofMap(getFftValue(), 0.0, 1.0, superFormula.getMinSegments(), superFormula.getNumSegments()) );
        
        centralMass.deformVal.set( ofMap(fftLow, 0.0, 1.0, 0.1, 1.5) );
        if(dofParam){
            //swim the depth of field
    //        depthOfField.setFocalDistance(ofMap(sin(ofGetElapsedTimef()*0.5),-1,1, 20, 150));
        }
        
        updateGui();
        superFormula.update();
        orbitCamera();
        outliners.update();
    //    model.update();
        
        updateFocalDistance();
        sync.update();
        
        if(dofParam){
            dofFocus.set( ofMap( (sin( ofGetElapsedTimef() * .9) * 100), -100.f, 100.f, dofFocus.getMin(), dofFocus.getMax()) );
    //        cout<<"MATHS "<< (sin( ofGetElapsedTimef() * .9) * 100) <<endl;
            
//            dofFocus -= .16;
    //        if(dofFocus.get() >= DOF_MAX){ dofFocus = 0; }
//            if(dofFocus.get() < DOF_MIN - 10){ dofFocus.set( DOF_MAX ); }
        }
    }
}

//--------------------------------------------------------------
void ofApp::draw(){
    if(isSplashVisible){
        ofSetBackgroundColor(254, 254, 239);
        ofSetColor(254, 254, 239, startOpacityVal );
        splash.draw((ofGetWidth() * 0.5 - ( (ofGetWidth()*0.6)*0.5  )), ( ofGetHeight()*0.5 - ( (ofGetWidth()/1.339)*0.6)*0.5) , ofGetWidth()*0.6, (ofGetWidth()/1.339)*0.6 );
        startOpacityVal -= 2;
        if(startOpacityVal <= 0){
            afterSplashSetup();
            isSplashVisible = false;
        }
    }else{
        ofEnableDepthTest();
        if(dofParam){
            depthOfField.begin();
    //        depthOfField.drawFocusAssist(0, 0);
        }
        
        rollCamera();
        ofPushMatrix();
            centralMass.draw();
    //        model.draw();
            ofRotateX(90);
            superFormula.draw();
        ofPopMatrix();
        cutCamera();
        
        if(dofParam){
            depthOfField.end();
            depthOfField.getFbo().draw(0, 0);
        }
        
        ofDisableDepthTest();
        //do everything before drawing the gui
        drawGui();
    }
}

void ofApp::rollCamera(){
    camera.begin();
}

void ofApp::cutCamera(){
    camera.end();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
    
    if(key == 'z'){
        showGui = !showGui;
        if(showGui){
            ofShowCursor();
        }else{
            ofHideCursor();
        }

    }
    
    if( key == 'l'){
        loadSettings();
    }
    
    if( key == 's' ){
        saveSettings();
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){
    if ( showGui && x < 250 ){
        camera.disableMouseInput();
    }else{
        camera.enableMouseInput();
    }
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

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

void ofApp::saveSettings(){
    fileDialogResult = ofSystemSaveDialog( "settings-"+ofToString( ofGetUnixTime() )+".xml", "Saving Preset" );
    if ( fileDialogResult.bSuccess ){
        gui.saveToFile( fileDialogResult.filePath );
    }
}

void ofApp::loadSettings(){
    fileDialogResult = ofSystemLoadDialog( "Loading Preset", true, "../Resources/data/settings/" );
    if ( fileDialogResult.bSuccess ){
        gui.loadFromFile( fileDialogResult.filePath );
    }
}

void ofApp::forceReset(){
//    loadDefaultSettings();
    gui.loadFromFile( "../Resources/data/settings/default_2.xml" );
}

void ofApp::loadDefaultSettings(){
    ofFile fileItem;
    string filePath = "../Resources/data/settings/default.xml";
    if( fileItem.doesFileExist( filePath ) ){
        gui.loadFromFile( filePath );
    }
}

void ofApp::countdownTrigger(){
    countDowner--;
    if(countDowner <= 0 && dofParam){
        dofParam.set(false);
        countDowner = COUNTDOWN;
        motionDetected = false;
    }
}
void ofApp::handleMotionData(const int & motion){
    if( motion >= motionThreshold){
//        dofRange.set( ofMap(motion, motionThreshold, 2000, dofRange.getMin(), dofRange.getMax() ) );
        superFormula.rotate.set( ofMap(motion, motionThreshold.get(), 2000, superFormula.getMinRotate(), superFormula.getMaxRotate() ));
    }
}

void ofApp::handleMotionColorData(const float & motion){
    float vArea = ofGetWidth() * ofGetHeight();
    float areaPec = ( motion * 100 )/ vArea;
    float mPerc = (motionThreshold.get() * 100) / motionThreshold.getMax();
    
    if( areaPec >= mPerc){
        superFormula.rotate.set( (areaPec * superFormula.getMaxRotate())/100 );
    }
}
//--------------------------------------------------------------
void ofApp::onConnect( ofxLibwebsockets::Event& args ){
//    cout<<"on connected"<<endl;
//    args.conn.send( paramGroup.toString() );
}

//--------------------------------------------------------------
void ofApp::onOpen( ofxLibwebsockets::Event& args ){
//    cout<<"new connection open"<<endl;
    messages.push_back("New connection from " + args.conn.getClientIP() + ", " + args.conn.getClientName() );
    args.conn.send( paramGroup.toString() );
}

//--------------------------------------------------------------
void ofApp::onClose( ofxLibwebsockets::Event& args ){
//    cout<<"on close"<<endl;
    messages.push_back("Connection closed");
}

//--------------------------------------------------------------
void ofApp::onIdle( ofxLibwebsockets::Event& args ){
//    cout<<"on idle"<<endl;
}

//--------------------------------------------------------------
void ofApp::onMessage( ofxLibwebsockets::Event& args ){
    
    
    // trace out string messages or JSON messages!
    if ( !args.json.isNull() ){
        
        if(args.json["node"] == "base_color"){
            baseColorParam.set( ofColor( args.json["value"][0].asInt(), args.json["value"][1].asInt(), args.json["value"][2].asInt() ) );
        }
        
        if(args.json["node"] == "gui-con" && !showGui){
            showGui = true;
            killGui = true;
        }
        
        if(args.json["node"] == "reset"){
            
            superFormula.reset();
            forceReset();
        }
        
        if(args.json["node"] == "color"){
//            ofLog(OF_LOG_NOTICE, ofToString(args.json["value"]) );
//            cout<<"SOME NEW MESSAGE ITEM "<<args.json["value"][0]<<"\n\n---------------------------------"<<endl;
            
            updateBaseColor(ofColor( args.json["value"][0].asInt(), args.json["value"][1].asInt(), args.json["value"][2].asInt() ));
        }
        
        if(args.json["node"] == "motion"){
            handleMotionData( args.json["value"].asInt() );
            motionDetected = true;
        }
        
        if( args.json["node"] == "motion_color"){
            handleMotionColorData( args.json["value"].asFloat());
        }
        
        if( args.json["node"] == "audio"){
//            updateAudioConverter( args.json["value"].asInt() );
            centralMass.areaAttenuation.set( ofMap( args.json["value"][0].asInt() , 0, 250, 0.5, 3.0  ) );
//            centralMass.radius.set( ofMap( args.json["value"][2].asInt() , 0, 250, centralMass.radius.getMin(), centralMass.radius.getMax()  ) );
        }
        
        if(args.json["node"] == "slider"){
            
            // paramGroup.add(superFormula.formulaParameters); 0
            // paramGroup.add(cameraGroup); 1
            // paramGroup.add(fftGroup); 2
            // paramGroup.add(centralMass.centerDeformGroup); 3
            
            if(args.json["vtype"] == "int"){
                if(args.json["group"].asInt() == 0){
                    superFormula.updateParameterItem( args.json["param"].asString(), args.json["value"].asInt());
                }
                
                if(args.json["group"].asInt() == 1){
//                    cameraGroup.getInt( args.json["param"].asString() ).set( args.json["value"].asInt());
                    motionThreshold.set( args.json["value"].asInt() );
                }
                
                if(args.json["group"].asInt() == 2){
                    fftGroup.getInt( args.json["param"].asString() ).set( args.json["value"].asInt());
                }
                
                if(args.json["group"].asInt() == 3){
//                    cout<<"int valuation"<<endl;
                    centralMass.updateParameterItem( args.json["param"].asString(), args.json["value"].asInt());
                }
                
                
            }
            
            if(args.json["vtype"] == "float"){
                
                if(args.json["group"].asInt() == 0){
                    superFormula.updateParameterItem( args.json["param"].asString(), args.json["value"].asFloat());
                }
                
                if(args.json["group"].asInt() == 1){
                    cameraGroup.getFloat( args.json["param"].asString() ).set( args.json["value"].asFloat());
                }
                
                if(args.json["group"].asInt() == 3){
                    
                    centralMass.updateParameterItem( args.json["param"].asString(), args.json["value"].asFloat());
                }
            }
        }
        
        if(args.json["node"] == "toggle"){
            if( args.json["param"].asString() == "Color Mode" ){
                superFormula.colorMode = args.json["value"].asBool();
            }
            
            if( args.json["param"].asString() == "Breathe" ){
                centralMass.doBreath = args.json["value"].asBool();
            }
            
            if( args.json["param"].asString() == "DOF" ){
                dofParam = args.json["value"].asBool();
            }
            
            if( args.json["param"].asString() == "Orbit" ){
                orbitCameraParam = args.json["value"].asBool();
            }
            
        }
        
        
//        cout<<"VALUES VALUEN: "<<args.json["node"]<<endl;
        messages.push_back("New JSON message: " + args.json.toStyledString() + " from " + args.conn.getClientName() );
    } else {
        messages.push_back("New message: " + args.message + " from " + args.conn.getClientName() );
    }
    
    // echo server = send message right back!
//    args.conn.send( args.message );
}

void ofApp::updateAudioConverter(const float & val){
    centralMass.areaAttenuation.set( ofMap(val, 0, 250, 0.5, 3.0  ) );
}

ofFloatColor ofApp::converToFloatColor(ofColor _col){
    float rVal = ofMap(_col.r, 0.f, 255.f, 0.0, 1.0);
    float gVal = ofMap(_col.g, 0.f, 255.f, 0.0, 1.0);
    float bVal = ofMap(_col.b, 0.f, 255.f, 0.0, 1.0);
    return ofFloatColor(rVal, gVal, bVal);
}
//--------------------------------------------------------------
void ofApp::onBroadcast( ofxLibwebsockets::Event& args ){
//    cout<<"got broadcast "<<args.message<<endl;
}

void ofApp::orbitCameraToggled(bool & orbitCameraPosition){
    cameraOrbitRadius = camera.getDistance();
//    cameraOrbitPosition = camera.getOrientationEuler();
//    cameraOrbitPosition = camera.getPosition();
    cameraOrbitPosition = ofVec3f(0, 0, 0);
}

void ofApp::cameraDollyChanged(float & dollyVal){
    if( !orbitCameraParam.get()){
    //    camera.dolly(0);
        camera.reset();
        camera.dolly(dollyVal);

    }
}

void ofApp::baseColorParamChanged(ofColor & baseColorVal){
    updateBaseColor( baseColorVal );
}
