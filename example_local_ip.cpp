/**
 * Example demonstrating how to use static local IP address with ADS library
 * 
 * This example shows two ways to set a static local IP address:
 * 1. Set a global local IP that will be used for all future connections
 * 2. Set a specific local IP for a particular route
 */

#include <AdsLib.h>
#include <iostream>
#include <iomanip>

int main()
{
    try {
        std::cout << "=== ADS Library Static Local IP Example ===" << std::endl;
        
        // Example 1: Set a global local IP address
        // This will be used for all future connections unless overridden
        std::cout << "\n1. Setting global local IP to 192.168.1.100..." << std::endl;
        AdsSetLocalIp("192.168.1.100");
        
        // Example 2: Set a specific local IP for a particular route
        // This overrides the global setting for this specific route
        std::cout << "2. Adding route with specific local IP 192.168.1.200..." << std::endl;
        AmsNetId targetNetId {192, 168, 1, 50, 1, 1}; // Target device NetId
        long result = AdsAddRouteEx(targetNetId, "192.168.1.50", "192.168.1.200");
        
        if (result == 0) {
            std::cout << "   Route added successfully!" << std::endl;
        } else {
            std::cout << "   Failed to add route, error code: " << result << std::endl;
        }
        
        // Example 3: Open a port and check the local address
        std::cout << "\n3. Opening ADS port..." << std::endl;
        long port = AdsPortOpenEx();
        
        if (port > 0) {
            std::cout << "   Port opened successfully: " << port << std::endl;
            
            // Get the local address to verify
            AmsAddr localAddr;
            if (AdsGetLocalAddressEx(port, &localAddr) == 0) {
                std::cout << "   Local address: " 
                          << (int)localAddr.netId.b[0] << '.' 
                          << (int)localAddr.netId.b[1] << '.' 
                          << (int)localAddr.netId.b[2] << '.' 
                          << (int)localAddr.netId.b[3] << '.' 
                          << (int)localAddr.netId.b[4] << '.' 
                          << (int)localAddr.netId.b[5] << ':' 
                          << localAddr.port << std::endl;
            }
            
            // Clean up
            AdsPortCloseEx(port);
            std::cout << "   Port closed." << std::endl;
        } else {
            std::cout << "   Failed to open port!" << std::endl;
        }
        
        // Example 4: Add another route using the global local IP setting
        std::cout << "\n4. Adding another route (will use global local IP 192.168.1.100)..." << std::endl;
        AmsNetId targetNetId2 {192, 168, 1, 60, 1, 1}; // Another target device
        result = AdsAddRoute(targetNetId2, "192.168.1.60");
        
        if (result == 0) {
            std::cout << "   Route added successfully using global local IP!" << std::endl;
        } else {
            std::cout << "   Failed to add route, error code: " << result << std::endl;
        }
        
        // Clean up routes
        AdsDelRoute(targetNetId);
        AdsDelRoute(targetNetId2);
        std::cout << "\n5. Routes cleaned up." << std::endl;
        
        std::cout << "\n=== Example completed successfully! ===" << std::endl;
        
    } catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << std::endl;
        return 1;
    }
    
    return 0;
}
