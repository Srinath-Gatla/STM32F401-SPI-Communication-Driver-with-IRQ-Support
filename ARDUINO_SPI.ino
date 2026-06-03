#include <SPI.h>

/*
* PB13 (SCK)	------------> D13 (SCK)
* PB15 (MOSI)	------------> D11 (MOSI)
* PB14 (MISO)	------------> D12 (MISO)
* PB12 (NSS)	------------> D10 (SS)
* GND	        ------------> GND
*/

#define COMMAND_LED_CTRL  0x50
#define LED_ON            1
#define LED_OFF           0

volatile byte receivedData[3];
volatile uint8_t indexRx = 0;
volatile bool commandReceived = false;

ISR(SPI_STC_vect)
{
    byte data = SPDR;  // Read received byte

    receivedData[indexRx++] = data;

    if(indexRx >= 3)
    {
        indexRx = 0;
        commandReceived = true;
    }

    // Send dummy response back to STM32
    SPDR = 0xAA;
}

void setup()
{
    pinMode(MISO, OUTPUT);

    // Enable SPI Slave
    SPCR |= _BV(SPE);

    // Enable SPI Interrupt
    SPI.attachInterrupt();

    Serial.begin(115200);
    Serial.println("SPI Slave Ready");
}

void loop()
{
    if(commandReceived)
    {
        commandReceived = false;

        byte command = receivedData[0];
        byte ledPin  = receivedData[1];
        byte ledState = receivedData[2];

        if(command == COMMAND_LED_CTRL)
        {
            pinMode(ledPin, OUTPUT);

            if(ledState == LED_ON)
            {
                digitalWrite(ledPin, HIGH);
                Serial.println("LED ON");
            }
            else
            {
                digitalWrite(ledPin, LOW);
                Serial.println("LED OFF");
            }
        }
    }
}