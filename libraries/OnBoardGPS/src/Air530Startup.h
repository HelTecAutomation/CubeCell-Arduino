#ifndef AIR530_STARTUP_H
#define AIR530_STARTUP_H

#include "GPS_Trans.h"
#include <ctype.h>

// Internal helpers shared by the Air530 and Air530Z drivers.
namespace Air530Startup
{
// Check the serial link independently of the application's fix and statistics.
// A byte-wise deadline also bounds partial lines and continuous input.
inline bool waitForSentence()
{
	const uint32_t start = millis();
	unsigned length = 0;
	uint8_t checksum = 0;
	unsigned suffix = 0; // 0 in body, 1 and 2 for hex digits, 3 for CR or LF
	while (millis() - start < 1200)
	{
		if (!GPSSerial.available())
			continue;
		const int c = GPSSerial.read();
		if (c < 0)
			continue;
		if (c == '$')
		{
			length = 1;
			checksum = 0;
			suffix = 0;
		}
		else if (length == 0)
			continue;
		else if (suffix == 3)
		{
			if (c == '\r' || c == '\n')
				return true;
			length = 0;
		}
		else if (suffix != 0)
		{
			if (toupper(c) != "0123456789ABCDEF"[checksum >> 4])
				length = 0;
			checksum <<= 4;
			++suffix;
		}
		else if (c == '*')
		{
			if (length >= 6) // '$' and at least five identifier characters
				suffix = 1;
			else
				length = 0;
		}
		else if (c < ' ' || c > '~' || length >= 124)
			length = 0;
		else
		{
			checksum ^= c;
			++length;
		}
	}
	return false;
}

inline void sendCommand(const String& cmd)
{
	const uint32_t start = millis();
	while (GPSSerial.available() && millis() - start < 250)
		GPSSerial.read();
	GPSSerial.print(cmd);
}

inline void selectBaud(uint32_t baud)
{
	GPSSerial.updateBaudRate(baud);
	delay(50);
	GPSSerial.flush();
}

inline uint32_t detectBaud()
{
	// Keep the existing probe order. Allow one full 1 Hz sentence each.
	uint32_t i = bauds_array - 1;
	GPSSerial.begin(bauds[i]);
	for (uint32_t probe = 0; probe < bauds_array; ++probe)
	{
		if (probe > 0)
		{
			i = probe - 1;
			selectBaud(bauds[i]);
		}
		if (waitForSentence())
			return bauds[i];
	}
	return 0;
}

template <typename SetBaud>
uint32_t start(uint32_t requested, SetBaud setBaud)
{
	Serial.println("GPS current baudrate detecting...");
	const uint32_t detected = detectBaud();
	if (!detected)
	{
		Serial.println("GPS baudrate detection timed out");
		return 0;
	}
	Serial.print("GPS current baudrate detected: ");
	Serial.println(detected);
	if (requested == detected)
		return detected;

	for (unsigned attempt = 0; attempt < 2; ++attempt)
	{
		setBaud(requested);
		// Let the command leave the UART at the old baud rate.
		GPSSerial.flush();
		delay(10);
		selectBaud(requested);
		if (waitForSentence())
		{
			Serial.print("GPS baudrate updated to ");
			Serial.println(requested);
			return requested;
		}
		selectBaud(detected);
	}

	// A receiver may ignore the baud command and still be usable.
	if (waitForSentence())
	{
		Serial.print("GPS kept original baudrate ");
		Serial.println(detected);
		return detected;
	}
	Serial.println("GPS baudrate update timed out");
	return 0;
}
}
#endif
