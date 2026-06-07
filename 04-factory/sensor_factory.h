#pragma once
#include <memory>
#include <functional>
#include <unordered_map>
#include <string>
#include <stdexcept>

// Factory pattern — create sensor objects by string type at runtime
// Use case: config-driven sensor setup, plugin-style sensor registration

// ── Base sensor interface ─────────────────────────────────────────────────────
struct Sensor {
    virtual ~Sensor() = default;
    virtual bool    begin()      = 0;
    virtual float   read()       = 0;
    virtual const char* name()   = 0;
};

// ── Factory ───────────────────────────────────────────────────────────────────
class SensorFactory {
    using Creator = std::function<std::unique_ptr<Sensor>()>;
    std::unordered_map<std::string, Creator> registry;

public:
    // Register a sensor type
    void register_sensor(const std::string& type, Creator fn) {
        registry[type] = std::move(fn);
    }

    // Create by type string — throws if unknown
    std::unique_ptr<Sensor> create(const std::string& type) const {
        auto it = registry.find(type);
        if (it == registry.end())
            throw std::invalid_argument("Unknown sensor type: " + type);
        return it->second();
    }

    bool has(const std::string& type) const { return registry.count(type) > 0; }
};

// ── Example sensor implementations ───────────────────────────────────────────
//
// struct DHT22Sensor : Sensor {
//     DHT dht;
//     DHT22Sensor() : dht(DHT_PIN, DHT22) {}
//     bool begin() override { dht.begin(); return true; }
//     float read() override { return dht.readTemperature(); }
//     const char* name() override { return "DHT22"; }
// };
//
// struct LM35Sensor : Sensor {
//     bool begin() override { return true; }
//     float read() override { return analogRead(A0) * (5.0f / 1023.0f) * 100.0f; }
//     const char* name() override { return "LM35"; }
// };
//
// // Register once at startup:
// SensorFactory factory;
// factory.register_sensor("DHT22", []{ return std::make_unique<DHT22Sensor>(); });
// factory.register_sensor("LM35",  []{ return std::make_unique<LM35Sensor>();  });
//
// // Create from config string (e.g., read from EEPROM or serial):
// auto sensor = factory.create("DHT22");
// sensor->begin();
// float val = sensor->read();
