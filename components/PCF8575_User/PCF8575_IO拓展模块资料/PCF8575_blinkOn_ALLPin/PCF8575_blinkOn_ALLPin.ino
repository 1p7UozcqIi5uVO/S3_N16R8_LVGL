/*
 Blink led on PIN0
 by Mischianti Renzo <http://www.mischianti.org>

 https://www.mischianti.org/2019/01/02/pcf8575-i2c-digital-i-o-expander-fast-easy-usage/
*/

#include "Arduino.h"
#include "PCF8575.h"

// Set i2c address
PCF8575 pcf8575(0x20);

void setup()
{
	Serial.begin(115200);

	// Set pinMode to OUTPUT
	pcf8575.pinMode(P0, OUTPUT);
  pcf8575.pinMode(P1, OUTPUT);
  pcf8575.pinMode(P2, OUTPUT);
  pcf8575.pinMode(P3, OUTPUT);
  pcf8575.pinMode(P4, OUTPUT);
  pcf8575.pinMode(P5, OUTPUT);
  pcf8575.pinMode(P6, OUTPUT);
  pcf8575.pinMode(P7, OUTPUT);
  pcf8575.pinMode(P8, OUTPUT);
  pcf8575.pinMode(P9, OUTPUT);
  pcf8575.pinMode(P10, OUTPUT);
  pcf8575.pinMode(P11, OUTPUT);
  pcf8575.pinMode(P12, OUTPUT);
  pcf8575.pinMode(P13, OUTPUT);
  pcf8575.pinMode(P14, OUTPUT);
  pcf8575.pinMode(P15, OUTPUT);


	pcf8575.begin();
}

void loop()
{
	Serial.println("P0 ON!");
	pcf8575.digitalWrite(P0, HIGH);delay(500);pcf8575.digitalWrite(P0, LOW);delay(500);
  Serial.println("P1 ON!");
  pcf8575.digitalWrite(P1, HIGH);delay(500);pcf8575.digitalWrite(P1, LOW);delay(500);
  Serial.println("P2 ON!");
  pcf8575.digitalWrite(P2, HIGH);delay(500);pcf8575.digitalWrite(P2, LOW);delay(500);
  Serial.println("P3 ON!");
  pcf8575.digitalWrite(P3, HIGH);delay(500);pcf8575.digitalWrite(P3, LOW);delay(500);
  Serial.println("P4 ON!");
  pcf8575.digitalWrite(P4, HIGH);delay(500);pcf8575.digitalWrite(P4, LOW);delay(500);
  Serial.println("P5 ON!");
  pcf8575.digitalWrite(P5, HIGH);delay(500);pcf8575.digitalWrite(P5, LOW);delay(500);
  Serial.println("P6 ON!");
  pcf8575.digitalWrite(P6, HIGH);delay(500);pcf8575.digitalWrite(P6, LOW);delay(500);
  Serial.println("P7 ON!");
  pcf8575.digitalWrite(P7, HIGH);delay(500);pcf8575.digitalWrite(P7, LOW);delay(500);
  Serial.println("P8 ON!");
  pcf8575.digitalWrite(P8, HIGH);delay(500);pcf8575.digitalWrite(P8, LOW);delay(500);
  Serial.println("P9 ON!");
  pcf8575.digitalWrite(P9, HIGH);delay(500);pcf8575.digitalWrite(P9, LOW);delay(500);
  Serial.println("P10 ON!");
  pcf8575.digitalWrite(P10, HIGH);delay(1500);pcf8575.digitalWrite(P10, LOW);delay(1500);
  Serial.println("P11 ON!");
  pcf8575.digitalWrite(P11, HIGH);delay(500);pcf8575.digitalWrite(P11, LOW);delay(500);
  Serial.println("P12 ON!");
  pcf8575.digitalWrite(P12, HIGH);delay(500);pcf8575.digitalWrite(P12, LOW);delay(500);
  Serial.println("P13 ON!");
  pcf8575.digitalWrite(P13, HIGH);delay(500);pcf8575.digitalWrite(P13, LOW);delay(500);
  Serial.println("P14 ON!");
  pcf8575.digitalWrite(P14, HIGH);delay(500);pcf8575.digitalWrite(P14, LOW);delay(500);
  Serial.println("P15 ON!");
  pcf8575.digitalWrite(P15, HIGH);delay(500);pcf8575.digitalWrite(P15, LOW);delay(500);
}
