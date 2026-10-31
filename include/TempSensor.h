#ifndef H2_ROVER_PROJECT_TEMPSENSOR_H
#define H2_ROVER_PROJECT_TEMPSENSOR_H

#include <DHT.h>

class TempSensor
{
public:
    TempSensor(uint8_t pin);
    void begin();

    float readTemperature();
    float readHumidity();


private:
    DHT _tempSensor;
};


#endif //H2_ROVER_PROJECT_TEMPSENSOR_H
