#include "Room.h"

Room::Room(Temperature startTemp, JoulePerKelvin mass, WattPerKelvin heatLoss,
           Watt maxHeat, Watt maxCool, unsigned int seed)
    : actualTemperature(startTemp),
      thermalMass(mass),
      heatLossCoefficient(heatLoss),
      maxHeaterPower(maxHeat),
      maxCoolerPower(maxCool),
      heater(std::make_unique<Heater>()),
      cooler(std::make_unique<Cooler>()),
      rng(seed),
      noiseDist(0.0, 0.1)
{}

void Room::updatePhysics(Second dt, Temperature outsideTemp) {
    Watt heaterW = heater->getPower() * maxHeaterPower;
    Watt coolerW = cooler->getPower() * maxCoolerPower;

    Temperature deltaT = actualTemperature - outsideTemp;
    Watt heatLossW = heatLossCoefficient * deltaT;

    Watt netPowerW = heaterW - coolerW - heatLossW;

    KelvinPerSecond rate = netPowerW / thermalMass;
    Temperature dTemp = rate * dt;

    actualTemperature = actualTemperature + dTemp;
}

Temperature Room::getSensorReading() {
    return Temperature(actualTemperature.getCelsius() + noiseDist(rng));
}