#include "GPS_Air530.h"
#include "GPS_Air530Z.h"

//if GPS module is Air530, use this
//Air530Class GPS;

//if GPS module is Air530Z, use this
Air530ZClass GPS;

const uint32_t timeoutMs = 5000;
uint32_t lastSentence;

void setup()
{
  Serial.begin(115200);
  GPS.begin();
  lastSentence = millis();
  Serial.println(F("Onboard GPS information"));
}

void loop()
{
  const uint32_t start = millis();
  while (millis() - start < 1000)
  {
    if (GPS.available() > 0 && GPS.encode(GPS.read()))
      lastSentence = millis();
  }

  // Valid NMEA with no position fix still means the receiver is running.
  if (millis() - lastSentence >= timeoutMs)
  {
    Serial.println(F("No valid GPS sentences. Check wiring and module type. Retrying..."));
    GPS.end();
    GPS.begin();
    lastSentence = millis();
    return;
  }
  displayInfo();
}

void displayInfo()
{
  Serial.print("Date/Time: ");
  if (GPS.date.isValid() && GPS.date.age() < timeoutMs)
    Serial.printf("%d/%02d/%02d", GPS.date.year(), GPS.date.month(), GPS.date.day());
  else
    Serial.print("INVALID");

  if (GPS.time.isValid() && GPS.time.age() < timeoutMs)
    Serial.printf(" %02d:%02d:%02d.%02d", GPS.time.hour(), GPS.time.minute(), GPS.time.second(), GPS.time.centisecond());
  else
    Serial.print(" INVALID");
  Serial.println();

  if (GPS.satellites.isValid() && GPS.satellites.age() < timeoutMs)
  {
    Serial.print("SATS: ");
    Serial.println(GPS.satellites.value());
  }
  if (!GPS.location.isValid() || GPS.location.age() >= timeoutMs)
  {
    Serial.println(F("Waiting for a position fix"));
    return;
  }

  Serial.print("LAT: ");
  Serial.print(GPS.location.lat(), 6);
  Serial.print(", LON: ");
  Serial.print(GPS.location.lng(), 6);
  Serial.print(", AGE: ");
  Serial.println(GPS.location.age());
  if (GPS.altitude.isValid() && GPS.altitude.age() < timeoutMs)
  {
    Serial.print("ALT: ");
    Serial.println(GPS.altitude.meters());
  }
  if (GPS.hdop.isValid() && GPS.hdop.age() < timeoutMs)
  {
    Serial.print("HDOP: ");
    Serial.println(GPS.hdop.hdop());
  }
  if (GPS.course.isValid() && GPS.course.age() < timeoutMs)
  {
    Serial.print("COURSE: ");
    Serial.println(GPS.course.deg());
  }
  if (GPS.speed.isValid() && GPS.speed.age() < timeoutMs)
  {
    Serial.print("SPEED: ");
    Serial.println(GPS.speed.kmph());
  }
  Serial.println();
}
