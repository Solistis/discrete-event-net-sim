#include <algorithm>    // std::max
#include <iostream>     // std::cout
#include <vector>       // std::vector
#include <queue>

struct Reading {
    char sensorId;  // sensor identification ex: 'a'
    int readyAtMs;  // When the erading is ready to send, in miliseconds
};

enum class EventType {      // creates a classification
    Ready,
    Arrived
};

struct Event {
    int timeMs;
    EventType type;
    char sensorId;
    int sequence;
};

struct EarlierEventFirst {
    bool operator()(const Event& left, const Event& right) const {
        if (left.timeMs != right.timeMs) {
            return left.timeMs > right.timeMs;
        }
            
            
        return left.sequence > right.sequence;
    }
};


int main() {
    const int transmissionTimeMs = 10;
    int linkFreeAtMs = 0;
    int nextSequence = 0;
    int totalWaitMs = 0;
    int maxWaitMs = 0;

    std::vector<Reading> readings{
        {'A', 0},
        {'B', 5},
        {'C', 10}
    };

    std::priority_queue<Event, std::vector<Event>, EarlierEventFirst> events;

    for(const Reading& reading : readings) {        // This loop runs once for each reading.sensorId
        events.push({       // Adds initial Ready events
            reading.readyAtMs,
            EventType::Ready,
            reading.sensorId,
            nextSequence++
        });
    }

    while(!events.empty()) {
        const Event event = events.top();       // copy the earliest event 
        events.pop();       // removes the event from queue

        if (event.type == EventType::Ready) {
            std::cout << "Sensor " << event.sensorId << " is ready at " << event.timeMs << " ms\n";

            const int startAtMs = std::max(event.timeMs, linkFreeAtMs);
            const int arrivalAtMs = startAtMs + transmissionTimeMs;
            const int waitMs = startAtMs - event.timeMs;

            totalWaitMs += waitMs;
            maxWaitMs = std::max(waitMs, maxWaitMs);

            std::cout << "Sensor " << event.sensorId << " waits " << waitMs << " ms\n";

            linkFreeAtMs = arrivalAtMs;
            events.push({arrivalAtMs, EventType::Arrived, event.sensorId, nextSequence++});
        } else {
            std::cout << "Sensor " << event.sensorId << " arrived at " << event.timeMs << " ms\n";
        }

        
    }
    std::cout << "total wait time: " << totalWaitMs << std::endl;
    std::cout << "Max wait time: " << maxWaitMs << std::endl;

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