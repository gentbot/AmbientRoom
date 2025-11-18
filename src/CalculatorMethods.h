//
//  CalculatorMethods.h
//  AmbientRoom
//
//  Created by Duran on 10/1/17.
//
//

#ifndef CalculatorMethods_h
#define CalculatorMethods_h

#define CALC_MIN 0.01
#define CALC_MAX 0.5

class CalculatorMethods {
public:
    float seed = 0.4;
    ofParameter<float> randomSeed;
    float lockedValue = 0.0;
    
    float getCalcMin(){
        return CALC_MIN;
    }
    
    float getCalcMax(){
        return CALC_MAX;
    }
    
    void setup(){
        randomSeed.set("RS", 1, CALC_MIN, CALC_MAX);
    }
    
    float calculateChangeAmount( float changeValue, float lockedValue){
        
        float calculatedValue = changeValue;
        if( calculatedValue < lockedValue ){
            calculatedValue += randomSeed.get();
            
            if( calculatedValue >= lockedValue ){
                calculatedValue = lockedValue;
            }
            
        }else if( calculatedValue > lockedValue){
            calculatedValue -= randomSeed.get();
            
            if( calculatedValue <= lockedValue ){
                calculatedValue = lockedValue;
            }
        }
        
        return calculatedValue;
    }
    
    float calculateChangeAmount( float changeValue, float lockedValue, float mili ){
        
        float seedMili = randomSeed.get() * mili;
        float calculatedValue = changeValue;
        if( calculatedValue < lockedValue ){
            calculatedValue += seedMili;
            
            if( calculatedValue >= lockedValue ){
                calculatedValue = lockedValue;
            }
            
        }else if( calculatedValue > lockedValue){
            calculatedValue -= seedMili;
            
            if( calculatedValue <= lockedValue ){
                calculatedValue = lockedValue;
            }
        }
        
        return calculatedValue;
    }
};

#endif /* CalculatorMethods_h */
