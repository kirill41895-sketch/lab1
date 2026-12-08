#pragma once
#include "ValueObjects.h"
#include "Entities.h"
#include <memory>
#include <random>

class Room {
    Temperature actualTemperature;
    const JoulePerKelvin thermalMass;
    const WattPerKelvin heatLossCoefficient;
    const Watt maxHeaterPower;
    const Watt maxCoolerPower;

    std::unique_ptr<Heater> heater;
    std::unique_ptr<Cooler> cooler;
    std::mt19937 rng;
    std::normal_distribution<double> noiseDist;

public:
    Room(Temperature startTemp, JoulePerKelvin mass, WattPerKelvin heatLoss,
         Watt maxHeat, Watt maxCool, unsigned int seed);

    void updatePhysics(Second dt, Temperature outsideTemp);
    IActuator& getHeater() { return *heater; }
    IActuator& getCooler() { return *cooler; }
    Temperature getSensorReading();
    Temperature getTrueTemperature() const { return actualTemperature; }
};