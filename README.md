# Discrete-Event Network Simulator

A C++ simulator that measures how long sensor readings wait to use
a shared network link. It compares readings that become ready at
the same time with readings that are spread out.

## How it works

The link transmits one reading at a time, and each transmission takes
10 milliseconds of simulated time. A priority queue processes events
by timestamp. Events with the same timestamp are processed in insertion
order.

A Ready event calculates when the link can accept the reading and
schedules an Arrived event. The program reports the sum of all
individual waits and the longest individual wait for each scenario.

## Build and run on Linux or WSL

Requires CMake 3.16 or newer and a C++17-capable compiler.

```bash
cmake -S . -B build
cmake --build build
./build/network_simulator
```

## Example results

| Scenario | Ready times for A, B, C | Total wait | Max wait |
|---|---|---:|---:|
| All at once | 0, 0, 0 ms | 30 ms | 20 ms |
| Staggered | 0, 5, 10 ms | 15 ms | 10 ms |
| Out of order | 10, 5, 15 ms | 15 ms | 10 ms |

Staggering the readings reduced the longest wait from 20 ms to 10 ms
in this model. In the out-of-order scenario, B transmits before A
because B is ready earlier.