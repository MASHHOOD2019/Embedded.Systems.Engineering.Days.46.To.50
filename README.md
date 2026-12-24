# Embedded Days 46-50

Daily engineering programs by **Mashhood Ali**. One real, tested program per day, industrial patterns, no toy examples.

## Programs

| Day | Program | What it does |
|---|---|---|
| 46 | [Fail-Safe Sensor Controller (C)](day-46-sensor-failsafe/) | Hysteresis against relay chatter, out-of-range and stuck-sensor faults force the safe state, 3-sample recovery before re-arming. |

## Day 46 design notes

Hysteresis against relay chatter, out-of-range and stuck-sensor faults force the safe state, 3-sample recovery before re-arming.

**Verified run:**

```text
sensor-failsafe: all tests passed (hysteresis, out-of-range fault, 3-sample recovery, stuck-sensor detection)
```

![Day 46 actual test output](docs/screenshots/day-46-output.svg)

Run it:

```bash
cd day-46-sensor-failsafe
gcc -std=c11 -Wall -Wextra -Werror -O2 main.c -o failsafe && ./failsafe
```
