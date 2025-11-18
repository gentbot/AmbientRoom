//
//  ModelDisplay.cpp
//  AmbientRoom
//
//  Created by Duran on 9/16/17.
//
//

#include "ModelDisplay.hpp"
void ModelDisplay::loadModelFromFile(){
    if( currentModelindex != skullIndex ){
        ofVec4f &r = rotationVals[skullIndex];
        ofVec3f &p = positionVals[skullIndex];
        
        model.loadModel( modelPaths[skullIndex] );
        model.setScale(0.12, 0.12, 0.12);
       
        model.setPosition(p.x, p.y, p.z);
        model.setRotation(1, r.x, r.y, r.z, r.w );
        
//        cout << model.getAnimationCount() <<" ANIMATION COUNT"<<endl;
//        ofLoadImage(texture, texturePaths[skullIndex]);
        currentModelindex = skullIndex;
        
//        updateLightPositions();
    }
}

void ModelDisplay::setupLights(){
    ofSetSmoothLighting(true);
    
    directionalLight.setSpotConcentration(2);
    ambient.setAreaLight(ofGetWidth(), ofGetHeight());
    
    // size of the cone of emitted light, angle between light axis and side of cone //
    // angle range between 0 - 90 in degrees //
    spotLight.setSpotlightCutOff( 40 );
    
    // rate of falloff, illumitation decreases as the angle from the cone axis increases //
    // range 0 - 128, zero is even illumination, 128 is max falloff //
    spotLight.setSpotConcentration( 120 );
    
    spotLight.setSpotlight();
    directionalLight.setDirectional();
    
//    setLightColors();
}

void ModelDisplay::updateLightPositions(){
    spotLight.lookAt( model.getPosition() );
}

void ModelDisplay::setLightColors() {
    spotLight.setSpecularColor( ofColor(specularColor) );
    spotLight.setDiffuseColor( ofColor(diffuseColor) );
    spotLight.setAmbientColor( ofColor(ambientColor) );
    
    directionalLight.setSpecularColor( ofColor(specularColor) );
    directionalLight.setDiffuseColor( ofColor( diffuseColor ) );
    directionalLight.setAmbientColor( ofColor( ambientColor) );
    
    ambient.setAmbientColor( ofColor(ambientColor) );
    
}

void ModelDisplay::enableLights(){
    ofEnableLighting();
    
    if(useAmbient){
        ambient.enable();
    }
    
    if(useDirectional){
        directionalLight.enable();
    }
    
    if(useSpot){
        spotLight.enable();
    }
}

void ModelDisplay::disableLights(){
    if(useSpot){
        spotLight.disable();
    }
    
    if(useDirectional){
        directionalLight.disable();
    }
    
    if(useAmbient){
        ambient.disable();
    }
    
    ofDisableLighting();
}

void ModelDisplay::setup(){
    loadModel.setName("Mesh Loader");
    loadModel.add(skullIndex.set("Model", 2, 0, modelPaths.size()-1 ));
    
    lightColors.setName("LIGHTS");
    lightColors.add(useAmbient.set("Use ambient light", true));
    lightColors.add(useDirectional.set("Use directions light", true));
    lightColors.add(useSpot.set("Use Spot light", true));
    
    lightColors.add(specularColor.set("Specular", ofColor(0),ofColor(0,0),ofColor(255)));
    lightColors.add(ambientColor.set("Ambient", ofColor(0),ofColor(0,0),ofColor(255)));
    lightColors.add(diffuseColor.set("Diffuse", ofColor(0),ofColor(0,0),ofColor(255)));
//    lightColors.add(specularColor.set("Specular", 0, 0, 255));
//    lightColors.add(ambientColor.set("Ambient", 0, 0, 255));
//    lightColors.add(diffuseColor.set("Diffuse", 0, 0, 255));
    
    lightPosition.setName("Lighting Position");
    lightPosition.add(angle.set("Angle",0, 0, 360 ));
    lightPosition.add(xRot.set("x rotation",0, 0, 1 ));
    lightPosition.add(yRot.set("y rotation",0, 0, 1 ));
    lightPosition.add(zRot.set("z rotation",0, 0, 1));
    lightPosition.add(xPos.set("x pos",0, -1000, 1000 ));
    lightPosition.add(yPos.set("y pos",31, -1000, 1000 ));
    lightPosition.add(zPos.set("z pos",271, -1000, 1000));

    modelParameters.setName("Model Parameters");
    modelParameters.add(loadModel);
    modelParameters.add(lightColors);
    modelParameters.add(lightPosition);
    
    specularColor.addListener(this, &ModelDisplay::specularColorChanged);
    ambientColor.addListener(this, &ModelDisplay::ambientColorChanged);
    diffuseColor.addListener(this, &ModelDisplay::diffuseColorChanged);
    
    setupLights();
    loadModelFromFile();
    model.enableColors();
    model.enableMaterials();
    model.enableTextures();
}

void ModelDisplay::update(){
    loadModelFromFile();
    spotLight.setPosition(xPos, yPos, zPos);
//    spotLight.rotate(angle, xRot, yRot, zRot);
}

void ModelDisplay::draw(){
    
    
    enableLights();
    model.drawFaces();
//    model.draw(OF_MESH_FILL);
//    model.draw(OF_MESH_POINTS);
//    model.draw(OF_MESH_WIREFRAME);
  
    disableLights();
//    spotLight.draw();
//    directionalLight.draw();
//    ambient.draw();
}

void ModelDisplay::ambientColorChanged(ofColor & ambientColor){
    spotLight.setAmbientColor( ambientColor );
    directionalLight.setAmbientColor( ambientColor );
    ambient.setAmbientColor( ambientColor );
}

void ModelDisplay::diffuseColorChanged(ofColor & diffuseColor){
    spotLight.setDiffuseColor( diffuseColor );
    directionalLight.setDiffuseColor( diffuseColor  );
}

void ModelDisplay::specularColorChanged(ofColor & specularColor){
    spotLight.setSpecularColor( specularColor );
    directionalLight.setSpecularColor( specularColor );
}

ofVec3f ModelDisplay::getModelPosition(){
    return model.getPosition();
}
