#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>

struct Reading {
    char sensorId;
    int readyAtMs;
};

enum class EventType {
    Ready,
    Arrived
};

struct Event {
    int timeMs;
    EventType type;
    char sensorId;
};

struct EarlierEventFirst {
    bool operator()(const Event& left, const Event& right) const {
        return left.timeMs > right.timeMs;
    }
};


int main() {
    const int transmissionTimeMs = 10;
    int linkFreeAtMs = 0;

    std::vector<Reading> readings{
        //{'A', 0},
        {'B', 15},
        {'A', 0}
    };

    std::priority_queue<Event, std::vector<Event>, EarlierEventFirst> events;

    for(const Reading& reading : readings) {
        events.push({
            reading.readyAtMs,
            EventType::Ready,
            reading.sensorId
        });
    }

    while(!events.empty()) {
        const Event event = events.top();
        events.pop();

        std::cout << "Sensor " << event.sensorId << " is ready at " << event.timeMs << " ms\n";
    }

    // std::vector<Event> events;

    // for(const Reading& reading : readings) {
    //     events.push_back({
    //         reading.readyAtMs,
    //         EventType::Ready,
    //         reading.sensorId
    //     });

    //     std::cout << "Sensor " << reading.sensorId << " is ready at " << reading.readyAtMs << " ms\n";

    //     const int startAtMs = std::max(reading.readyAtMs, linkFreeAtMs);
    //     const int arrivalAtMs = startAtMs + transmissionTimeMs;
    //     const int waitMs = startAtMs - reading.readyAtMs;

    //     linkFreeAtMs = arrivalAtMs;

    //     std::cout << "Sensor: " << reading.sensorId << "\tStarts: " << startAtMs << "\tArrives: " << arrivalAtMs << "\tWaits: " << waitMs << std::endl;
    // }

    // for(const Event& event : events) {
    //     std::cout << "Ready event for sensor " << event.sensorId << " at " << event.timeMs << " ms\n";
    // }
}