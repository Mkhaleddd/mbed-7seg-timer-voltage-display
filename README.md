# Real-Time Clock & Analog Voltage Display  
**Nucleo Board + Arduino Multifunction Shield (Mbed OS)**

---

## 📌 Project Overview

This project is implemented using an **STM32 Nucleo board** and the **Arduino multifunction shield** available in the lab.  
It demonstrates the use of **timers, interrupts, ADC, and multiplexed 7-segment displays** under **Mbed OS**.

The system operates in two main modes:
1. **Real-Time Clock (RTC) mode**
2. **Analog Voltage Display mode**

---

## ⏱️ Real-Time Clock (RTC)

- After **board reset**, the 7-segment display starts counting **elapsed time** from **00:00**
- The **two least significant digits** display **seconds**
- The **two most significant digits** display **minutes**
- Time format: **mm:ss**
- The clock runs continuously using a **timer interrupt**

### Reset Function
- Pressing **Switch S1** at any time:
  - Resets the clock to **00:00**

---

## 🔌 Analog Signal Value Display

- The on-board **potentiometer** is connected to the MCU’s **ADC**
- The potentiometer produces a variable voltage in the range:

