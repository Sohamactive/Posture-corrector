#include <Wire.h>
#include <MPU6050_light.h>

MPU6050 mpu(Wire);

const int BUZZER_PIN = 9;
const float THRESHOLD_Y = 15.0;
const float THRESHOLD_X = 15.0;
const float THRESHOLD_Z = 15.0;
const long CALIBRATION_TIME = 3000;

float initialYAngle = 0;
float initialXAngle = 0;
float initialZAngle = 0;
unsigned long lastCheck = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  byte status = mpu.begin();
  if(status != 0){
    Serial.println("Error: MPU6050 not found!");
    while(1);
  }

  Serial.println("Keep proper posture and stay still for calibration...");
  mpu.calcOffsets(true, true);
  delay(CALIBRATION_TIME);

  // Get stable readings before storing initial posture
  for (int i = 0; i < 100; i++) {
    mpu.update();
    delay(10);
  }

  initialXAngle = mpu.getAngleX();
  initialYAngle = mpu.getAngleY();
  initialZAngle = mpu.getAngleZ();

  pinMode(BUZZER_PIN, OUTPUT);
  Serial.println("System Ready");
}

void loop() {
  mpu.update();

  float deviationX = mpu.getAngleX() - initialXAngle;
  float deviationY = mpu.getAngleY() - initialYAngle;
  float deviationZ = mpu.getAngleZ() - initialZAngle;

  if (abs(deviationX) >= THRESHOLD_X || abs(deviationY) >= THRESHOLD_Y || abs(deviationZ) >= THRESHOLD_Z) {
    tone(BUZZER_PIN, 1200);
  } else {
    noTone(BUZZER_PIN);
  }

  if(millis() - lastCheck >= 1000) {
    lastCheck = millis();
    Serial.print("Deviation (X,Y,Z): ");
    Serial.print(deviationX); Serial.print("°, ");
    Serial.print(deviationY); Serial.print("°, ");
    Serial.println(deviationZ);
  }
}
