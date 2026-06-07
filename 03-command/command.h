#pragma once
#include <functional>
#include <unordered_map>
#include <string>
#include <sstream>
#include <vector>
#include <iostream>

// Command pattern — serial command dispatcher
// Use case: parse "LED:1", "SERVO:90", "PID_KP:1.5" over Serial and dispatch
//
// Each command is a string key -> handler function that receives the argument string

class CommandDispatcher {
    using Handler = std::function<void(const std::string& arg)>;
    std::unordered_map<std::string, Handler> commands;
    char delimiter;

public:
    explicit CommandDispatcher(char delim = ':') : delimiter(delim) {}

    // Register a command
    void on(const std::string& cmd, Handler fn) {
        commands[cmd] = std::move(fn);
    }

    // Parse and dispatch one line — returns true if command was found
    bool dispatch(const std::string& line) {
        auto pos = line.find(delimiter);
        std::string cmd = (pos == std::string::npos) ? line : line.substr(0, pos);
        std::string arg = (pos == std::string::npos) ? "" : line.substr(pos + 1);

        // Trim whitespace
        auto trim = [](std::string s) {
            s.erase(0, s.find_first_not_of(" \t\r\n"));
            s.erase(s.find_last_not_of(" \t\r\n") + 1);
            return s;
        };
        cmd = trim(cmd);
        arg = trim(arg);

        auto it = commands.find(cmd);
        if (it == commands.end()) return false;
        it->second(arg);
        return true;
    }

    std::vector<std::string> registered() const {
        std::vector<std::string> keys;
        for (auto& [k, _] : commands) keys.push_back(k);
        return keys;
    }
};


// ── Example: Arduino serial command handler ───────────────────────────────────
//
// CommandDispatcher cmd(':');
//
// cmd.on("LED",    [](const std::string& a){ digitalWrite(LED_PIN, a == "1"); });
// cmd.on("SERVO",  [](const std::string& a){ myServo.write(std::stoi(a)); });
// cmd.on("PID_KP", [](const std::string& a){ kp = std::stof(a); });
// cmd.on("RESET",  [](const std::string&  ){ setup(); });
// cmd.on("STATUS", [](const std::string&  ){
//     Serial.print("temp:"); Serial.println(readTemp());
// });
//
// // In loop():
// if (Serial.available()) {
//     String line = Serial.readStringUntil('\n');
//     if (!cmd.dispatch(line.c_str()))
//         Serial.println("ERR:unknown command");
// }
