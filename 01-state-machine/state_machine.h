#pragma once
#include <functional>
#include <unordered_map>
#include <string>
#include <stdexcept>
#include <iostream>

// Generic Finite State Machine
// Use case: device modes, protocol parsing, menu navigation, motor control
//
// States and events are template parameters (typically enum class)
// Transitions: {current_state, event} -> {next_state, action}

template <typename State, typename Event>
class StateMachine {
    using Action = std::function<void()>;

    struct Transition {
        State  next_state;
        Action action;
    };

    struct Key {
        State state; Event event;
        bool operator==(const Key& o) const {
            return state == o.state && event == o.event;
        }
    };

    struct KeyHash {
        size_t operator()(const Key& k) const {
            return std::hash<int>{}((int)k.state) ^ (std::hash<int>{}((int)k.event) << 16);
        }
    };

    std::unordered_map<Key, Transition, KeyHash> transitions;
    State current;

public:
    explicit StateMachine(State initial) : current(initial) {}

    // Register a transition: when in `from`, on `event`, go to `to` and run `action`
    void add(State from, Event event, State to, Action action = nullptr) {
        transitions[{from, event}] = {to, action};
    }

    // Trigger an event — returns false if no transition defined
    bool trigger(Event event) {
        auto it = transitions.find({current, event});
        if (it == transitions.end()) return false;
        if (it->second.action) it->second.action();
        current = it->second.next_state;
        return true;
    }

    State state() const { return current; }
};


// ── Example: vending machine ──────────────────────────────────────────────────
//
// enum class VState { IDLE, HAS_COIN, DISPENSING };
// enum class VEvent { INSERT_COIN, SELECT, DISPENSE_DONE, REFUND };
//
// StateMachine<VState, VEvent> vm(VState::IDLE);
// vm.add(VState::IDLE,       VEvent::INSERT_COIN,  VState::HAS_COIN,   []{ Serial.println("Coin inserted"); });
// vm.add(VState::HAS_COIN,   VEvent::SELECT,       VState::DISPENSING, []{ Serial.println("Dispensing..."); });
// vm.add(VState::HAS_COIN,   VEvent::REFUND,       VState::IDLE,       []{ Serial.println("Refunded"); });
// vm.add(VState::DISPENSING, VEvent::DISPENSE_DONE,VState::IDLE,       []{ Serial.println("Done"); });
//
// vm.trigger(VEvent::INSERT_COIN);   // -> HAS_COIN
// vm.trigger(VEvent::SELECT);        // -> DISPENSING
// vm.trigger(VEvent::DISPENSE_DONE); // -> IDLE
