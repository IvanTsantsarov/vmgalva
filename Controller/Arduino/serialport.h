#ifndef SERIALPORT_H
#define SERIALPORT_H

#include "includes.h"
#include "defines.h"
#include "scom.h"

class SerialPort : public SCom
{
	uint8_t mIndex = 0;
public:
	SerialPort(int index, int bufferSize = 0, uint8_t* header = nullptr, int headerLen = 0);
	SerialPort(int index, uint8_t* footer, int footerLen, int bufferSize);

	void setup();

	int available();
	char recieveChar();
	void sendBuffer() {}
	void print(const String& str);
	void println(const String& str);
	void flush();
	virtual bool update(){ return SCom::update(); }
	String stringHex();
};


#endif // SERIALPORT_H
