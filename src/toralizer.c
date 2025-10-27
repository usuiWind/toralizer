/* 
toralize 
*/
#include "toralizer.h"

// Create a SOCKS4 request struct
Req* request(const char* dest_ip, const int dest_port) {
	Req* req;
	req = (Req*)malloc(REQ_SIZE);
	if (req == NULL) {
		fprintf(stderr, "Memory allocation failed for request struct\n");
		return NULL;
	}

	req->VN = 4; // SOCKS version 4
	req->CD = 1; // Establish a TCP/IP stream connection
	req->DSTPORT = htons(dest_port); // Destination port
	req->DSTIP = inet_addr(dest_ip); // Destination IP address
	strncpy((char*)req->USERID, USERNAME, sizeof(req->USERID) - 1); ;// UserID
	req->USERID[sizeof(req->USERID) - 1] = '\0'; // Null byte termination
	return req;
};

int main(int argc, char* argv[])	{
	char* host;
	unsigned int port;
	struct sockaddr_in sock; 
	WSADATA wasa;
	SOCKET s;
	Req* req;
	Res* res;
	char buf[RES_SIZE];
	int success; 
	char tmp[512];

	if (argc < 3) {
		fprintf(stderr, "Usage: %s <host> <port>\n", argv[0]);
		return EXIT_FAILURE;
	}

	host = argv[1];
	port = atoi(argv[2]);

	// Initialize Winsock for use
	WSADATA wsa;
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
		fprintf(stderr, "WSAStartup failed\n");
		return ERR_WSA;
	}

	// Create socket 
	s = socket(AF_INET, SOCK_STREAM, 0);
	if (s == INVALID_SOCKET) {
		perror("socket()");
		exit(EXIT_FAILURE);
		return ERR_SOCKET;
	}
	sock.sin_family = AF_INET;
	sock.sin_port = htons(PROXY_PORT);
	sock.sin_addr.s_addr = inet_addr(PROXY);

	// Connect to proxy server
	if (connect(s, (struct sockaddr*)&sock, sizeof(sock))) {
		perror("connect()");
		closesocket(s);
		exit(EXIT_FAILURE);
		return ERR_CONNECT;
	}
	printf("Connected to proxy %s:%d\n", PROXY, PROXY_PORT);
	req = request(host, port);
	send(s, req, REQ_SIZE, 0);

	// Receive response from proxy server
	memset(buf, 0, RES_SIZE);
	if (recv(s, buf, RES_SIZE,0) < 1) {
		perror("recv()");
		free(req);
		closesocket(s);
		exit(EXIT_FAILURE);
		return ERR_RECV;
	}

	// Parse response T/F check if request was granted
	res = (Res*)buf;
	success = (res->CD == 90) ? 1 : 0;
	if (!success) {
		fprintf(stderr, "SOCKS4 request rejected or failed\n");
		closesocket(s);
		free(req);
		return ERR_SOCKS4_REJECTED;
	}

	printf("SOCKS4 request granted, connected to %s:%d through proxy %s:%d\n", host, port, PROXY, PROXY_PORT);
	

	// Send HTTP GET request to server to define connection
	memset(tmp, 0, 512);
	snprintf(tmp, sizeof(tmp) - 1, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", host);
	send(s, tmp, strlen(tmp), 0);

	memset(tmp, 0, 512);
	recv(s, tmp, 511, 0);

	free(req);
	closesocket(s);
	WSACleanup();
	return 0;
}
