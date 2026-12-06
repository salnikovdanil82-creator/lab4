#include <stdexcept>
#include <string>
#include <string.h>

#ifdef _WIN32
	#include <winsock2.h>
	#include <ws2tcpip.h>
	#pragma comment(lib, "ws2_32.lib")
	typedef SOCKET socket_t;
	static const socket_t INVALID_SOCK = INVALID_SOCKET;
	static void closeSocket(socket_t s) { closesocket(s); }
#else
	#include <netdb.h>
	#include <sys/socket.h>
	#include <sys/types.h>
	#include <unistd.h>
	typedef int socket_t;
	static const socket_t INVALID_SOCK = -1;
	static void closeSocket(socket_t s) { close(s); }
#endif

#include "DisplayClient.h" // після системних заголовків: у Windows windows.h визначає свій макрос RGB

namespace
{
	// Коди команд протоколу (лабораторна № 1).
	enum Opcode : uint8_t
	{
		CLEAR_DISPLAY = 0x01,
		DRAW_PIXEL = 0x02,
		DRAW_LINE = 0x03,
		DRAW_RECTANGLE = 0x04,
		FILL_RECTANGLE = 0x05,
		DRAW_ELLIPSE = 0x06,
		FILL_ELLIPSE = 0x07
	};

	
	class Packet
	{
	public:
		explicit Packet(Opcode opcode) : len_(0) { buf_[len_++] = opcode; }

		Packet& i16(int_least16_t value)
		{
			const uint16_t u = static_cast<uint16_t>(value);
			buf_[len_++] = static_cast<uint8_t>(u & 0xFF);
			buf_[len_++] = static_cast<uint8_t>((u >> 8) & 0xFF);
			return *this;
		}

		Packet& color(uint_least16_t value) { return i16(static_cast<int_least16_t>(value & 0xFFFF)); }

		const uint8_t* data() const { return buf_; }
		size_t size() const { return len_; }

	private:
		uint8_t buf_[16]; 
		size_t len_;
	};
}

struct DisplayClient::Impl
{
	socket_t sock = INVALID_SOCK;
	sockaddr_storage addr;
	socklen_t addrLen = 0;
	bool wsaStarted = false;

	void send(const Packet& p)
	{
		
		sendto(sock, reinterpret_cast<const char*>(p.data()), static_cast<int>(p.size()), 0,
			reinterpret_cast<const sockaddr*>(&addr), addrLen);
	}
};

DisplayClient::DisplayClient(const char* host, uint16_t port, uint_least16_t w, uint_least16_t h)
	: GraphicsLib(w, h), impl_(new Impl)
{
	memset(&impl_->addr, 0, sizeof(impl_->addr));
#ifdef _WIN32
	WSADATA wsa;
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
		throw std::runtime_error("WSAStartup failed");
	impl_->wsaStarted = true;
#endif

	addrinfo hints;
	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_DGRAM;
	addrinfo* result = nullptr;
	const std::string service = std::to_string(port);
	if (getaddrinfo(host, service.c_str(), &hints, &result) != 0 || result == nullptr)
	{
#ifdef _WIN32
		WSACleanup();
#endif
		throw std::runtime_error(std::string("cannot resolve host: ") + host);
	}
	memcpy(&impl_->addr, result->ai_addr, result->ai_addrlen);
	impl_->addrLen = static_cast<socklen_t>(result->ai_addrlen);
	freeaddrinfo(result);

	impl_->sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (impl_->sock == INVALID_SOCK)
	{
#ifdef _WIN32
		WSACleanup();
#endif
		throw std::runtime_error("cannot create UDP socket");
	}
}

DisplayClient::~DisplayClient()
{
	if (impl_ && impl_->sock != INVALID_SOCK)
		closeSocket(impl_->sock);
#ifdef _WIN32
	if (impl_ && impl_->wsaStarted)
		WSACleanup();
#endif
}

void DisplayClient::fillScreen(uint_least16_t color)
{
	impl_->send(Packet(CLEAR_DISPLAY).color(color));
}

void DisplayClient::drawPixel(int_least16_t x0, int_least16_t y0, uint_least16_t color)
{
	impl_->send(Packet(DRAW_PIXEL).i16(x0).i16(y0).color(color));
}

void DisplayClient::drawLine(int_least16_t x0, int_least16_t y0, int_least16_t x1, int_least16_t y1, uint_least16_t color)
{
	impl_->send(Packet(DRAW_LINE).i16(x0).i16(y0).i16(x1).i16(y1).color(color));
}

void DisplayClient::drawRect(int_least16_t x0, int_least16_t y0, int_least16_t w, int_least16_t h, uint_least16_t color)
{
	impl_->send(Packet(DRAW_RECTANGLE).i16(x0).i16(y0).i16(w).i16(h).color(color));
}

void DisplayClient::fillRect(int_least16_t x0, int_least16_t y0, int_least16_t w, int_least16_t h, uint_least16_t color)
{
	impl_->send(Packet(FILL_RECTANGLE).i16(x0).i16(y0).i16(w).i16(h).color(color));
}

void DisplayClient::drawEllipse(int_least16_t x0, int_least16_t y0, int_least16_t r_x, int_least16_t r_y, uint_least16_t color)
{
	impl_->send(Packet(DRAW_ELLIPSE).i16(x0).i16(y0).i16(r_x).i16(r_y).color(color));
}

void DisplayClient::fillEllipse(int_least16_t x0, int_least16_t y0, int_least16_t r_x, int_least16_t r_y, uint_least16_t color)
{
	impl_->send(Packet(FILL_ELLIPSE).i16(x0).i16(y0).i16(r_x).i16(r_y).color(color));
}
