/* 
* Dual-Axis Solar Tracker Code 
* ---------------------------- 
* Senses light using 4 LDRs and moves 2 Servos (Pan & Tilt) 
* to face the brightest light source. 
*/ 
#include <Servo.h> 
// --- Configuration --- 
// Horizontal Servo (Pan) 
Servo servoPan; 
int panPin = 9; 
int panPos = 90; // Start at center 
// Vertical Servo (Tilt) 
Servo servoTilt; 
int tiltPin = 10; 
int tiltPos = 90; // Start at center 
// LDR Pins (Analog Inputs) 
int ldrTL = A0; // Top Left 
int ldrTR = A1; // Top Right 
int ldrBL = A2; // Bottom Left 
int ldrBR = A3; // Bottom Right 
// Tolerance (Dead Zone) 
// Increase this if servos chatter/shake. Decrease for more sensitivity. 
int tolerance = 15;  
// Speed Control (Delay between movements) 
int speedDelay = 15;  
void setup() { 
Serial.begin(9600); 
// Attach Servos 
servoPan.attach(panPin); 
servoTilt.attach(tiltPin); 
// Move to initial starting position 
servoPan.write(panPos); 
servoTilt.write(tiltPos); 
delay(500); // Wait for servos to reach start 
} 
void loop() { 
// 1. Read Sensor Values 
int tl = analogRead(ldrTL); // Top Left 
int tr = analogRead(ldrTR); // Top Right 
int bl = analogRead(ldrBL); // Bottom Left 
int br = analogRead(ldrBR); // Bottom Right 
// 2. Calculate Averages 
int avgTop   = (tl + tr) / 2; 
int avgBot   = (bl + br) / 2; 
int avgLeft  = (tl + bl) / 2; 
int avgRight = (tr + br) / 2; 
 
  // 3. Vertical Logic (Tilt) 
  int diffVert = avgTop - avgBot; 
   
  // Check if difference is outside the tolerance zone 
  if (abs(diffVert) > tolerance) { 
    if (avgTop > avgBot) { 
      tiltPos = ++tiltPos; // Move UP 
    } else { 
      tiltPos = --tiltPos; // Move DOWN 
    } 
  } 
 
  // 4. Horizontal Logic (Pan) 
  int diffHoriz = avgLeft - avgRight; 
   
  // Check if difference is outside the tolerance zone 
  if (abs(diffHoriz) > tolerance) { 
    if (avgLeft > avgRight) { 
      panPos = --panPos; // Move LEFT 
    } else { 
      panPos = ++panPos; // Move RIGHT 
    } 
  } 
 
  // 5. Keep Servos within 0-180 degrees (Safety) 
  if (tiltPos > 180) tiltPos = 180; 
  if (tiltPos < 0)   tiltPos = 0; 
   
  if (panPos > 180)  panPos = 180; 
if (panPos < 0)    panPos = 0; 
// 6. Write new positions to Servos 
servoTilt.write(tiltPos); 
servoPan.write(panPos); 
// 7. Optional Debugging (View values in Serial Monitor) 
// Serial.print("TL:"); Serial.print(tl); 
// Serial.print(" TR:"); Serial.print(tr); 
// Serial.print(" BL:"); Serial.print(bl); 
// Serial.print(" BR:"); Serial.println(br); 
delay(speedDelay); 
}
