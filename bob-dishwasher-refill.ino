//###############################################################################
// Project : bob-dishwasher-refill
// Author  : PEB <pebdev@lavache.com>
// Date    : 07.06.2026
//###############################################################################
// Copyright (C) 2026 PEB. All rights reserved.
// This file is copyright under the latest version of the EUPL.
// Please see LICENSE file for your rights under this license.
//###############################################################################

// I N C L U D E S ##############################################################
#include <Wire.h>


// D E F I N E S ################################################################
// devices
#define I2C_EEPROM_ADDR               0x50
#define PIN_LED_RESET_WASH_STATUS     13

// EEPROM addresses
#define EEPROM_ADDR_WASH_LEFT         0xA1


// D E C L A R A T I O N S ######################################################
uint16_t startTime = 0;


// F U N C T I O N S ############################################################
void write_EEPROM (byte address, byte data)
{
  Wire.beginTransmission(I2C_EEPROM_ADDR);
  Wire.write(address);
  Wire.write(data);
  Wire.endTransmission();
  delay(10);
}

// ------------------------------------------------------------------------------
byte read_EEPROM (byte address)
{
  Wire.beginTransmission(I2C_EEPROM_ADDR);  // transmit to device I2C_EEPROM_ADDR
  Wire.write(address);                      // address to read
  Wire.endTransmission();                   // stop transmitting

  Wire.requestFrom(I2C_EEPROM_ADDR, 1);
  delay(10);

  if (Wire.available())
    return Wire.read();

  return 0xFF;
}

// ------------------------------------------------------------------------------
void setup()
{
  Wire.begin();
  Serial.begin(9600);

  pinMode(PIN_LED_RESET_WASH_STATUS, OUTPUT);
  digitalWrite(PIN_LED_RESET_WASH_STATUS, LOW);

  startTime = millis();
}


// M A I N ######################################################################
void loop ()
{
  // Lock execution if already performed
  if (startTime == 0xFFFF)
  {
    digitalWrite(PIN_LED_RESET_WASH_STATUS, !digitalRead(PIN_LED_RESET_WASH_STATUS));
    delay(100);
    return;
  }

  // Wait before flashing
  if ((millis() - startTime) >= 1000)
  {
    Serial.println("Flashing...");

    byte value1 = read_EEPROM(EEPROM_ADDR_WASH_LEFT);
    Serial.print(" > current value : ");
    Serial.println(value1, HEX);

    write_EEPROM(EEPROM_ADDR_WASH_LEFT, 0x4E);
    
    byte value2 = read_EEPROM(EEPROM_ADDR_WASH_LEFT);
    Serial.print(" > new value : ");
    Serial.println(value2, HEX);

    digitalWrite(PIN_LED_RESET_WASH_STATUS, HIGH);
    startTime = 0xFFFF;
  }
}
