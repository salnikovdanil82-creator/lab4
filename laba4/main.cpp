#include <chrono>
#include <iostream>
#include <stdexcept>
#include <stdlib.h>
#include <thread>

#ifdef _WIN32
#include <windows.h>
#endif

#include "DisplayClient.h"

static void pause(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

static void drawScene(GraphicsLib& gfx)
{
	const uint_least16_t white = RGB(255, 255, 255), yellow = RGB(255, 255, 0), red = RGB(255, 0, 0);
	const uint_least16_t green = RGB(0, 200, 0), cyan = RGB(0, 200, 255), magenta = RGB(255, 0, 255);

	gfx.fillScreen(RGB(0, 0, 64));              pause(300);
	gfx.fillRect(10, 20, 100, 60, green);       pause(300);
	gfx.drawRect(6, 16, 108, 68, white);        pause(300);
	gfx.drawLine(125, 20, 310, 80, yellow);     pause(300);
	gfx.drawLine(125, 80, 310, 20, yellow);     pause(300);
	gfx.drawEllipse(55, 140, 32, 32, red);      pause(300);   
	gfx.fillEllipse(130, 140, 26, 26, cyan);    pause(300);
	gfx.drawEllipse(235, 140, 60, 28, magenta); pause(300);
	gfx.fillEllipse(235, 140, 36, 14, magenta); pause(300);

	
	for (int i = 0; i < 32; ++i)
	{
		const int r = i * 8, g = 255 - i * 8;   
		gfx.fillRect(static_cast<int_least16_t>(10 + i * 4), 200, 4, 30, RGB(r, g, 128));
	}
	pause(300);

	// крапки
	for (int i = 0; i < 5; ++i)
		gfx.drawPixel(static_cast<int_least16_t>(20 + i * 4), 190, white);
}

int main(int argc, char** argv)
{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif

	const char* host = argc > 1 ? argv[1] : "127.0.0.1";
	const uint16_t port = static_cast<uint16_t>(argc > 2 ? atoi(argv[2]) : 9999);

	try
	{
		DisplayClient display(host, port, 320, 240);
		std::cout << "Екран: " << display.getWidth() << "x" << display.getHeight()
			<< ", емулятор: " << host << ":" << port << std::endl;
		drawScene(display);                     
		std::cout << "Готово" << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << "Помилка: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}
