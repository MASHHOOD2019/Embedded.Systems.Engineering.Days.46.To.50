# Embedded Days 46-50

Daily engineering programs by **Mashhood Ali**. One real, tested program per day, industrial patterns, no toy examples.

## Programs

| Day | Program | What it does |
|---|---|---|
| 46 | [Fail-Safe Sensor Controller (C)](day-46-sensor-failsafe/) | Hysteresis against relay chatter, out-of-range and stuck-sensor faults force the safe state, 3-sample recovery before re-arming. |
| 48 | [CRC-Framed UART Protocol Parser (C)](day-48-framed-uart/) | Byte-at-a-time frame parser with CRC-16/CCITT, garbage resynchronisation, oversize-length refusal and no heap. |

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

## Day 48: CRC-Framed UART Protocol Parser (C)

[`day-48-framed-uart/`](day-48-framed-uart/) - wire format
`AA 55 | len | type | payload | crc16`. The parser is fed one byte at a time
(ISR-friendly, O(1) per byte, zero allocation), resynchronises after garbage
or a corrupted frame instead of wedging, and refuses oversize length bytes
before they can overflow the fixed buffer.

![Day 48 actual test output](docs/screenshots/day-48-output.svg)

```bash
cd day-48-framed-uart
gcc -std=c11 -Wall -Wextra -Werror -O2 main.c frame.c -o frame_test && ./frame_test
```
