#include <Arduino.h>
#include <Wire.h>
#include <TFT_eSPI.h>
#include <string>
#include <format>
#include <vector>
using namespace std;

// function declarations
void set_station(double freq);
double running_avg(int value);

// pins for I2C communication
#define scl 22
#define sda 21
#define addr 0x60

// pin for adc
#define adc 33
int reading;
int counter = 0;
int counter_station = 0; 
double prev_reading = 0;
double freq;
double finalReading;
string print_str;
string message;
double current_playing = 0;

// set up tft spi
TFT_eSPI tft = TFT_eSPI();

vector<int>adcValues = {};

void setup()
{
    Wire.setPins(sda, scl);
    Wire.begin();
    tft.begin();
    tft.fillScreen(TFT_DARKGREEN);
    // for debug
    // Serial.begin(9600);
}

void loop()
{ 
    // take adc reading
    reading = analogRead(adc);

    finalReading = running_avg(reading);

    // update screen and frequency reading every 0.1s;
    if (counter == 10){

        // formula for converting adc reading to radio frequency (did this by manual calibration)
        freq = round(10*((finalReading / 4.46) * 0.1 + 87.5))/10;

        print_str = format("{}", freq);

        // for debug
        // message = "ADC reading: " + finalReading;
        // tft.drawString(message.c_str(), 0, 20, 2);

        message = "Now playing " + print_str;
        tft.drawString(message.c_str(), 0, 0, 2);
        counter = 0;
    }

    if (counter_station == 100){
        // only set the station if a station is not set yet (initially), or if the reading from 1 second ago matches the current one
        if (prev_reading == 0 || prev_reading == freq)
        {
            // only update if a new reading was seen beforehand
            if (current_playing != freq){
                set_station(freq);
                current_playing = freq;
            }
        }

        // update previous reading and reset counter
        prev_reading = freq;
        counter_station = 0;
    }

    delay(10);
    counter++;
    counter_station++;
}

double running_avg(int value){
    // add current value to the front of adcValues vector
    adcValues.insert(adcValues.begin(), value);
    
    if (adcValues.size() > 100){
        // if the vector is larger than 100, it'll resize it back to 100 (last element gets dropped naturally)
        adcValues.resize(100);
    }

    // find average and return
    int sum = 0;
    for (int i = 0; i < adcValues.size(); i++){
        sum += adcValues[i];
    }

    return sum/adcValues.size();
}

void set_station(double freq){
    // Need a 5-byte array to communicate with the TEA5767
    unsigned char buffer[5];

    // Initialise all the bytes to zero
    memset(buffer, 0, 5);

    // internal frequency formula
    /*
     * N = 4 x (fRF + fIF) / fREF
     *
     * where
     * N = the number to be stored in the bits
     * fRF = the required frequency (Hz)
     * fIF = the intermediate frequency in kHz (225 kHz)
     * fREF = the reference frequency in Hz (32.768KHz)
     *
     * Example for 100MHz required radio frequency:
     *
     * 4 x(100 x 10^6 + 225 x 10^3) / 32768 = 12234 (in decimal)
     *
     * In hexadecimal 12234 -> 2FCA in 14 bits (split this to 6 + 8 bits later)
     */
    unsigned int internalFrequency = 4 * (freq * 1000000 - (225 * 1000)) / 32768;

    // Byte 1:
    // bit 7 is MUTE, bit 6 is SEARCH, rest is the first half of the internal frequency (first 6 bits of the 14 bit internal frequency)
    // Don't need mute/search so set those to 0 by ANDing 00111111 (0x3f)
    buffer[0] = (internalFrequency >> 8) & 0x3f;

    // Byte 2 is the second half of the internal frequency (the lower 8 bits of the 14 bit internal frequency)
    buffer[1] = lowByte(internalFrequency);

    // Byte 3
    // 7 - SUD - Search up or down. 1 = up (towards 108MHz) 0 = down (towards 88MHz)
    // 6 - SSL - Search stop level (how "good" does the signal needs to be)
    // 5 - SSL - 01 = low level signal, 10 mid level signal, 11 high level signal, 00 not allowed
    // 4 - HLSI - Hi/Lo Signal Injection.  1= high side, 0 = low side
    // 3 - MS - Mono to stereo. 1 = mono, 0 = Stereo if available
    // 2 - MR - Mute right channel. 1 = mute right channel and force to mono
    // 1 - ML - Mute left channel. 1 = mute left channel and force to mono
    // 0 - SWP1 - Software programmable port 1
    buffer[2] = 0b01101000;

    // Byte 4
    // 7 - SWP2 - Software programmable port 2
    // 6 - STBY - 1 = standby
    // 5 - BL - Band Limit - 0 for australia
    // 4 - XTAL - Clock frequency 32.768 khz
    // 3 - SMUTE - Soft Mute - 1 = on
    // 2 - HCC - High Cut Control - 1 = on
    // 1 - SNC - Stereo Noise Cancelling - 1 = on
    // 0 - SI - Search Indicator
    buffer[3] = 0b00011100;

    // 5th byte doesn't matter
    buffer[4] = 0b00000000;

    // Send the 5-byte buffer to the TEA5767 module now
    Wire.beginTransmission(addr); // address for i2c of tea5767 (defined earlier)

    // for debug
    // Serial.print("Frequency: ");
    // Serial.println(freq);
    // for (int i = 0; i < 5; i++)
    // {
    //     Wire.write(buffer[i]);

    //     // Print out the contents of the bytes as fix length binary values
    //     Serial.print("Byte ");
    //     Serial.print(i + 1);
    //     Serial.print(": ");
    //     Serial.println(buffer[i]);
    // }
    // Serial.println("Tuning completed.");

    // Send buffer bytes one by one
    for (int i = 0; i < 5; i++)
    {
        Wire.write(buffer[i]);
    }

    // End I2C transmission
    Wire.endTransmission();
}