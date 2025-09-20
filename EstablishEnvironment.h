#pragma once

#include <JuceHeader.h>
#include <juce_audio_processors/juce_audio_processors.h>

class EstablishEnvironment
{
public:
	// MG: Enum for Device Types
	enum DeviceType
	{
		CB_DEVICE_DESKTOP = 1,
		CB_DEVICE_TABLET = 2,
		CB_DEVICE_MINI_TABLET = 3,
		CB_DEVICE_PHONE = 4
	};

	// MG: Static variables that hold values determined at runtime
	static juce::String operatingSystem;  // MG: Type of operating system
	static bool isPlugin;                 // MG: Check if it is a plugin
	static bool isMobileDevice;           // MG: Check if it is a mobile device (iPhone or Android)
	static int screenWidth;               // MG: Screen width
	static int screenHeight;              // MG: Screen height
	static DeviceType deviceType;         // MG: Device Type based on screen resolution

	// MG: Initialize values at app startup
	inline static void init()
	{
		// MG: Get the type of operating system
		operatingSystem = juce::SystemStats::getOperatingSystemName();

		// MG: Check if it is a standalone or Audio/MIDI plugin
		isPlugin = false; // Set a default value or use another method to determine if it's a plugin

		// MG: Determine if the device is mobile (iPhone, Android)
		isMobileDevice = (operatingSystem.containsIgnoreCase("iOS") || operatingSystem.containsIgnoreCase("Android"));

		// MG: Get the screen resolution
		auto mainDisplay = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay();
		if (mainDisplay != nullptr)
		{
			screenWidth = mainDisplay->totalArea.getWidth();
			screenHeight = mainDisplay->totalArea.getHeight();

			// MG: Check for DPI scaling (e.g., Windows scaling)
			double scaleFactor = mainDisplay->scale;
			screenWidth = static_cast<int>(screenWidth * scaleFactor);  // Adjust resolution based on scaling
			screenHeight = static_cast<int>(screenHeight * scaleFactor);
		}

		// MG: Assign device type based on operating system and resolution
		if (operatingSystem.containsIgnoreCase("Windows") || operatingSystem.containsIgnoreCase("macOS")/* && screenWidth == 1920 && screenHeight == 1080*/)
		{
			deviceType = CB_DEVICE_DESKTOP; // Desktop
		}
		else if (operatingSystem.containsIgnoreCase("iPadOS") || operatingSystem.containsIgnoreCase("iOS") || operatingSystem.containsIgnoreCase("Android"))
		{
			// Distinguish between Tablet and Mini Tablet
			if (screenWidth >= 1280 && screenHeight >= 800)
			{
				deviceType = CB_DEVICE_TABLET; // Tablet
			}
			else if (screenWidth >= 720 && screenWidth < 1280)
			{
				deviceType = CB_DEVICE_MINI_TABLET; // Mini Tablet
			}
			else
			{
				DBG("Unusual screen size for Tablet or Mini Tablet.");
				deviceType = CB_DEVICE_MINI_TABLET; // Default to Mini Tablet for safety
			}
		}
		else if (operatingSystem.containsIgnoreCase("iOS"))
		{
			// Specific for iOS devices (e.g., iPhones)
			deviceType = CB_DEVICE_PHONE; // Phone (iOS)
		}
		else if (operatingSystem.containsIgnoreCase("Android"))
		{
			// Specific for Android devices (e.g., Android phones)
			deviceType = CB_DEVICE_PHONE; // Phone (Android)
		}
		else
		{
			// Fallback for unknown OS
			DBG("Unknown operating system. Defaulting to Desktop.");
			deviceType = CB_DEVICE_DESKTOP;
		}
	}

	// MG: Returns a descriptive string of the device and its characteristics
	inline static juce::String getDeviceDescription()
	{
		return operatingSystem + " | " + juce::String(isMobileDevice ? "Mobile" : "Desktop")
			+ " | " + juce::String(screenWidth) + "x" + juce::String(screenHeight)
			+ " | Plugin: " + juce::String(isPlugin ? "Yes" : "No")
			+ " | Device Type: " + juce::String(deviceType);
	}

	// MG: Added Singleton Pattern to ensure only one instance of this class is used
	static EstablishEnvironment& getInstance()
	{
		static EstablishEnvironment instance;  // MG: Create the instance only once
		return instance;
	}

	// MG: Deleted public constructor to prevent multiple instances creation
	EstablishEnvironment(EstablishEnvironment const&) = delete;
	void operator=(EstablishEnvironment const&) = delete;

private:
	// MG: Add any private variables to improve system management, if necessary
	EstablishEnvironment() = default;  // MG: Default constructor
};