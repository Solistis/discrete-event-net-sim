#include <algorithm>    // std::max
#include <iostream>     // std::cout
#include <vector>       // std::vector
#include <queue>
#include <optional>

struct Outage {
    int startAtMs;
    int endsAtMs;
};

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

void runSimulation(const std::vector<Reading>& readings, std::optional<Outage> outage = std::nullopt, bool backupEnabled = false) {
    const int transmissionTimeMs = 10;
    int primaryFreeAtMs = 0, backupFreeAtMs = 0;
    int nextSequence = 0;
    int totalWaitMs = 0;
    int maxWaitMs = 0;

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

            int startAtMs = std::max(event.timeMs, primaryFreeAtMs);

            const bool overlapsOutage = outage && startAtMs < outage->endsAtMs && startAtMs + transmissionTimeMs > outage->startAtMs;

            if (overlapsOutage) {
                startAtMs = outage->endsAtMs;
            }

            bool useBackup = false;

            if(backupEnabled && overlapsOutage) {
                const int backupStartAtMs = std::max(event.timeMs, backupFreeAtMs);

                if(backupStartAtMs < startAtMs) {
                    startAtMs = backupStartAtMs;
                    useBackup = true;
                }
            }

            const int arrivalAtMs = startAtMs + transmissionTimeMs;
            const int waitMs = startAtMs - event.timeMs;

            totalWaitMs += waitMs;
            maxWaitMs = std::max(waitMs, maxWaitMs);

            std::cout << "Sensor " << event.sensorId << " waits " << waitMs << " ms\n";

            //primaryFreeAtMs = arrivalAtMs;
            
            if(useBackup) {
                backupFreeAtMs = arrivalAtMs;
            } else {
                primaryFreeAtMs = arrivalAtMs;
            }
            events.push({arrivalAtMs, EventType::Arrived, event.sensorId, nextSequence++});
        } else {
            std::cout << "Sensor " << event.sensorId << " arrived at " << event.timeMs << " ms\n";
        }

        
    }
    std::cout << "total wait time: " << totalWaitMs << std::endl;
    std::cout << "Max wait time: " << maxWaitMs << std::endl;
}

int main() {
    std::cout << "All readings ready at once\n";
    runSimulation({{'A', 0}, {'B', 0}, {'C', 0}});

    std::cout << "\nStaggering readings\n";
    runSimulation({{'A', 0}, {'B', 5}, {'C', 10}});

    std::cout << "\nOut of order Readings\n";
    runSimulation({{'A', 10}, {'B', 5}, {'C', 15}});

    std::cout << "\nOutage with Primary only\n";
    runSimulation({{'A', 15}}, Outage{10, 30}, false);

    std::cout << "\nOutage with backup enabled\n";
    runSimulation({{'A', 15}, {'B', 16}}, Outage{10,30}, true);

    //std::cout << "\nOutage with backup enabled\n";
    //runSimulation({{'B', 16}}, Outage{10,30}, true);
}