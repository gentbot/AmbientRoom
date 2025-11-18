//
//  SuperFormula.cpp
//  AmbientRoom
//
//  Created by Duran on 9/6/17.
//
//

#include "SuperFormula.hpp"
void SuperFormula::reset(){
    //RESET ALL VALUES TO FACTORY DEFAULTS
//    mode = 0;
//    //colorMode = 1;
//    radius = 1;
//    concave = 1;
//    cohesion = 1;
//    segments = 1;
//    spread = 1;
//    rounding = 5;
//    animationSpeed = 5;
//    rotation = 0.2;
    pauseUpdateDraw = true;
    mesh.clearTexCoords();
    mesh.clearColors();
    mesh.clearVertices();
    mesh.clear();
    resetMeshDisplayStructure();
    calculateMeshColors();
    pauseUpdateDraw = false;
}

void SuperFormula::createMeshDisplayStructure(){
    /*
     Initialize mesh
     */
    
    texRes = ceil(sqrt(vertexNumber));
    halfRes = texRes * 0.5;
    
    for (int i = 0; i < texRes; i++) {
        for (int j = 0; j < texRes; j++) {
            
            int index = i * texRes + j;
            
            mesh.addVertex(ofVec3f(0, 0, 0));
            mesh.addTexCoord(ofVec2f(i, j));
            mesh.addColor(ofFloatColor(1.0, 1.0, 1.0, 1.0));
        }
    }
    
    /*
     Add Indexes to mesh of Particle
     */
    vector<int> lastRow;
    for (int x = 0; x < texRes; x++) {
        for (int y = 0; y < texRes-1; y++) {
            if (x == texRes - 1) {
                int idx1 = x*texRes+y;
                int idx2 = x*texRes+y+1;
                int idx3 = y+1;
                int idx4 = y;
                mesh.addTriangle(idx1, idx2, idx3);
                mesh.addTriangle(idx1, idx3, idx4);
            } else {
                int idx1 = x*texRes+y;
                int idx2 = x*texRes+y+1;
                int idx3 = (x+1)*texRes+y+1;
                int idx4 = (x+1)*texRes+y;
                mesh.addTriangle(idx1, idx2, idx3);
                mesh.addTriangle(idx1, idx3, idx4);
                if (y == texRes-2) {
                    lastRow.push_back(idx2);
                }
            }
        }
    }
    int lastVertex = mesh.getNumVertices() - 1;
    for (int i = 0; i<lastRow.size()-1; i++) {
        mesh.addTriangle(lastRow[i], lastRow[i+1], lastVertex);
        mesh.addTriangle(0, lastRow[i]+1, lastRow[i+1]+1);
    }
    mesh.addTriangle(lastRow[lastRow.size()-1], lastRow[0], lastVertex);
    
    /*
     setup PingPong
     */
    pingPong.allocate(texRes, texRes, GL_RGBA32F, 1);
    
    float * positions = new float[texRes * texRes * 4];
    for (int x = 0; x < texRes; x++) {
        for (int y = 0; y < texRes; y++) {
            int index = y * texRes + x;
            positions[index * 4 + 0] = 0;
            positions[index * 4 + 1] = 0;
            positions[index * 4 + 2] = 0;
            positions[index * 4 + 3] = 0;
        }
    }
    pingPong.src->getTexture(0).loadData(positions, texRes, texRes, GL_RGBA);
    delete [] positions;
    
    stepX = 2.0*PI / texRes;
    stepY = PI / texRes;
}

void SuperFormula::resetMeshDisplayStructure(){
    /*
     Initialize mesh
     */
    
    texRes = ceil(sqrt(vertexNumber));
    halfRes = texRes * 0.5;
    
    for (int i = 0; i < texRes; i++) {
        for (int j = 0; j < texRes; j++) {
            
            int index = i * texRes + j;
            
            mesh.addVertex(ofVec3f(0, 0, 0));
            mesh.addTexCoord(ofVec2f(i, j));
            mesh.addColor(ofFloatColor(1.0, 1.0, 1.0, 1.0));
        }
    }
    
    /*
     Add Indexes to mesh of Particle
     */
    vector<int> lastRow;
    for (int x = 0; x < texRes; x++) {
        for (int y = 0; y < texRes-1; y++) {
            if (x == texRes - 1) {
                int idx1 = x*texRes+y;
                int idx2 = x*texRes+y+1;
                int idx3 = y+1;
                int idx4 = y;
                mesh.addTriangle(idx1, idx2, idx3);
                mesh.addTriangle(idx1, idx3, idx4);
            } else {
                int idx1 = x*texRes+y;
                int idx2 = x*texRes+y+1;
                int idx3 = (x+1)*texRes+y+1;
                int idx4 = (x+1)*texRes+y;
                mesh.addTriangle(idx1, idx2, idx3);
                mesh.addTriangle(idx1, idx3, idx4);
                if (y == texRes-2) {
                    lastRow.push_back(idx2);
                }
            }
        }
    }
    int lastVertex = mesh.getNumVertices() - 1;
    for (int i = 0; i<lastRow.size()-1; i++) {
        mesh.addTriangle(lastRow[i], lastRow[i+1], lastVertex);
        mesh.addTriangle(0, lastRow[i]+1, lastRow[i+1]+1);
    }
    mesh.addTriangle(lastRow[lastRow.size()-1], lastRow[0], lastVertex);
    
}

void SuperFormula::setFps(){
    fps.set( ofToString( ofGetFrameRate() ) );
//    fps.set("fps", ofToString( ofGetFrameRate() ));
}

void SuperFormula::setGlShadeModel(){
    switch (shaderMode.get()) {
        default:
        case 0:
            glShadeModel(GL_FLAT);
            break;
        case 1:
            glShadeModel(GL_SMOOTH);
            break;
        case 2:
            glShadeModel( GL_TRIANGLES );
            break;
        case 3:
            glShadeModel(GL_FILL);
            break;
        case 4:
            glShadeModel(GL_FOG);
            break;
    }
}

void SuperFormula::setGlDrawMode(){
    switch (drawMode) {
        default:
        case 0:
            mesh.setMode(OF_PRIMITIVE_LINES);
            break;
        case 1:
            mesh.setMode(OF_PRIMITIVE_POINTS);
            
            break;
        case 2:
            mesh.setMode(OF_PRIMITIVE_TRIANGLES);
            break;
        case 3:
            mesh.setMode( OF_PRIMITIVE_LINE_LOOP );
            break;
    }
}

void SuperFormula::setup(){
    formulaParameters.setName("FORMULATED");
    shapeParameters.setName("Shape Parameters");
    shapeParameters.add(animationSpeed.set("Animate",15, 1, 15 ));
    shapeParameters.add(rotate.set("Rotate", 0.1, ROTATE_MIN, ROTATE_MAX ));
    shapeParameters.add(radius.set("Radius",ofRandom(1, 5), 1, 5 ));
    shapeParameters.add(concave.set("Concave",4.5, 1.6, 5 ));
    shapeParameters.add(segments.set("Segments",ofRandom(MIN_SEGMENTS, MAX_SEGMENTS), MIN_SEGMENTS, MAX_SEGMENTS ));
    shapeParameters.add(cohesion.set("Cohesion",1, 1.f, 5.f ));
    shapeParameters.add(spread.set("Spread",1, 1.f, 5.f ));
    shapeParameters.add(rounding.set("Rounding",1, 1.f, 5.f ));
    shapeParameters.add(calculator.randomSeed.set("Formula seed", calculator.getCalcMin(), calculator.getCalcMin(), calculator.getCalcMax()));
    
    colorParameters.setName("Color Mode Parameters");
    colorParameters.add( colorMode.set("Color Mode", true));
    
    drawParameters.setName("D Mode Parameters");
    drawParameters.add( drawMode.set("Draw Mode", 0, 0, 3));
    drawParameters.add( shaderMode.set("Shader Mode", 0, 0, 5));
    
    
    fpsParameters.setName("Frames Per Second");
    fpsParameters.add(fps);
    formulaParameters.add(fpsParameters);
    formulaParameters.add(shapeParameters);
    formulaParameters.add(colorParameters);
    formulaParameters.add(drawParameters);
    
    shaderMode.addListener(this, &SuperFormula::glModeChanged);
    drawMode.addListener(this, &SuperFormula::glDrawModeChanged);
    colorMode.addListener(this, &SuperFormula::colorModeChanged);
    
    /*
     Shader
     */
    updatePosition.load("", "shader/superformula_updatePosition.frag");
    render.load("shader/superformula.vert", "shader/superformula.frag");
    
    createMeshDisplayStructure();
    
    setGlShadeModel();
    setGlDrawMode();
    ofEnablePointSprites();
    calculateMeshColors();
}

void SuperFormula::update(){
    if(pauseUpdateDraw){ return;}
    setFps();
    incrementSegments = calculator.calculateChangeAmount(incrementSegments, segments);
    pingPong.dst->begin();
    updatePosition.begin();
    updatePosition.setUniformTexture("u_positionsTex", pingPong.src->getTexture(0), 0);
    updatePosition.setUniform1f("stepX", stepX);
    updatePosition.setUniform1f("stepY", stepY);
    updatePosition.setUniform1f("smoothing", animationSpeed);
    updatePosition.setUniform1f("a", radius);
    updatePosition.setUniform1f("b", concave);
//    updatePosition.setUniform1f("m", segments);
    updatePosition.setUniform1f("m", incrementSegments);
    updatePosition.setUniform1f("n1", cohesion);
    updatePosition.setUniform1f("n2", spread);
    updatePosition.setUniform1f("n3", rounding);
    pingPong.src->draw(0, 0);
    updatePosition.end();
    pingPong.dst->end();
    
    pingPong.swap();
    
    for(int i = 0; i < colorContainer.size(); i++){
        mesh.setColor(i, colorContainer[i]);
    }
    
    degree += rotate.get();
    if (degree > 360) {
        degree -= 360;
    }else if( degree < 0){
        degree += 360;
    }
}

void SuperFormula::draw(){
    if(pauseUpdateDraw){ return;}
    ofPushStyle();
    glPointSize(3);
    
    ofRotate(degree);
    render.begin();
    render.setUniformTexture("u_positionsTex", pingPong.src->getTexture(0), 0);
    mesh.draw();

    render.end();
    ofPopStyle();
}

void SuperFormula::calculateMeshColors(){
    colorContainer.clear();
    if(colorMode){
        colorIndexCounter = 0;
        for (int x = 0; x < texRes; x++) {
            for (int y = 0; y < texRes; y++) {
                incrementColorIndexCounter(y);
                int index = y*texRes+x;
                colorContainer.push_back( ofColor( ofMap(abs(y-halfRes), 0, halfRes, 0, 255), ofMap(abs(x-halfRes), 0, halfRes, 0, 255), baseColor.b) );
//                colorContainer.push_back( ofColor( ofMap(abs(y-halfRes), 0, halfRes, 0, analogue[colorIndexCounter].r), ofMap(abs(x-halfRes), 0, halfRes, 0, analogue[colorIndexCounter].g), analogue[colorIndexCounter].b) );
                //mesh.setColor(index, ofColor( ofMap(abs(y-halfRes), 0, halfRes, 0, analogue[colorIndexCounter].r), ofMap(abs(x-halfRes), 0, halfRes, 0, analogue[colorIndexCounter].g), analogue[colorIndexCounter].b));
                //                    mesh.setColor(index, analogue[colorIndexCounter]);
                
                
            }
        }

    }else{
        for (int x = 0; x < texRes; x++) {
            for (int y = 0; y < texRes; y++) {
                int index = y*texRes+x;
                colorContainer.push_back( ofFloatColor(ofMap(y, 0, 2, 0.0, 0.40), ofMap(x, 0, 2, 0.0, 0.20), ofMap(y%2, 0, 2, 0.0, 0.50)) );
                //mesh.setColor(index, ofFloatColor(ofMap(y%3, 0, 2, 0.0, 1.0)));
            }
        }
    }
}

float SuperFormula::getNumSegments(){
    return MAX_SEGMENTS;
}

float SuperFormula::getMinSegments(){
    return MIN_SEGMENTS;
}

float SuperFormula::getMinRotate(){
    return ROTATE_MIN;
}

float SuperFormula::getMaxRotate(){
    return ROTATE_MAX;
}

void SuperFormula::setBaseColor(ofColor base){
    baseColor = base;
    analogue.setBaseColor(baseColor);
    analogue.generateComplementaryTriad();
    calculateMeshColors();
}

void SuperFormula::incrementColorIndexCounter(int val){
    if( colorIndexCounter <= -1 || colorIndexCounter >= analogue.size()){
        countUp = !countUp;
    }
    
    double dblVal = ceil( (double)texRes/analogue.size());
    int userNumb = (int)ceil( dblVal );

    
    //if(val % swatchNumber == 0){
    if(val % userNumb == 0){
        colorIndexCounter = ( countUp )? (colorIndexCounter + 1) : (colorIndexCounter - 1);
    }
    
//    cout<<"TEX RES "<< texRes <<endl;
    
    if(colorIndexCounter >= analogue.size()){
        colorIndexCounter = 0;
    }
    
}

void SuperFormula::glModeChanged(int & modeVal){
    setGlShadeModel();
}

void SuperFormula::glDrawModeChanged(int & drawVal){
    setGlDrawMode();
}

void SuperFormula::colorModeChanged(bool & colorVal){
    calculateMeshColors();
}

void SuperFormula::updateParameterItem(string _name, int _value){
//    formulaParameters.add(shapeParameters);
//    formulaParameters.add(drawParameters);
    cout<<"CHANGE "<<_name<<" TO "<<_value<<endl;
    
//    if( shapeParameters.getInt(_name).getName() == _name ){
    if(_name == "Draw Mode"){
        drawMode.set( _value );
    }
    
//    if( drawParameters.getInt(_name).getName() == _name ){
    if(_name == "Shader Mode"){
//        shapeParameters.getInt( _name ).set( _value );
        shaderMode.set( _value );
    }
}

void SuperFormula::updateParameterItem(string _name, float _value){
    shapeParameters.getFloat( _name ).set( _value );
}
