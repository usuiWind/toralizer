# toralizer

toralizer is a SOCKS4 proxy client that establishes TCP/IP connections through a SOCKS4 proxy server. It demonstrates a low-level implementation of the SOCKS4 protocol specification.

## What it does

toralizer connects to a SOCKS4 proxy server and uses it to establish a connection to a remote host and port. After the proxy connection is established, it sends an HTTP GET request to demonstrate the connection. By default, it connects to a proxy at 127.0.0.1:9050, which is the standard port for Tor's SOCKS proxy.

## Usage

```
toralizer <host> <port>
```

Example:
```
toralizer example.com 80
```

This connects to example.com on port 80 through the configured SOCKS4 proxy.

## Building

The project uses CMake for building. Configure and build using:

```
cmake --preset x64-debug
cmake --build out/build/x64-debug
```

## Importance

This tool is useful for:
- Understanding how SOCKS4 proxy protocol works at the network packet level
- Testing SOCKS4 proxy server functionality
- Learning about low-level socket programming and protocol implementation
- Demonstrating network anonymity and privacy tools that route traffic through proxy servers

## Technical Details

The implementation constructs SOCKS4 request packets according to the protocol specification and handles SOCKS4 response packets. It uses raw socket operations to communicate directly with the proxy server without relying on high-level proxy libraries.
