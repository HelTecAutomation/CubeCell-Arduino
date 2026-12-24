# OnBoardGPS

Select `Air530Class` or `Air530ZClass` to match the receiver fitted to the board. Both use the same `GPSSerial` UART. Instantiate one driver at a time.

`GPS.begin()` powers the receiver and scans the baud rates for a complete NMEA sentence with a valid checksum. A position fix can take much longer. Keep passing incoming characters to `GPS.encode()` and check `GPS.location.isValid()` and `GPS.location.age()` before using the coordinates. The parser keeps its last fix when the receiver is switched off with `GPS.end()`.

The existing `void begin(uint32_t baud = 9600)` interface is unchanged. If the receiver ignores a change, the driver checks for data at its original rate. A silent receiver takes about ten seconds to scan. If detection or recovery fails, `begin()` powers the receiver off and returns. Call `begin()` again to retry, and call `end()` when finished to turn off the receiver.

[printGPSInfo](examples/printGPSInfo/printGPSInfo.ino) retries when valid sentences stop arriving. It leaves the receiver running while it is still sending data and looking for satellites.

## TinyGPSPlus

A new, customizable Arduino NMEA parsing library
A *NEW* Full-featured GPS/NMEA Parser for Arduino
TinyGPS++ is a new Arduino library for parsing NMEA data streams provided by GPS modules.

Like its predecessor, TinyGPS, this library provides compact and easy-to-use methods for extracting position, date, time, altitude, speed, and course from consumer GPS devices. 

However, TinyGPS++’s programmer interface is considerably simpler to use than TinyGPS, and the new library can extract arbitrary data from any of the myriad NMEA sentences out there, even proprietary ones.

See [Arduiniana - TinyGPS++](http://arduiniana.org/libraries/tinygpsplus/) for more detailed information on how to use TinyGPSPlus
