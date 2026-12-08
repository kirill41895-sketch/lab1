#pragma once
#include <stdexcept>

class Temperature {
    double celsius;
public:
    explicit Temperature(double c) : celsius(c) {
        if (c < -273.15) throw std::invalid_argument("Ниже абсолютного нуля");
    }
    double getCelsius() const noexcept { return celsius; }
    Temperature operator+(const Temperature& o) const { return Temperature(celsius + o.celsius); }
    Temperature operator-(const Temperature& o) const { return Temperature(celsius - o.celsius); }
};

struct Power {
    double value;
    Power(double v) : value(v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v)) {}
};

class Watt {
    double value;
public:
    explicit Watt(double v) : value(v) {}
    double getValue() const noexcept { return value; }
    Watt operator+(const Watt& o) const { return Watt(value + o.value); }
    Watt operator-(const Watt& o) const { return Watt(value - o.value); }
};

class WattPerKelvin {
    double value;
public:
    explicit WattPerKelvin(double v) : value(v) {}
    double getValue() const noexcept { return value; }
    Watt operator*(const Temperature& t) const { return Watt(value * t.getCelsius()); }
};

class JoulePerKelvin {
    double value;
public:
    explicit JoulePerKelvin(double v) : value(v) {}
    double getValue() const noexcept { return value; }
};

class Second {
    double value;
public:
    explicit Second(double v) : value(v) {}
    double getValue() const noexcept { return value; }
};

class KelvinPerSecond {
    double value;
public:
    explicit KelvinPerSecond(double v) : value(v) {}
    Temperature operator*(const Second& s) const { return Temperature(value * s.getValue()); }
};

inline Watt operator*(const Power& p, const Watt& w) {
    return Watt(p.value * w.getValue());
}

inline KelvinPerSecond operator/(const Watt& w, const JoulePerKelvin& c) {
    return KelvinPerSecond(w.getValue() / c.getValue());
}

class Joule {
    double value;
public:
    explicit Joule(double v) : value(v) {
        if (v < 0.0) throw std::invalid_argument("Энергия не может быть отрицательной");
    }
    double getValue() const noexcept { return value; }
    Joule operator+(const Joule& o) const { return Joule(value + o.value); }
};

inline Joule operator*(const Watt& w, const Second& s) {
    return Joule(w.getValue() * s.getValue());
}

class J_per_kg_K {
    double value;
public:
    explicit J_per_kg_K(double v) : value(v) {
        if (v < 0.0) throw std::invalid_argument("Теплоемкость не может быть отрицательной");
    }
    double getValue() const noexcept { return value; }
    J_per_kg_K operator+(const J_per_kg_K& o) const { return J_per_kg_K(value + o.value); }
    J_per_kg_K operator*(double k) const { return J_per_kg_K(value * k); }
};

struct LogEntry {
    double time;
    double temp;
    double heaterPower;
    double coolerPower;
};