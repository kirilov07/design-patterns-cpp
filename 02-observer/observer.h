#pragma once
#include <vector>
#include <functional>
#include <algorithm>

// Observer pattern — publish/subscribe event system
// Use case: sensor readings notifying multiple consumers (logger, display, alarm)

template <typename EventData>
class EventBus {
    using Handler = std::function<void(const EventData&)>;
    using Token   = int;

    struct Subscriber { Token id; Handler fn; };

    std::vector<Subscriber> subs;
    Token next_id = 0;

public:
    // Subscribe — returns token for later unsubscription
    Token subscribe(Handler fn) {
        Token id = next_id++;
        subs.push_back({id, std::move(fn)});
        return id;
    }

    // Unsubscribe by token
    void unsubscribe(Token id) {
        subs.erase(std::remove_if(subs.begin(), subs.end(),
            [id](const Subscriber& s){ return s.id == id; }), subs.end());
    }

    // Publish to all subscribers
    void publish(const EventData& data) {
        for (auto& s : subs) s.fn(data);
    }

    int subscriber_count() const { return (int)subs.size(); }
};


// ── Example: temperature sensor bus ──────────────────────────────────────────
//
// struct TempReading { float celsius; unsigned long ts_ms; };
//
// EventBus<TempReading> tempBus;
//
// // Display subscriber
// auto t1 = tempBus.subscribe([](const TempReading& r){
//     lcd.print(r.celsius);
// });
//
// // Alarm subscriber
// auto t2 = tempBus.subscribe([](const TempReading& r){
//     if (r.celsius > 80.0f) digitalWrite(ALARM_PIN, HIGH);
// });
//
// // Logger subscriber
// auto t3 = tempBus.subscribe([](const TempReading& r){
//     Serial.print(r.ts_ms); Serial.print(","); Serial.println(r.celsius);
// });
//
// // In loop:
// tempBus.publish({bme.readTemperature(), millis()});
//
// // Remove alarm when disabled:
// tempBus.unsubscribe(t2);
