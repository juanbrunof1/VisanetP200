/*
The MIT License (MIT)

Copyright (c) 2013 Matt Marchant - https://github.com/fallahn

Permission is hereby granted, free of charge, to any person obtaining a copy 
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights 
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell 
copies of the Software, and to permit persons to whom the Software is furnished
 to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all 
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A 
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT 
HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION 
OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE 
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

#include "RS232.h"
#include <iostream>
#include <log/liblog.h>
using namespace RS232;


//const char SerialConnection::m_comPorts[16][12] = {"\\\\.\\COM0",  "\\\\.\\COM1",  "\\\\.\\COM2",  "\\\\.\\COM3",
//												    "\\\\.\\COM4",  "\\\\.\\COM5",  "\\\\.\\COM6",  "\\\\.\\COM7",
//													"\\\\.\\COM8",  "\\\\.\\COM9", "\\\\.\\COM10", "\\\\.\\COM11",
//													"\\\\.\\COM12", "\\\\.\\COM13", "\\\\.\\COM14", "\\\\.\\COM15"};


//being base 0 sometimes requesting COM4 means you need to pass 3 as the port number - check this when trying to open a new port
//and you get an error saying port is unavailable.
const char SerialConnection::m_comPorts[4][16] = {"","/dev/ttyAMA0","/dev/ttyAMA1","/dev/ttyWR0"};

SerialConnection::~SerialConnection()
{
	//close any open ports on the way out...
	for(unsigned i = 0; i < 3; i++)
	{
		if(m_comPortHandles[i] != -1)
			ClosePort(i);
	}
}

int SerialConnection::OpenPort(const unsigned short port, unsigned baud)
{
	int baudrate, status;

	//check valid port number
	if(port < 0 || port > 3)
	{

		LOGF_TRACE("%hu : Invalid port number.", port);
		return 1;
	}

	//set baudrate
	switch(baud)
	{
	case 50:
		baudrate = B50;
		break;
	case 75:
		baudrate = B75;
		break;
	case 110:
		baudrate = B110;
		break;
	case 134:
		baudrate = B134;
		break;
	case 150:
		baudrate = B150;
		break;
	case 200:
		baudrate = B200;
		break;
	case 300:
		baudrate = B300;
		break;
	case 600:
		baudrate = B600;
		break;
	case 1200:
		baudrate = B1200;
		break;
	case 1800:
		baudrate = B1800;
		break;
	case 2400:
		baudrate = B2400;
		break;
	case 4800:
		baudrate = B4800;
		break;
	case 9600:
		baudrate = B9600;
		break;
	case 19200:
		baudrate = B19200;
		break;
	case 38400:
		baudrate = B38400;
		break;
	case 57600:
		baudrate = B57600;
		break;
	case 115200:
		baudrate = B115200;
		break;
	case 230400:
		baudrate = B230400;
		break;
	case 460800:
		baudrate = B460800;
		break;
	case 500000:
		baudrate = B500000;
		break;
	case 576000:
		baudrate = B576000;
		break;
	case 921600:
		baudrate = B921600;
		break;
	case 1000000:
		baudrate = B1000000;
		break;
	default: LOGF_TRACE("%u : Invalid baudrate.", baud);
		return 1;
	}

	//attempt to open port
	m_comPortHandles[port] = open(m_comPorts[port], O_RDWR | O_NOCTTY | O_NDELAY);
	if(m_comPortHandles[port] == -1)
	{
		//C++ equivalant of this?
		LOGF_TRACE("SerConn::OpenPort: Unable to open port");
		return 1;
	}
	//apply port settings
	error = tcgetattr(m_comPortHandles[port], m_oldPortSettings + port);
	if(error == -1)
	{
		close(m_comPortHandles[port]);
		LOGF_TRACE("SerConn::OpenPort: Unable to read port settings");
		return 1;
	}
	//clear and set port settings struct
	memset(&m_newPortSettings, 0, sizeof(m_newPortSettings));
	m_newPortSettings.c_cflag = baudrate | CS8 | CLOCAL | CREAD;
	m_newPortSettings.c_iflag = IGNPAR;
	m_newPortSettings.c_oflag = 0;
	m_newPortSettings.c_lflag = 0;
	m_newPortSettings.c_cc[VMIN] = 0; //block until n bytes rcd
	m_newPortSettings.c_cc[VTIME] = 0; //block until timer expires

	error = tcsetattr(m_comPortHandles[port], TCSANOW, &m_newPortSettings);
	if(error == -1)
	{
		close(m_comPortHandles[port]);
		LOGF_TRACE("SerConn::OpenPort: Unable to apply port settings");
		return 1;
	}

	//check port status
	if(ioctl(m_comPortHandles[port], TIOCMGET, &status) == -1)
	{
		LOGF_TRACE("SerConn::OpenPort: Unable to get port status");
		return 1;
	}
	//enable dtr and rts
	status |= TIOCM_DTR;
	status |= TIOCM_RTS;
	//update port status
	if(ioctl(m_comPortHandles[port], TIOCMSET, &status) == -1)
	{
		LOGF_TRACE("SerConn::OpenPort: Unable to update port status");
		return 1;
	}

	LOGF_TRACE("SerConn::OpenPort: Connected........");

	return 0;
}

int SerialConnection::ReadByte(const unsigned short port, unsigned char& byte)
{
	if(m_comPortHandles[port] == -1)
	{
		LOGF_TRACE("SerConn::ReadByte: Invalid port specified");
		return 1;
	}

	read(m_comPortHandles[port], &byte, 1);
	return 0;
}

int SerialConnection::ReadByteArray(const unsigned short port, unsigned char* buffer, unsigned short size)
{
	if(m_comPortHandles[port] == -1)
	{
		LOGF_TRACE("SerConn::ReadByteArray: Invalid port specified");
		return -1;
	}

	if(size > 4096) size = 4096;

	return read(m_comPortHandles[port], buffer, size);
}

int SerialConnection::SendByte(const unsigned short port, unsigned char byte)
{
	if(m_comPortHandles[port] == -1)
	{
		LOGF_TRACE("SerConn::SendByte: Invalid port specified");
		return -1;
	}
	int n = write(m_comPortHandles[port], &byte, 1);
	if(n < 0) return -1;
	return 0;
}

int SerialConnection::SendByteArray(const unsigned short port, unsigned char* buffer, unsigned short size)
{
	if(m_comPortHandles[port] == -1)
	{
		LOGF_TRACE("SerConn::SendByteArray: Invalid port specified");
		return -1;
	}
	return write(m_comPortHandles[port], buffer, size);
}

int SerialConnection::ClosePort(const unsigned short port)
{
	int status;
	if(ioctl(m_comPortHandles[port], TIOCMGET, &status) == -1)
	{
		LOGF_TRACE("SerConn::ClosePort: Unable to get port status");
	}
	//turn off DTR and RTS
	status &= ~TIOCM_DTR;
	status &= ~TIOCM_RTS;

	if(ioctl(m_comPortHandles[port], TIOCMSET, &status) == -1)
	{
		LOGF_TRACE("SerConn::ClosePort: Unable to set port status");
	}

	close(m_comPortHandles[port]);
	tcsetattr(m_comPortHandles[port], TCSANOW, m_oldPortSettings + port);
	return 0;
}

