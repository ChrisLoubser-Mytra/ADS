# ADS Library - Static Local IP Address Support

This document describes the modifications made to the ADS library to support setting static local IP addresses for TCP connections.

## Overview

The original ADS library automatically discovers the local IP address used for TCP connections based on system routing. This modification adds the ability to explicitly specify which local IP address should be used for ADS connections.

## New API Functions

### `AdsSetLocalIp(const char* ip)`

Sets a global local IP address that will be used for all future ADS connections.

**Parameters:**
- `ip`: Local IP address as a string (e.g., "192.168.1.100")

**Example:**
```cpp
// Set global local IP for all future connections
AdsSetLocalIp("192.168.1.100");
```

### `AdsAddRouteEx(AmsNetId ams, const char* ip, const char* localIp)`

Adds a route to a target system using a specific local IP address for the connection.

**Parameters:**
- `ams`: AMS NetId of the target system
- `ip`: IP address of the target system
- `localIp`: Local IP address to use for this specific connection

**Returns:**
- ADS return code (0 for success)

**Example:**
```cpp
AmsNetId targetNetId {192, 168, 1, 50, 1, 1};
long result = AdsAddRouteEx(targetNetId, "192.168.1.50", "192.168.1.200");
```

## Usage Examples

### Example 1: Global Local IP Setting

```cpp
#include <AdsLib.h>

int main() {
    // Set a global local IP that will be used for all connections
    AdsSetLocalIp("192.168.1.100");
    
    // All subsequent routes will use 192.168.1.100 as local IP
    AmsNetId targetNetId {192, 168, 1, 50, 1, 1};
    AdsAddRoute(targetNetId, "192.168.1.50");
    
    long port = AdsPortOpenEx();
    // Connection will use 192.168.1.100 as local IP
    
    return 0;
}
```

### Example 2: Per-Route Local IP Setting

```cpp
#include <AdsLib.h>

int main() {
    // Add routes with specific local IP addresses
    AmsNetId target1 {192, 168, 1, 50, 1, 1};
    AmsNetId target2 {192, 168, 1, 60, 1, 1};
    
    // Route 1 uses 192.168.1.200 as local IP
    AdsAddRouteEx(target1, "192.168.1.50", "192.168.1.200");
    
    // Route 2 uses 192.168.1.201 as local IP
    AdsAddRouteEx(target2, "192.168.1.60", "192.168.1.201");
    
    long port = AdsPortOpenEx();
    // Connections will use the specified local IPs
    
    return 0;
}
```

### Example 3: Mixed Usage

```cpp
#include <AdsLib.h>

int main() {
    // Set a default local IP
    AdsSetLocalIp("192.168.1.100");
    
    // This route will use the default local IP (192.168.1.100)
    AmsNetId target1 {192, 168, 1, 50, 1, 1};
    AdsAddRoute(target1, "192.168.1.50");
    
    // This route will use a specific local IP (overrides default)
    AmsNetId target2 {192, 168, 1, 60, 1, 1};
    AdsAddRouteEx(target2, "192.168.1.60", "192.168.1.200");
    
    long port = AdsPortOpenEx();
    
    return 0;
}
```

## Technical Implementation

### Modified Classes

1. **TcpSocket**: Added support for binding to specific local IP addresses
2. **AmsConnection**: Added constructor that accepts local IP parameter
3. **AmsRouter**: Added local IP configuration and route management
4. **AdsLib**: Added new API functions for local IP control

### Key Changes

- **Socket Binding**: Uses `bind()` system call to bind to specific local IP before `connect()`
- **Connection Management**: Routes can specify individual local IP addresses
- **Backward Compatibility**: All existing code continues to work unchanged

## Building and Testing

### Build the Example

```bash
# Build the example program
make -f Makefile_local_ip

# Run the example
./example_local_ip
```

### Integration with Existing Code

The modifications are fully backward compatible. Existing code will continue to work exactly as before, with automatic IP discovery. The new functionality is only used when explicitly requested.

## Use Cases

### Multi-Interface Systems

Systems with multiple network interfaces can now specify which interface to use for ADS communications:

```cpp
// Use interface 1 for PLC communication
AdsAddRouteEx(plcNetId, "192.168.1.10", "192.168.1.100");

// Use interface 2 for HMI communication  
AdsAddRouteEx(hmiNetId, "192.168.2.10", "192.168.2.100");
```

### Network Segmentation

When working in segmented networks where specific IP addresses are required:

```cpp
// Ensure communication uses the correct network segment
AdsSetLocalIp("10.0.1.50");
```

### Load Balancing

Distribute ADS connections across multiple network interfaces:

```cpp
// Route 1 uses interface A
AdsAddRouteEx(target1, "192.168.1.10", "192.168.1.100");

// Route 2 uses interface B
AdsAddRouteEx(target2, "192.168.1.10", "192.168.1.101");
```

## Error Handling

- Invalid IP addresses are silently ignored in `AdsSetLocalIp()`
- `AdsAddRouteEx()` returns appropriate ADS error codes for connection failures
- Socket binding failures throw exceptions with descriptive error messages

## Limitations

- The local IP must be available on the system
- The local IP must be able to reach the target IP (routing must be configured)
- Only IPv4 addresses are supported
- The functionality requires modification of the ADS library source code

## Compatibility

- **Backward Compatible**: All existing ADS library code continues to work
- **Platform Support**: Works on all platforms supported by the original ADS library
- **Protocol Compliance**: Fully compatible with the ADS protocol specification
