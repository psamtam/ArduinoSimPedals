#include <iarduino_ADC_CS1237.h>
iarduino_ADC_CS1237 brake_adc(21,20);

#include <Joystick.h>
Joystick_ joystick;

#include <SparkFun_ADS1015_Arduino_Library.h>
ADS1015 throttleclutch_adc;


int32_t loadcell_adc = 0;
int32_t throttle = 0;
int32_t brake = 0;
int32_t clutch = 0;


void setup(){
     bool i;

     Wire.begin();
     Wire.setWireTimeout(3000, true);

     // Serial.begin(9600);  
            
     i=brake_adc.setPulseWidth(5);
     i=brake_adc.begin();
     i=brake_adc.setPinVrefOut(false);
     i=brake_adc.setVrefIn(2.5);
     i=brake_adc.setSpeed(1280);
     i=brake_adc.setPGA(128);
     i=brake_adc.setChannel(0);

     delay(5);

     throttleclutch_adc.begin();
     throttleclutch_adc.setGain(ADS1015_CONFIG_PGA_1);

     joystick.setXAxisRange(0, 430);
     joystick.setYAxisRange(0, 65535);
     joystick.setZAxisRange(0, 480);
     joystick.begin();
}

void loop(){
     brake = (brake_adc.analogRead() + 300000) / 12;    // adc.analogRead()/128
     delayMicroseconds(500);

     throttle = 1100 - throttleclutch_adc.getSingleEnded(0);
     clutch = 1100 - throttleclutch_adc.getSingleEnded(1);
     delayMicroseconds(500);

     joystick.setXAxis(throttle);
     joystick.setYAxis(brake);
     joystick.setZAxis(clutch);

     // Serial.print("Throttle: " + (String) (throttle) );
     // Serial.print(" | Brake: " + (String) (brake) + " / 65536");
     // Serial.print(" | Clutch: " + (String) (clutch) );
     // Serial.print("\n");
}