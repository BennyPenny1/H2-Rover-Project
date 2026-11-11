#ifndef H2_ROVER_PROJECT_TEMPSENSOR_H
#define H2_ROVER_PROJECT_TEMPSENSOR_H

#include <DHT.h>

class TemperatureSensor
{
public:
    TemperatureSensor(pin_size_t pin);
    void begin();

    float readTemperature();
    float readHumidity();


private:
    DHT _tempSensor;
};


#endif //H2_ROVER_PROJECT_TEMPSENSOR_H
