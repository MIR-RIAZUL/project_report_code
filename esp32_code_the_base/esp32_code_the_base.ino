#include <SPI.h>
#include <RF24.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

RF24 radio(4,5);

const byte address[6] = "NODE1";

struct __attribute__((packed))
{
  float temperature;
  float humidity;
  float soil;
  float light;
}
data;

void setup()
{
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Starting...");

  if(!radio.begin())
  {
    lcd.clear();
    lcd.print("NRF Error");
    while(1);
  }

  radio.openReadingPipe(0,address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();

  delay(1000);
}

void loop()
{
  if(radio.available())
  {
    radio.read(&data,sizeof(data));

    Serial.println("Received");

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("T:");
    lcd.print(data.temperature,1);

    lcd.print(" H:");
    lcd.print(data.humidity,0);

    lcd.setCursor(0,1);
    lcd.print("S:");
    lcd.print(data.soil,0);

    lcd.print("% L:");
    lcd.print(data.light,0);
  }
}