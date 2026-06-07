#pragma once
#include <mutex>
#include <stdexcept>

// Singleton pattern — hardware resource manager
// Use case: ensure only one owner accesses a shared peripheral (SPI bus, I2C, Serial)
//
// Thread-safe via std::mutex (use on Jetson/Linux; strip mutex for Arduino)

template <typename Resource>
class HardwareManager {
    static HardwareManager* instance;
    static std::mutex       mtx;

    Resource* resource = nullptr;
    bool      initialized = false;

    HardwareManager() = default;
    HardwareManager(const HardwareManager&) = delete;
    HardwareManager& operator=(const HardwareManager&) = delete;

public:
    static HardwareManager& get() {
        std::lock_guard<std::mutex> lock(mtx);
        if (!instance) instance = new HardwareManager();
        return *instance;
    }

    void init(Resource* res) {
        std::lock_guard<std::mutex> lock(mtx);
        if (initialized) throw std::logic_error("Already initialized");
        resource    = res;
        initialized = true;
    }

    Resource& use() {
        std::lock_guard<std::mutex> lock(mtx);
        if (!initialized) throw std::logic_error("Not initialized — call init() first");
        return *resource;
    }

    bool ready() const { return initialized; }

    // For testing — reset the singleton
    static void reset() {
        std::lock_guard<std::mutex> lock(mtx);
        delete instance;
        instance = nullptr;
    }
};

template <typename R> HardwareManager<R>* HardwareManager<R>::instance = nullptr;
template <typename R> std::mutex          HardwareManager<R>::mtx;


// ── Example: shared SPI bus ───────────────────────────────────────────────────
//
// struct SPIBus {
//     void begin()             { SPI.begin(); }
//     void transfer(uint8_t b) { SPI.transfer(b); }
// };
//
// // Once in setup():
// SPIBus spiBus;
// spiBus.begin();
// HardwareManager<SPIBus>::get().init(&spiBus);
//
// // Anywhere in code — always the same instance:
// HardwareManager<SPIBus>::get().use().transfer(0xFF);
