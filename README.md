# EstablishEnvironment.h

## Overview
This header file is part of a JUCE-based C++ application. It defines the `EstablishEnvironment` class, a utility for identifying and managing runtime-specific environmental settings, such as operating system details, screen resolution, device type, and whether the application runs as a plugin.

The implementation is cross-platform, leveraging static methods and variables to store and provide environment details at runtime.

---

## Purpose
The `EstablishEnvironment` class serves to:
- Detect and store details about the runtime environment (e.g., OS type, screen resolution).
- Classify the device as desktop, tablet, mini tablet, or phone.
- Identify if the app is running as a standalone or a plugin.
- Provide a detailed string summarizing the environment's characteristics.

---

## Key Features
- **Static Variables**:
  - Store runtime-determined details, such as OS name, screen dimensions, and device type.
- **Initialization (`init()`):**
  - Collects and initializes environment information when called.
- **Device Description (`getDeviceDescription()`):**
  - Returns a human-readable summary of the device and runtime environment.
- **Singleton Pattern:**
  - Ensures a single instance of `EstablishEnvironment` exists throughout the app's lifecycle.
- **Cross-Platform Compatibility:**
  - Works seamlessly across desktop (Windows/macOS) and mobile (iOS/Android) platforms.

---

## Class Details

### Public Members
- **Static Variables**:
  - `operatingSystem`: String holding the OS name.
  - `isPlugin`: Boolean indicating plugin mode.
  - `isMobileDevice`: Boolean for mobile (iOS/Android) detection.
  - `screenWidth`, `screenHeight`: Device resolution in pixels.
  - `deviceType`: Enum indicating the type of device (desktop, tablet, mini tablet, phone).

- **Static Methods**:
  - `init()`: Initializes all environment-specific variables.
  - `getDeviceDescription()`: Generates a formatted string describing the runtime environment.

- **Singleton Access**:
  - `getInstance()`: Provides access to the single class instance.

### Private Members
- **Constructor**:
  - The constructor is private to enforce the Singleton pattern.

- **Copy Constructor and Assignment Operator**:
  - Deleted to prevent multiple instances.

---

## Usage Instructions

### How to Use

1. **Include the Header**:
   Add `#include "EstablishEnvironment.h"` in your application.

2. **Initialize Environment Settings**:
   Call `EstablishEnvironment::init()` at the start of the application.

3. **Access Environment Details**:
   Use `getDeviceDescription()` to retrieve a summary of the runtime environment or access individual variables as needed.

---

## Example Code

```cpp
#include "EstablishEnvironment.h"

int main()
{
    // Initialize the environment settings
    EstablishEnvironment::init();

    // Retrieve and log environment details
    juce::Logger::writeToLog("Device Environment: " + EstablishEnvironment::getDeviceDescription());

    // Access specific environment variables
    if (EstablishEnvironment::isMobileDevice)
    {
        juce::Logger::writeToLog("Running on a mobile device.");
    }
    else
    {
        juce::Logger::writeToLog("Running on a desktop environment.");
    }

    return 0;
}
```

## Code Explanation

### `init()`
This method collects and initializes environment-specific variables:

- Detects the operating system using `juce::SystemStats::getOperatingSystemName()`.
- Determines if the application is running as a plugin (`isPlugin`).
- Fetches the screen resolution using `JUCE::Desktop::getInstance().getDisplays()` and applies scaling if necessary.
- Classifies the device as one of four types:
  - `CB_DEVICE_DESKTOP`
  - `CB_DEVICE_TABLET`
  - `CB_DEVICE_MINI_TABLET`
  - `CB_DEVICE_PHONE`

---

### `getDeviceDescription()`
This method returns a summary string in the format:

```cpp
<OperatingSystem> | <Mobile/Desktop> | <ScreenWidth>x<ScreenHeight> | Plugin: <Yes/No> | Device Type: <Type>
```

---

### Singleton Implementation
Ensures the class has only one instance, accessible via `getInstance()`. The constructor is private, and the copy constructor and assignment operator are deleted.

---

## Notes
- The device type classification uses screen resolution as a heuristic. Adjust thresholds in the code if necessary for specific requirements.
- iPadOS devices might require additional testing on physical devices due to emulator limitations.
