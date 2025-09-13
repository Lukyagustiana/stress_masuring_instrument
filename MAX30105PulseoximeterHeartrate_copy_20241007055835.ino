#include <PulseSensorPlayground.h>

#include <Wire.h>
#include <MAX30105.h> // SparkFun MAX3010x library for heart rate sensor

// GSR sensor variables
int GSR_pin = A0;   // Pin connected to GSR sensor
float Vcc = 5.0;    // Reference voltage for Arduino (typically 5V)

// MAX30102 sensor variables
MAX30105 particleSensor;   // Instance for the MAX30105 sensor
const unsigned long kFingerThreshold = 11000; // Threshold for finger detection

long lastBeat = 0;  // Timestamp of the last beat
int bpm = 0;        // BPM value

void setup() {
  Serial.begin(9600); // Initialize serial communication
  
  // Initialize the GSR sensor pin
  pinMode(GSR_pin, INPUT);

  // Initialize the MAX30102 sensor
  if (particleSensor.begin()) {
    Serial.println("MAX30102 sensor initialized.");
    particleSensor.setup(); // Set up sensor with default configurations
    particleSensor.setPulseAmplitudeRed(0x0A); // Set red LED amplitude
    particleSensor.setPulseAmplitudeGreen(0);  // Disable green LED
  } else {
    Serial.println("MAX30102 sensor not found. Check connections.");
    while (1); // Halt program if sensor is not found
  }
}

void loop() {
  // ===== GSR Sensor Reading =====
  int gsrValue = analogRead(GSR_pin);   // Read GSR sensor value
  float Vout = Vcc * ((1023.0 - gsrValue) / 1023.0);  // Calculate voltage output from GSR sensor
  float mSiemens = ((Vout - 1.95) / (4.00 - 1.95)) * (4.10 - 0.60) + 0.60; // Convert to microSiemens

  // Print GSR sensor readings
  Serial.print("GSR Voltage (V): ");
  Serial.print(Vout, 2);
  Serial.print(" | GSR (mS): ");
  Serial.println(mSiemens, 4);

  // ===== MAX30102 Sensor Reading =====
  uint32_t irValue = particleSensor.getIR();  // Get the IR value from the MAX30102 sensor

  // Check if a finger is detected based on the IR value
  if (irValue > kFingerThreshold) {
    long currentTime = millis();
    
    // If there was a previous beat, calculate BPM based on time difference
    if (lastBeat > 0) {
      long timeDifference = currentTime - lastBeat;
      bpm = 60000 / timeDifference; // Calculate BPM
    }

    // Update the last beat timestamp
    lastBeat = currentTime;

    // Print the IR value and calculated BPM
    Serial.print("IR Value: ");
    Serial.print(irValue);
    Serial.print(" | BPM: ");
    Serial.println(bpm);
  } else {
    // Print if no finger is detected
    Serial.println("No finger detected.");
  }

  delay(700);  // Delay for readability
}
