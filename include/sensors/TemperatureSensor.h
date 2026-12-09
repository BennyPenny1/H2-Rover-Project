#ifndef H2_ROVER_PROJECT_TEMPSENSOR_H
#define H2_ROVER_PROJECT_TEMPSENSOR_H

#include <DHT.h>

/**
 * @brief Reads temperature and humidity from a DHT11 sensor
 */
class TemperatureSensor
{
public:
    TemperatureSensor(pin_size_t pin);

    /**
     * @brief Configures the pin for the sensor
     *
     * Must call this before reading from the sensor
     */
    void begin();

    /**
     * @return A temperature reading from the sensor
     */
    float getTemperatureReading();

    /**
     * @return A humidity reading from the sensor
     */
    float getHumidityReading();


private:
    DHT _tempSensor;
};


#endif //H2_ROVER_PROJECT_TEMPSENSOR_H
