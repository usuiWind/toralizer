// toralizer.h : Include file for standard system include files,
// or project specific include files.

#ifndef TORALIZER_H
#define TORALIZER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

//Define the proxy server we will connect to
#define PROXY "127.0.0.1"
#define PROXY_PORT 9050
#define USERNAME "toraliz"
#define REQ_SIZE sizeof(struct proxy_request)
#define RES_SIZE sizeof(struct proxy_response)

/* The SOCKS4 request packet is formed as follows and we will recreate it in memory:
+----+----+----+----+----+----+----+----+----...+
| VN | CD | DSTPORT (2 bytes) | DSTIP (4 bytes) | USERID | 0x00 |
+----+----+----+----+----+----+----+----+----...+

*/

// TODO: Reference additional headers your program requires here.
#pragma pack(push, 1)
typedef struct proxy_request {
	uint8_t VN;					// SOCKS protocol version number, 4 for this version
	uint8_t CD;					// Command code: 1 = establish a TCP/IP stream connection
	uint16_t DSTPORT;			// Destination port
	uint32_t DSTIP;				// Destination IP address
	unsigned char USERID[8];    // The user ID string, variable length, null-terminated
} Req;
#pragma pack(pop)

/* The SOCKS4 response packet is formed as follows:
+---- + ---- + ---- + ---- + ---- + ---- + ---- + ---- +
| VN | REP | DSTPORT(2 bytes) | DSTIP(4 bytes) |
+---- + ---- + ---- + ---- + ---- + ---- + ---- + ---- +
*/
#pragma pack(push, 1)
typedef struct proxy_response {
	uint8_t VN;					// SOCKS protocol version number, 0 for this version
	uint8_t CD;					// Result code: 90 = request granted, 91 = request rejected or failed
	uint16_t DSTPORT;			// Destination port (ignored)
	uint32_t DSTIP;				// Destination IP address (ignored)
} Res;
#pragma pack(pop)

// Error codes
enum error_codes {
	ERR_SOCKET = -1,
	ERR_WSA = -2,
	ERR_CONNECT = -3,
	ERR_SEND = -4,
	ERR_RECV = -5,
	ERR_SOCKS4_REJECTED = -6
};

// Function definitions

Req* request(const char*, const int);


#endif //TORALIZER_H