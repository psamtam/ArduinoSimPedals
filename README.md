## Components:
- Arduino Pro Micro (Chinese Clone)
- G27 Pedals with modifications:
  - Throttle and Clutch:
    - 49E: Hall Sensor
    - ADS1015: 11-bit/12-bit ADC
    - [3d-printed parts](https://www.printables.com/model/1422644-logitech-g29g27g25dfgt-pedals-hall-sensor-mod)
  - Brake:
    - 2x 20KG Load Cell mod
    - CS1237: 24-bit ADC
    - More 3d-printed parts for the loadcell mod

## Connections:
- ADS1015 via Hardware I2C
- CS1237 via Software I2C

## Libraries:
- ADS1015: [SparkFun_ADS1015_Arduino_Library](https://github.com/sparkfun/SparkFun_ADS1015_Arduino_Library)
- CS1237: [iarduino_ADC_CS1237](https://github.com/tremaru/iarduino_ADC_CS1237)
