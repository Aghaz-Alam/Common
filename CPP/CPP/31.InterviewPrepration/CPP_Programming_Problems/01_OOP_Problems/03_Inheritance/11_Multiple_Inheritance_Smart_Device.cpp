/*
Problem 11: Smart Device — Multiple Inheritance
File: 11_Multiple_Inheritance_Smart_Device.cpp

Concepts: Multiple Inheritance, Base Classes, Derived Classes, Ambiguity Resolution.

Problem Statement

Create a SmartDevice class using multiple inheritance.

Requirements
1. Create a base class Camera with a takePhoto() function.
2. Create another base class MusicPlayer with a playMusic() function.
3. Create a derived class SmartDevice inheriting from both classes.
4. Add a function to display device information.
5. Create an object of SmartDevice.
6. Demonstrate access to functions inherited from both base classes.
*/


#include <iostream>
#include <string>
using namespace std;

// First Base Class
class Camera
{
protected:
    int cameraResolution;

public:

    // Constructor
    Camera(int resolution)
    {
        cameraResolution = resolution;
        cout << "Camera Constructor Called" << endl;
    }

    // Function to take photo
    void takePhoto() const
    {
        cout << "Photo captured successfully!" << endl;
        cout << "Camera Resolution: "
             << cameraResolution << " MP" << endl;
    }

    // Destructor
    ~Camera()
    {
        cout << "Camera Destructor Called" << endl;
    }
};

// Second Base Class
class MusicPlayer
{
protected:
    string audioFormat;

public:

    // Constructor
    MusicPlayer(string format)
    {
        audioFormat = format;
        cout << "MusicPlayer Constructor Called" << endl;
    }

    // Function to play music
    void playMusic() const
    {
        cout << "Playing music..." << endl;
        cout << "Audio Format: " << audioFormat << endl;
    }

    // Destructor
    ~MusicPlayer()
    {
        cout << "MusicPlayer Destructor Called" << endl;
    }
};

// Derived Class - Multiple Inheritance
class SmartDevice : public Camera, public MusicPlayer
{
private:
    string deviceName;
    string operatingSystem;

public:

    // Constructor
    SmartDevice(int resolution, string format,
                string name, string os)
        : Camera(resolution), MusicPlayer(format)
    {
        deviceName = name;
        operatingSystem = os;

        cout << "SmartDevice Constructor Called" << endl;
    }

    // Function to display device information
    void displayDeviceInfo() const
    {
        cout << "\n===== Smart Device Information =====" << endl;
        cout << "Device Name      : " << deviceName << endl;
        cout << "Operating System : " << operatingSystem << endl;
    }

    // Destructor
    ~SmartDevice()
    {
        cout << "SmartDevice Destructor Called" << endl;
    }
};

int main()
{
    cout << "===== Creating Smart Device =====" << endl;

    // Creating SmartDevice object
    SmartDevice device1(108, "MP3", "SmartPhone X", "Android");

    // Display device information
    device1.displayDeviceInfo();

    // Accessing Camera base class function
    cout << "\n===== Camera Operation =====" << endl;
    device1.takePhoto();

    // Accessing MusicPlayer base class function
    cout << "\n===== Music Player Operation =====" << endl;
    device1.playMusic();

    cout << "\n===== Leaving Main Function =====" << endl;

    return 0;
}
/*
Expected Output:
===== Creating Smart Device =====
Camera Constructor Called
MusicPlayer Constructor Called
SmartDevice Constructor Called

===== Smart Device Information =====
Device Name      : SmartPhone X
Operating System : Android

===== Camera Operation =====
Photo captured successfully!
Camera Resolution: 108 MP

===== Music Player Operation =====
Playing music...
Audio Format: MP3

===== Leaving Main Function =====
SmartDevice Destructor Called
MusicPlayer Destructor Called
Camera Destructor Called
*/