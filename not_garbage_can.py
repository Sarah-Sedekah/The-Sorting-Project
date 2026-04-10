import cv2
import numpy as np
import serial
import time
from ultralytics import YOLO
import sys

if len(sys.argv)<2:
    sys.exit()

Mode=sys.argv[1]

model = YOLO("run2/weights/best.pt")

if(Mode=="All"):
    arduino = serial.Serial("COM13", 9600, timeout=1) # arduino الموصولة عليه ال port بيتغير حسب ال COM13

cap = cv2.VideoCapture(0)
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

crop_width, crop_height = 410, 468

started = False         
last_detection_time = 0 

while True:
    success, frame = cap.read()
    if not success:
        break

    height, width = frame.shape[:2]
    start_x = (width - crop_width) // 2
    start_y = (height - crop_height) // 2
    cropped_frame = frame[start_y:start_y+crop_height, start_x:start_x+crop_width]

    annotated_frame = cropped_frame.copy()

    if (not started) or (time.time() - last_detection_time >= 7):
        results = model.predict(
            source=cropped_frame,
            conf=0.5,
            verbose=False
        )

        annotated_frame = results[0].plot()
        result = results[0]
        boxes = result.boxes  
        
        if len(boxes) > 0:
            first_box = boxes[0]
            if(Mode=="All"):
                arduino.write(str(int(first_box.cls.item())).encode())
            print(str(int(first_box.cls.item())).encode())

            started = True
            last_detection_time = time.time()

    cv2.imshow("YOLO Camera Stream", annotated_frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
if(Mode=="All"):
    arduino.close()
