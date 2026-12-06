#ifndef DisplayClient_h
#define DisplayClient_h

#include <memory>
#include <stdint.h>

#include "GraphicsLib.h"

class DisplayClient : public GraphicsLib
{
public:
	
	DisplayClient(const char* host, uint16_t port, uint_least16_t w, uint_least16_t h);
	~DisplayClient();

	DisplayClient(const DisplayClient&) = delete;
	DisplayClient& operator=(const DisplayClient&) = delete;

	void fillScreen(uint_least16_t color) override;
	void drawPixel(int_least16_t x0, int_least16_t y0, uint_least16_t color) override;
	void drawLine(int_least16_t x0, int_least16_t y0, int_least16_t x1, int_least16_t y1, uint_least16_t color) override;
	void drawRect(int_least16_t x0, int_least16_t y0, int_least16_t w, int_least16_t h, uint_least16_t color) override;
	void fillRect(int_least16_t x0, int_least16_t y0, int_least16_t w, int_least16_t h, uint_least16_t color) override;
	void drawEllipse(int_least16_t x0, int_least16_t y0, int_least16_t r_x, int_least16_t r_y, uint_least16_t color) override;
	void fillEllipse(int_least16_t x0, int_least16_t y0, int_least16_t r_x, int_least16_t r_y, uint_least16_t color) override;

private:
	struct Impl;                
	std::unique_ptr<Impl> impl_;
};

#endif 
