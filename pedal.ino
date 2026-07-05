#define PI 3.14159265358979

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

float throttle_normalised = 0;
float clutch_normalised = 0;

int32_t throttle_final = 0;
int32_t clutch_final = 0;

int32_t brakes[] = {0, 0, 0, 0, 0};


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
     throttleclutch_adc.setGain(ADS1015_CONFIG_PGA_2);

     joystick.setXAxisRange(0, 2047);
     joystick.setYAxisRange(0, 65535);
     joystick.setZAxisRange(0, 1023);
     joystick.begin();
}

int32_t mean_brake(int32_t newVal){
    static int32_t sum = 0;
    static uint8_t idx = 0;

    sum -= brakes[idx];
    brakes[idx] = newVal;
    sum += newVal;

    idx = (idx + 1) % 5;
    return sum / 5;
}


void loop(){
     loadcell_adc = (brake_adc.analogRead() + 300000) / 12;
     delayMicroseconds(500);

     throttle = constrain(2047 - (int32_t)throttleclutch_adc.getSingleEnded(0), 0, 1122);
     clutch = constrain(2047 - (int32_t)throttleclutch_adc.getSingleEnded(1), 0, 650);
     delayMicroseconds(500);

     throttle_normalised = (float) throttle / 1122;
     clutch_normalised = (float) clutch / 650;

     throttle_final = (int32_t) ((throttle_normalised + 0.1 * sin(PI * pow(throttle_normalised, 0.6))) * 2047);
     clutch_final = (int32_t) (pow(clutch_normalised, 0.7) * 1023);

     brake = mean_brake(loadcell_adc);

     joystick.setXAxis(throttle_final);
     joystick.setYAxis(brake);
     joystick.setZAxis(clutch_final);

     // Serial.print("Throttle: " + (String) (throttle) );
     // Serial.print(" | Brake: " + (String) (brake) + " / 65536");
     // Serial.print(" | Clutch: " + (String) (clutch) );

     // Serial.print(throttle_normalised);
     // Serial.print(",");
     // Serial.print(1.0 * throttle_final / 2047);
     // Serial.print(",0,1");
     // Serial.print("\n");
     // delay(20);
}