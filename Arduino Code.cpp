#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <dht.h>

// Define sensor pins
#define DHTPIN 12       // DHT11 data pin connected to digital pin 13
#define DHTTYPE DHT11   // DHT11 sensor type
#define MQ135_PIN A0    // MQ135 analog output connected to A0

// DS1302 RTC connections
#define RTC_CLK 5       // RTC CLK pin
#define RTC_DAT 4       // RTC DAT pin
#define RTC_RST 3       // RTC RST pin

// Initialize sensors
dht dht;
ThreeWire myWire(RTC_DAT, RTC_CLK, RTC_RST); // DAT, CLK, RST
RtcDS1302<ThreeWire> rtc(myWire);

void setup() {
  Serial.begin(9600);
  
  // Initialize RTC
  rtc.Begin();
  
  // Check if RTC is running and set time if not
  if (!rtc.IsDateTimeValid()) {
    Serial.println("RTC lost confidence in the DateTime! Setting to compile time");
    rtc.SetDateTime(RtcDateTime(__DATE__, __TIME__));
  }

  if (!rtc.GetIsRunning()) {
    Serial.println("RTC was not actively running, starting now");
    rtc.SetIsRunning(true);
  }
}

void loop() {
  // Read from DHT11 (temperature and humidity)
  dht.read11(DHTPIN);
   // Celsius
  
  // Read from MQ135 (air quality)
  int mq135Value = analogRead(MQ135_PIN);
  
  // Read from RTC (date and time)
  RtcDateTime now = rtc.GetDateTime();
  
  // Print all sensor data to Serial
  // Date, Temperature, Humidity, AirQuality (CSV)
  printDateTime(now);
  Serial.print(",");
  
  Serial.print((int)dht.temperature);
  Serial.print(",");
  
  Serial.print((int)dht.humidity);
  Serial.print(",");
  
  Serial.print(mq135Value);
  Serial.print("\n");
  
  
  delay(1000); // Wait 5 second between readings
}

// Helper function to print date and time
void printDateTime(const RtcDateTime& dt) {
  Serial.print(dt.Year(), DEC);
  Serial.print('/');
  printTwoDigits(dt.Month());
  Serial.print('/');
  printTwoDigits(dt.Day());
  Serial.print(' ');
  printTwoDigits(dt.Hour());
  Serial.print(':');
  printTwoDigits(dt.Minute());
  Serial.print(':');
  printTwoDigits(dt.Second());
  Serial.print("\t");
}

// Helper function to print two digits with leading zero
void printTwoDigits(int number) {
  if (number < 10) {
    Serial.print('0');
  }
  Serial.print(number);
}