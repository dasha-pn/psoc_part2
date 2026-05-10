# Lab work 7: Sensors

## Variant: 9
## Variant for additional: 12

Authors (team):

Daryna Shevchuk: https://github.com/dasha-pn

Oleksandr Lykhanskyi: https://github.com/LMTMARS

---

## Prerequisites

- OS - Windows
- PSoC Creator 4.4
- PSoC CY8CKIT-042-BLE-A
- Sensor: SR04M
- Sensor: CJMCU-75 LM75

---

## Division of work:

Daryna Shevchuk:
- Task 9 with SR04M

Oleksandr Lykhanskyi:
- Task 12 with CJMCU-75 LM75

---

## Additional task:
- Task 12 with CJMCU-75 LM75

---

## The goal of this laboratory work is to:

- measure echo pulse width using TCPWM Capture mode,
- interface an ultrasonic sensor with PSoC,
- process capture events using interrupts,
- calculate distance from pulse duration,
- send distance data via UART,
- visualize distance threshold using an LED.

---

## Hardware setup

| Signal | Port |
|--------|------|
| UART TX | P1[4] |
| UART RX | P1[5] |
| TRIG | P3[0] |
| ECHO | P3[1] |
| LED | P3[6] |

---

### Used components

- UART  
- TCPWM (Timer Counter, Capture mode)  
- Clock_1 (1 MHz)  
- ISR component  
- GPIO pins  

---

## Principle of work

Sensor operation:

1. Send 10 µs pulse to `TRIG`
2. Ultrasonic wave emitted
3. `ECHO` goes HIGH during reflection time
4. Pulse width corresponds to distance

---

### Conversion formula

Speed of sound ≈ 340 m/s = 0.034 cm/μs
Distance = (time * 0.034) / 2
Simplified formula: time / 58

---

## Software
### 1. Initialization

At startup:

- UART is started to enable communication with the PC.
- TCPWM timer is initialized in **Capture mode**.
- Interrupt handler `TCPWM_ISR_Handler` is attached to the timer.
- Output pins (`TRIG`, `LED`) are initialized to LOW.

---

### 2. Triggering the ultrasonic sensor

In the main loop, the measurement starts by sending a short pulse to the TRIG pin:

```bash
trigger_pulse();   // 10 microsecond pulse
```

This command makes the sensor emit an ultrasonic wave.

### 3. Capture mode and interrupt handling

The timer works with a 1 MHz clock, so each timer tick represents 1 microsecond.

Each edge on the ECHO pin generates a Capture interrupt:

- First edge (Rising)
Stores the timer value in `echo_start`.

- Second edge (Falling)
Stores the timer value in `echo_end` and sets `measure_done = 1`.

This way the firmware measures the signal width automatically in hardware.

### 4. Waiting for the result (with timeout)

The main loop waits for `measure_done` flag:

```bash
while (!measure_done && timeout--)
    CyDelayUs(10);
```

If no echo is detected within the timeout window, the system prints:

```bash
No echo detected
```

### 5. Calculating the echo duration

After both edges are captured:

```bash
if (echo_end >= echo_start)
    duration = echo_end - echo_start;
else
    duration = (period - echo_start) + echo_end + 1;
```

This protects against timer overflow.

### 6. Converting time to distance

The measured pulse length is converted into distance:

```bash
distance = duration / 58;
```

This formula is derived from the speed of sound.

### 7. Output and LED logic

Based on the measured distance:

- If distance is invalid (< 1 cm or > 400 cm):
LED is OFF and an "Out of range" message is sent.
- If distance is valid:
The value is printed via UART:
```bash
Distance: XX cm
```
- The LED turns ON when distance > 50 cm.

### 8. Measurement loop

The process runs continuously with a delay:

```bash
CyDelay(250);
```

### Summary

The system works as:

```bash
Trigger → Capture → Calculate → Print → Indicate
```

The timer and interrupts provide accurate timing without blocking the CPU, making the solution efficient and reliable.

### LED Behaviour
Distance	           LED
distance ≤ 50 cm	-> OFF
distance > 50 cm	-> ON

### Results
- Accurate echo pulse timing using Capture mode.
- Distance measurement in real time.
- LED indication of measured range.
- UART feedback to the user.
- Overflow-safe timing logic.

### How to run the task (Variant 9)

Connect all the wires from the sensor to the board as shown in the hardware setup.

Open project `Lab_7_1` in PSoc Creator 4.4

Build the project

Connect the PSoC board to your computer

Program the device (Click `Program`)

---

### Additional task: Digital thermometer CJMCU-75 (LM75)

Goal:

- read temperature from the digital sensor CJMCU-75 (LM75) using I²C,

- send the measured value via UART to the PC,

- generate a sound alarm on the buzzer when temperature exceeds 25 °C.

---

Hardware setup:


| Signal | Port |
|--------|------|
| UART TX | P1[4] |
| UART RX | P1[5] |
| BUZZER | P1[2] |
| DHT | P0[0] |

The LM75 module is connected to the PSoC I²C pins (SDA/SCL) and powered from 3.3 V.
The buzzer is connected to a separate GPIO pin configured as Strong Drive output.

---

### Used components

- UART

- I²C (Master mode)

- GPIO pin for BUZZER

- System clock (for I²C and core)

### Principle of work

The LM75 is a digital temperature sensor with an internal ADC and I²C interface.
The microcontroller periodically reads the temperature register of the LM75:

- the register contains a signed value in two’s complement,

- the resolution is 0.125 °C per bit (for 11-bit mode) or 0.5 °C (for 9-bit mode),

- the raw register value is converted to degrees Celsius.

The firmware compares the measured temperature with the threshold of 25 °C and controls the buzzer accordingly.

---

### Software

1. Initialization

At startup:

- UART_Start() is called to enable serial communication with the PC;

- I2C_Start() (or `I2C_Master_Init`) configures the PSoC as I²C master;

- the BUZZER pin is configured as digital output and initially turned OFF.

This makes the system ready to communicate with the LM75 and with the PC.

2. Reading temperature from LM75

In the main loop the MCU periodically:

- Sends an I²C write to select the temperature register (address 0x00).

- Performs an I²C read of two bytes from the LM75.

- Combines these bytes into a 16-bit value and shifts it to discard unused bits.

- Converts the raw value into a floating-point temperature in degrees Celsius.

Example logic (conceptually):

```bash
raw = (buf[0] << 8) | buf[1];
raw >>= 5;                    // keep temperature bits
if (raw & 0x0400)             // sign bit
    raw |= 0xF800;            // sign extend

temperature = raw * 0.125f;   // °C
```

3. Threshold check and buzzer control

After conversion, the current temperature is compared with the threshold:

- if temperature > 25 °C → buzzer ON;

- otherwise → buzzer OFF.

```bash
if (temperature > 25.0f)
    BUZZER_Write(1);    // alarm
else
    BUZZER_Write(0);    // silent
```

Optionally, the same condition can be indicated by an LED.

4. UART output

Each measurement cycle the firmware formats a text string with the current temperature and sends it over UART:

```bash
sprintf(output, "LM75 temperature = %.2f C\r\n", temperature);
UART_UartPutString(output);
```

This allows real-time monitoring in a serial terminal (PuTTY, Tera Term, etc.).

5. Measurement loop

The whole process runs in an infinite loop with a delay between measurements, for example:

```bash
for (;;)
{
    read_LM75_temperature();
    update_buzzer_state();
    send_temperature_uart();
    CyDelay(1000);   // ~1 second period
}
```

So the algorithm is:

```bash
I²C read → Convert → Compare (25 °C) → Buzzer ON/OFF → UART print
```

---

### How to run the task (Variant 9)

Connect all the wires from the sensor to the board as shown in the hardware setup.

Open project `Lab_7_1` in PSoc Creator 4.4

Build the project

Connect the PSoC board to your computer

Program the device (Click `Program`)

---

### Results (Task 12)

- Correct I²C communication with the CJMCU-75 (LM75) sensor.

- Real-time temperature measurement and display via UART.

- Sound alarm when the temperature exceeds 25 °C.

- Simple and efficient implementation that can be reused in other projects with digital temperature sensors.
