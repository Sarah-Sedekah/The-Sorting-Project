
#include <AccelStepper.h>
#define EN_PIN 8

AccelStepper stepperX(AccelStepper::DRIVER, 2, 5);  // Plastic
AccelStepper stepperY(AccelStepper::DRIVER, 3, 6);  // Paper
AccelStepper stepperZ(AccelStepper::DRIVER, 4, 7);  // Metal
AccelStepper stepperE(AccelStepper::DRIVER, 12, 13); // Wood

enum MotorState {
  IDLE,
  MOVING_FORWARD,
  WAITING,
  RETURNING
};

MotorState currentState = IDLE;
AccelStepper* activeMotor = NULL;
unsigned long waitStartTime;

void setup() {
  Serial.begin(9600);
  Serial.println("Enter material: P, A, M, or W");
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW);

  stepperX.setMaxSpeed(1000);
  stepperY.setMaxSpeed(1000);
  stepperZ.setMaxSpeed(1000);
  stepperE.setMaxSpeed(1000);
  
  stepperX.setAcceleration(500);
  stepperY.setAcceleration(500);
  stepperZ.setAcceleration(500);
  stepperE.setAcceleration(500);
}

void loop() {
  if (Serial.available() > 0 && currentState == IDLE) {
    char material = Serial.read();

    if (material == 'P' || material == 'p') activeMotor = &stepperX; //z1
    else if (material == 'A' || material == 'a') activeMotor = &stepperY;//x
    else if (material == 'M' || material == 'm') activeMotor = &stepperZ; //z2
    else if (material == 'W' || material == 'w') activeMotor = &stepperE;//e


    if (activeMotor != NULL) {
      Serial.print("Starting sequence for motor ");
      Serial.println(material);
      
      activeMotor->moveTo(-400); 
      currentState = MOVING_FORWARD; 
    }
  }

  if (currentState != IDLE) {
    if (currentState == MOVING_FORWARD && activeMotor->distanceToGo() == 0) {
      Serial.println("Waiting...");
      waitStartTime = millis(); 
      currentState = WAITING;   
    }
    else if (currentState == WAITING && millis() - waitStartTime >= 1000) {
      Serial.println("Returning...");
      activeMotor->moveTo(0);   
      currentState = RETURNING;
    }
    else if (currentState == RETURNING && activeMotor->distanceToGo() == 0) {
      Serial.println("Move complete. Ready for new command.");
      currentState = IDLE;      
      activeMotor = NULL;      
    }
  }

  stepperX.run();
  stepperY.run();
  stepperZ.run();
  stepperE.run();
}