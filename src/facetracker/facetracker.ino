#include <Servo.h> 
// Create two servo objects for pan and tilt movements 
Servo panServo; 
Servo tiltServo; 
// Define the pins for the pan and tilt servos 
const int panPin = 9; // Pan servo connected to pin 9  
const int tiltPin = 10; // Tilt servo connected to pin 10 
// Variables to store the angles received from the Python script 
int panAngle = 90; 
int tiltAngle = 90; 
void setup() { 
// Attach the servo objects to their respective pins  
panServo.attach(panPin); 
tiltServo.attach(tiltPin); 
// Initialize serial communication at a baud rate of 9600 
// This must match the baud rate in the Python script  
Serial.begin(9600); 
// Set the initial position of the servos to the center  
panServo.write(panAngle); 
tiltServo.write(tiltAngle); 
} 
void loop() { 
// Check if there is incoming data from the serial port  
if (Serial.available() > 0) { 
// Read the incoming pan angle as an integer  
panAngle = Serial.parseInt(); 
// Read the incoming tilt angle as an integer  
tiltAngle = Serial.parseInt(); 
// The parseInt() function can return 0 if no integer is found, 
// which could cause unexpected servo movements. 
// We add a simple check to ensure we got a valid integer. 
if (panAngle >= 0 && panAngle <= 180 && tiltAngle >= 0 && tiltAngle <= 180) { 
// Move the servos to the received angles  
panServo.write(panAngle); 
tiltServo.write(tiltAngle); 
} 
} 
}
