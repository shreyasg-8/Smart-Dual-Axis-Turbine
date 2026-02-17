import cv2 
import serial 
import time 
# --- Setup Serial Communication --- 
try: 
# Replace 'COM3' with your actual port 
ser = serial.Serial('COM3', 9600, timeout=1) 
time.sleep(2) # Wait for connection 
print("Serial connection established.") 
except serial.SerialException as e: 
print(f"Error opening serial port: {e}") 
exit() 
# --- Setup Video Capture --- 
cap = cv2.VideoCapture(0) 
# Load Haar Cascade 
face_cascade = cv2.CascadeClassifier(cv2.data.haarcascades + 
'haarcascade_frontalface_default.xml') 
if not cap.isOpened() or face_cascade.empty(): 
print("Error: Could not open webcam or load XML file.") 
exit() 
# Get resolution 
frame_width = int(cap.get(cv2.CAP_PROP_FRAME_WIDTH)) 
frame_height = int(cap.get(cv2.CAP_PROP_FRAME_HEIGHT)) 
print(f"Video resolution: {frame_width}x{frame_height}") 
 
# --- Main Tracking Loop --- 
while True: 
    ret, frame = cap.read() 
    if not ret: 
        break 
 
    # Convert to grayscale for detection 
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY) 
     
    # Detect faces 
    faces = face_cascade.detectMultiScale(gray, scaleFactor=1.1, minNeighbors=5, 
minSize=(30, 30)) 
 
    if len(faces) > 0: 
        # Track the first face detected 
        (x, y, w, h) = faces[0] 
 
        # Draw visual feedback 
        cv2.rectangle(frame, (x, y), (x + w, y + h), (255, 0, 0), 2) 
         
        # Calculate center 
        face_center_x = x + w // 2 
        face_center_y = y + h // 2 
         
        # Map coordinates to servo angles (0-180) 
        # Note: X-axis is inverted for natural movement 
        pan_angle = int(180 - (face_center_x / frame_width) * 180) 
        tilt_angle = int((face_center_y / frame_height) * 180) 
         
        # Clamp values 
        pan_angle = max(0, min(180, pan_angle)) 
        tilt_angle = max(0, min(180, tilt_angle)) 
 
        # Send data to Arduino 
        try: 
            ser.write(f"{pan_angle},{tilt_angle}\n".encode()) 
        except serial.SerialException as e: 
            print(f"Error writing to serial: {e}") 
 
    cv2.imshow('Face Tracker', frame) 
 
    if cv2.waitKey(1) & 0xFF == ord('q'): 
        break 
 
# --- Cleanup --- 
cap.release() 
ser.close() 
cv2.destroyAllWindows()