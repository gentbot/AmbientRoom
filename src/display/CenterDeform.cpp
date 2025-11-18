//
//  CenterDeform.cpp
//  AmbientRoom
//
//  Created by Duran Rose on 9/20/17.
//
//

#include "CenterDeform.hpp"
void CenterDeform::setupLights(){
    // size of the cone of emitted light, angle between light axis and side of cone //
    // angle range between 0 - 90 in degrees //
    //setSpotlightCutOff
    
    // rate of falloff, illumitation decreases as the angle from the cone axis increases //
    // range 0 - 128, zero is even illumination, 128 is max falloff //
    // setSpotConcentration
    
    
    
    bigTopLight.setAreaLight(900, 900);
    backLight.setAreaLight(400, 400);
    topLight.setAreaLight(400, 400);
    
    internalLight.setPointLight();
    ambientLight.setAreaLight(400, 400);
    
    ofVec3f sPos = surface.getPosition();
    topLight.rotate(-45, 1, 0, 0);
    bigTopLight.rotate(-90, 1, 0, 0);
    
    moveLights();
    
//    bigTopLight.setAttenuation(0 ,0.0001,0.000001);
    topLight.setAttenuation(areaAttenuation,0.0001,0.0001);
    backLight.setAttenuation(areaAttenuation,0.0001,0.0001);
    ambientLight.setAttenuation(areaAttenuation,0.0001,0.0001);
    internalLight.setAttenuation(areaAttenuation*0.5,0.0001,0.0001);
}

void CenterDeform::drawLights(){
    if(drawLightToggle){
        backLight.draw();
        topLight.draw();
        ambientLight.draw();
//        bigTopLight.draw();
    }
}

void CenterDeform::setup(){
    centerDeformGroup.setName("Central Mass");
    colorGroup.setName("Color Gropuen");
    shapeGroup.setName("Center Params");
    toggleGroup.setName("Deform Toggles");
    
//    lightPosition.set("Light Position", ofVec3f(0), ofVec3f(-ofGetWidth()), ofVec3f(ofGetWidth()));
    
    colorGroup.add( backColor.set("Back color",ofColor(0),ofColor(0,0),ofColor(255)) );
    colorGroup.add( topColor.set("Top color",ofColor(0),ofColor(0,0),ofColor(255)) );
    colorGroup.add( internalColor.set("Internal color",ofColor(0),ofColor(0,0),ofColor(255)) );
    colorGroup.add( ambientColor.set("Ambient color",ofColor(0),ofColor(0,0),ofColor(255)) );
    
    colorGroup.add( areaAttenuation.set("Attenuation", 1.f, 0.0, 3.0));
//    colorGroup.add( lightPosition.set(ofVec3f(0)) );
    
    shapeGroup.add( doBreath.set("Breathe", true) );
    shapeGroup.add( radius.set("Center Radius", (ofGetWindowHeight() * 0.05), (ofGetWindowHeight() * 0.05), (ofGetWindowHeight() * 0.13) ));
    shapeGroup.add( deformFreq.set("Deform Freq", ofRandom(1, 10), 1, 10));
    shapeGroup.add( deformVal.set("Deform Act", ofRandom(0.1, 1.5), 0, 1.5));
    shapeGroup.add(calculator.randomSeed.set("Central seed ", calculator.getCalcMin(), calculator.getCalcMin(), calculator.getCalcMax()));
    
    toggleGroup.add( deformer.set("Shiver", true));
    toggleGroup.add( drawLightToggle.set("Show Lights", true));
//    toggleGroup.add( displace.set("GL Displace", false));
    
    centerDeformGroup.add(toggleGroup);
    centerDeformGroup.add(colorGroup);
    centerDeformGroup.add(shapeGroup);
    
    
    radius.addListener(this, &CenterDeform::radiusChanged);
    areaAttenuation.addListener(this, &CenterDeform::attenuationChanged);
    
    ambientColor.addListener(this, &CenterDeform::ambientColorChanged);
    internalColor.addListener(this, &CenterDeform::internalColorChanged);
    backColor.addListener(this, &CenterDeform::backColorChanged);
    topColor.addListener(this, &CenterDeform::topColorChanged);
    
//    lightPosition.addListener(this, &CenterDeform::lightPositionChanged);
//    deformFreq.addListener(this, &CenterDeform::deformChanged); //this is turned off on purpose
    
    surface.setResolution( SURFACE_RESOLUTION );
    surfaceVector = surface.getMesh().getVertices();
    
    setupLights();
    
    materialPlane.setAmbientColor(ofFloatColor(0.1,0.1,0.1,1.0));
    materialPlane.setDiffuseColor(ofFloatColor(0.8,0.8,0.8,1.0));
    materialPlane.setSpecularColor(ofFloatColor(0.8,0.8,0.8,1.0));
    materialPlane.setShininess(20);
    
//    loadShaders();
    
}

void CenterDeform::update(){
    updateLightColors();
    deformLoop();
    
    if( radiCha ){
        surface.setRadius(radius.get());
        moveLights();
        radiCha = false;
    }
    
    float lat = 0.0;//5 * ( ofGetElapsedTimef() * 0.5);
    float lon = 360 * ( ofGetElapsedTimef() * 0.08);
    ofVec3f position = lightPosition.get();
    
    backLight.orbit(lon, lat, position.z - (radius * MOVE_RATIO ), surface);
    ambientLight.orbit(lon, lat, position.z + (radius * MOVE_RATIO ) ,surface);
    topLight.orbit(lat, lon, position.y - (radius * MOVE_RATIO ), surface);
    
    if(doBreath){
        deformFreq.set( ofMap( (cos( ofGetElapsedTimef() * .4) * 100), -100.f, 100.f, 1.5, 9.5) );
    }
}

void CenterDeform::draw(){
    update();
    
    enableLights();
    materialPlane.begin();
//    startShaderDraw();
    surface.draw();
//    endShaderDraw();
    materialPlane.end();
    disableLights();
    
    drawLights();
}

void CenterDeform::enableLights(){
    ofEnableLighting();
    ambientLight.enable();
    backLight.enable();
    topLight.enable();
    internalLight.enable();
//    bigTopLight.enable();
}

void CenterDeform::disableLights(){
    ambientLight.disable();
    backLight.disable();
    topLight.disable();
    internalLight.disable();
//    bigTopLight.disable();
    ofDisableLighting();
}

void CenterDeform::deformLoop(){
    if(deformer){
        vector<ofPoint> &vertices = surface.getMesh().getVertices();
        //    ofLog(OF_LOG_NOTICE, ofToString(vertices.size()));
        int vSize = vertices.size();
        
        int lowClip = (int)(vSize * 0.3333);
        int midClip = (int)(vSize * 0.666666);
        
        float theIncDef = 0.0;
        incrementDeform = calculator.calculateChangeAmount(incrementDeform, deformVal);
        largest = 0;
        for (int i=0; i<vSize; i++) {
            
            ofPoint v = surfaceVector[i];
            v.normalize();
            float sx = (sin( v.x * deformFreq ));
            float sy = (cos( v.y * deformFreq ));
            float sz = (sin( v.z * deformFreq ));
//            theIncDef = deformVal;
            
            v.x += (sx * sy * incrementDeform);
            v.y += (sy * sz * incrementDeform);
            v.z += (sz * sy * incrementDeform);
            
            v *= radius;//calculateChangeAmount(incRadius, radius);
            
            if( v.x > largest){
                largest = v.x;// * 0.001;
            }
            vertices[i] = v;
        }
    }
}

void CenterDeform::ambientColorChanged( ofColor & lightsColor){
//    ambientLight.setAmbientColor( ambientColor.get() );
//    ambientLight.setDiffuseColor( ambientColor.get() );
//    ambientLight.setSpecularColor( ambientColor.get() );
    lightItUp = true;
}

void CenterDeform::internalColorChanged( ofColor & lightsColor){
//    internalLight.setAmbientColor( internalColor.get() );
//    internalLight.setDiffuseColor( internalColor.get() );
//    internalLight.setSpecularColor( internalColor.get() );
    
    lightItUp = true;
}


void CenterDeform::backColorChanged( ofColor & lightsColor){
//    backLight.setAmbientColor( backColor.get() );
//    backLight.setDiffuseColor( backColor.get() );
//    backLight.setSpecularColor( backColor.get() );
    lightItUp = true;
}


void CenterDeform::topColorChanged( ofColor & lightsColor){
//    topLight.setAmbientColor( topColor.get() );
//    topLight.setDiffuseColor( topColor.get() );
//    topLight.setSpecularColor( topColor.get() );
    lightItUp = true;
}


void CenterDeform::updateLightColors(){
    if(lightItUp){
        ambientLight.setAmbientColor( ambientColor.get() );
        ambientLight.setDiffuseColor( ambientColor.get() );
        ambientLight.setSpecularColor( ambientColor.get() );
        
        internalLight.setAmbientColor( internalColor.get() );
        internalLight.setDiffuseColor( internalColor.get() );
        internalLight.setSpecularColor( internalColor.get() );
        
        backLight.setAmbientColor( backColor.get() );
        backLight.setDiffuseColor( backColor.get() );
        backLight.setSpecularColor( backColor.get() );
        
        topLight.setAmbientColor( topColor.get() );
        topLight.setDiffuseColor( topColor.get() );
        topLight.setSpecularColor( topColor.get() );
        
        lightItUp = false;
    }
    
    if(atentive){
//        bigTopLight.setAttenuation(areaAttenuation,0.0001,0.0001);
        topLight.setAttenuation(areaAttenuation.get(),0.0001,0.0001);
        backLight.setAttenuation(areaAttenuation.get(),0.0001,0.0001);
        ambientLight.setAttenuation(areaAttenuation.get(),0.0001,0.0001);
        
        internalLight.setAttenuation(areaAttenuation.get()*0.5,0.0001,0.0001);
        atentive = false;
    }
}

void CenterDeform::radiusChanged(float & radiusUpdate){
    radiCha = true;
//    surface.setRadius(radiusUpdate);
//    moveLights();
}

void CenterDeform::deformChanged(float &deformAmount){
    deformLoop();
}

void CenterDeform::lightPositionChanged(ofVec3f &position){
    moveLights();
//    cout<<"OUTED "<<position<<endl;
}

void CenterDeform::attenuationChanged(float & atten){
    atentive = true;
}

void CenterDeform::moveLights(){
    ofVec3f position = lightPosition.get();
    
//    backLight.setPosition(position.x, position.y, position.z - (radius * MOVE_RATIO ));
//    topLight.setPosition(position.x, position.y - (radius * MOVE_RATIO ), position.z);
//    ambientLight.setPosition(position.x, position.y, position.z + (radius * MOVE_RATIO ));
    
    bigTopLight.setPosition(position.x, position.y - (radius * MOVE_RATIO ), position.z);
}

void CenterDeform::setBaseColor(const ofColor& base){
    baseColor = base;
//    analogue.setBaseColor(baseColor);
//    analogue.generateAnalogous();
    primeColor = baseColor;
}

ofFloatColor CenterDeform::converToFloatColor(ofColor _col){
    float rVal = ofMap(_col.r, 0.f, 255.f, 0.0, 1.0);
    float gVal = ofMap(_col.g, 0.f, 255.f, 0.0, 1.0);
    float bVal = ofMap(_col.b, 0.f, 255.f, 0.0, 1.0);
    cout<<"color"<<ofFloatColor(rVal, gVal, bVal)<<endl;
    return ofFloatColor(rVal, gVal, bVal, 1.0);
}

void CenterDeform::loadShaders(){
    #ifdef TARGET_OPENGLES
//        shader.load("shaders_gles/noise_save.vert","shaders_gles/noise_save.frag");
                shader.load("shaders_gles/noise.vert","shaders_gles/noise.frag");
    #else
        if(ofIsGLProgrammableRenderer()){
//            shader.load("shaders_gl3/noise_save.vert", "shaders_gl3/noise_save.frag");
                        shader.load("shaders_gl3/noise.vert", "shaders_gl3/noise.frag");
        }else{
//            shader.load("shaders/noise_save.vert", "shaders/noise_save.frag");
                        shader.load("shaders/noise.vert", "shaders/noise.frag");
        }
    #endif
}

void CenterDeform::startShaderDraw(){
    if( displace ){
//        ofSetColor( ofColor(incRed, incGreen, incBlue));
        shader.begin();
        //we want to pass in some varrying values to animate our type / color
        //        shader.setUniform1f("timeValX", ofGetElapsedTimef() * 0.1 );
        //        shader.setUniform1f("timeValY", -ofGetElapsedTimef() * 0.18 );
        shader.setUniform1f("timeValX", ofGetElapsedTimef() * 0.14 );
        shader.setUniform1f("timeValY", -ofGetElapsedTimef() * 0.5 );
        shader.setUniform1f("time", ofGetElapsedTimef());
        
        //we also pass in the mouse position
        //we have to transform the coords to what the shader is expecting which is 0,0 in the center and y axis flipped.
//        shader.setUniform2f("mouse", ofMap(deformVal.get(), 0, 1, 0, ofGetWidth()*0.5), -ofMap(deformVal.get(), 0, 1, 0, ofGetWidth()*0.5) );
        shader.setUniform2f("mouse", 0, 0 );
        shader.setUniform3f("rgbVal", ofVec3f(baseColor.r, baseColor.g, baseColor.b));
        shader.setUniform1f("blurAmnt", 0);
        //        shader.setUniform2f("mouse", ofGetWidth() * 0.5, ofGetHeight() * 0.5 );
    }
}

void CenterDeform::endShaderDraw(){
    if(displace){
        shader.end();
    }
}

void CenterDeform::updateParameterItem(string _name, int _value){
    
//    centerDeformGroup.add(colorGroup);
//    centerDeformGroup.add(shapeGroup);
    
    if( shapeGroup.getInt(_name).getName() == _name ){
        shapeGroup.getInt( _name ).set( _value );
    }
}

void CenterDeform::updateParameterItem(string _name, float _value){
    cout<<"ENTER THE ZONE"<<endl;
//    if( colorGroup.getFloat(_name).getName() == _name ){
//        cout<<"IN IT"<<endl;
//        colorGroup.getFloat( _name ).set( _value );
//    }
//    
//    if( shapeGroup.getFloat(_name).getName() == _name ){
//        cout<<"WIN IT"<<endl;
//        shapeGroup.getFloat( _name ).set( _value );
//    }
    
    if(_name == "Center Radius"){
        radius.set( _value );
    }
    
    if(_name == "Central Seed"){
        calculator.randomSeed.set( _value);
    }
    
    if(_name == "Attenuation"){
        areaAttenuation.set( _value );
    }
    
}
