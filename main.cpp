#include "mbed.h"
using namespace chrono;

// Pins for 74HC595
DigitalOut data(PB_5);
DigitalOut latch(PA_9);
DigitalOut clk(PA_8);

// Analog input (potentiometer)
AnalogIn POT(PA_0);

// Buttons
InterruptIn s1(PA_1);  // reset counter
InterruptIn s3(PB_0);  // toggle voltage display

// Timer for seconds
Ticker timer;

volatile int secCounter = 0;
volatile bool showVoltage = false;

// Common-Anode 7-segment codes (0–9)
const uint8_t CA_DIGITS[10] = {
    0xC0, // 0
    0xF9, // 1
    0xA4, // 2
    0xB0, // 3
    0x99, // 4
    0x92, // 5
    0x82, // 6
    0xF8, // 7
    0x80, // 8
    0x90  // 9
};

// Digit selectors (active-low)
const uint8_t selector[4] = {0x01, 0x02, 0x04, 0x08};

// ----------------- Function prototypes -----------------
void resetCounter();
void incrementSec();
void showVoltageDisplay();
void hideVoltageDisplay();
void shiftOutByte(uint8_t value);
void displayDigit(int digit, int number, bool dp=false);

// ----------------- Interrupt handlers -----------------
void resetCounter() { secCounter = 0; }
void incrementSec() { secCounter++; }
void showVoltageDisplay() { showVoltage = true; }
void hideVoltageDisplay() { showVoltage = false; }

// ----------------- Shift out function -----------------
void shiftOutByte(uint8_t value){
    for(int i = 7; i >= 0; i--){
        data = (value >> i) & 1;
        clk = 1;
        clk = 0;
    }
    latch = 1;
    latch = 0;
}

// ----------------- Display one digit -----------------
void displayDigit(int digit, int number, bool dp){
    uint8_t seg = CA_DIGITS[number];
    if(dp) seg &= 0x7F;  // DP = bit7, active-low
    shiftOutByte(seg);      // send segments
    shiftOutByte(selector[digit]);  // select digit
    ThisThread::sleep_for(2ms);    // short on-time for multiplexing
}

// ----------------- Main -----------------
int main(){
    // Setup buttons
    s1.mode(PullUp);
    s3.mode(PullUp);
    s1.fall(&resetCounter);
    s3.fall(&showVoltageDisplay);
    s3.rise(&hideVoltageDisplay);

    // Start timer (1ms interval)
    timer.attach(&incrementSec, 1
s);

    int d1,d2,d3,d4;

    while(1){
        if(showVoltage){
            // Read potentiometer and scale to 0-100 (e.g., 3.3V → 33)
            float voltage = POT.read();     
            int value = int(voltage * 100); 

            d1 = (value / 1000) % 10;
            d2 = (value / 100) % 10;
            d3 = (value / 10) % 10;
            d4 = value % 10;

            // Display 3.3V style: "3 3. 0 _"
            displayDigit(0, d1);           // tens (or 0)
            displayDigit(1, d2, true);     // units + DP
            displayDigit(2, d3);           // tenths
            displayDigit(3, d4);           // blank or 0
        }
        else{
            // Display mm:ss
            int sec = secCounter % 60;
            int min = (secCounter / 60) % 100;

            d1 = min / 10;
            d2 = min % 10;
            d3 = sec / 10;
            d4 = sec % 10;

            // Display as mm:ss using DP as colon
            displayDigit(0, d1);           // minutes tens
            displayDigit(1, d2, true);     // minutes units + DP (colon)
            displayDigit(2, d3);           // seconds tens
            displayDigit(3, d4);           // seconds units
        }

        ThisThread::sleep_for(10ms); // refresh all digits
    }
}