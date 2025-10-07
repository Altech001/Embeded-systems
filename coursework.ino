#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 

// --- PIN & DEVICE DEFINITIONS ---
const int pwrPin = 7;        // Digital pin to switch VCC (Anti-corrosion)
const int moistPin = A0;     // Analog pin to read sensor

// Traffic Light LEDs
const int redLED = 10;       // Red LED - Very Dry
const int yellowLED = 11;    // Yellow LED - Moderate
const int greenLED = 12;     // Green LED - Saturated

// CALIBRATION VALUES
const int dryValue = 880;    // Reading in dry air/soil
const int wetValue = 340;    // Reading in clean water

// Initialize LCD (address 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Function to read sensor with power cycling
int readMoisture() {
  digitalWrite(pwrPin, HIGH); 
  delay(10);
  int rawReading = analogRead(moistPin);
  digitalWrite(pwrPin, LOW); 
  return rawReading;
}

void setup() {
  Serial.begin(9600);
  
  // Configure sensor power pin
  pinMode(pwrPin, OUTPUT);
  digitalWrite(pwrPin, LOW);

  // Configure LED pins
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  
  // Turn off all LEDs initially
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, LOW);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Moisture Sensor");
  lcd.setCursor(0, 1);
  lcd.print("Calibrating...");
  delay(2000);
  lcd.clear();
}

void loop() {
  int rawValue = readMoisture();
  
  // Map raw value to percentage
  long moisturePercentage = map(rawValue, wetValue, dryValue, 100, 0);
  moisturePercentage = constrain(moisturePercentage, 0, 100);

  // Determine status and control LEDs
  String status;
  if (moisturePercentage < 25) {
    status = "STATUS: VERY DRY!";
    digitalWrite(redLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);
  } else if (moisturePercentage > 75) {
    status = "STATUS: Saturated!";
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, HIGH);
  } else {
    status = "STATUS: Optimal.";
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(greenLED, LOW);
  }

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(moisturePercentage);
  lcd.print("%   "); 

  lcd.setCursor(0, 1);
  lcd.print(status);

  // Serial debug
  Serial.print("Raw: ");
  Serial.print(rawValue);
  Serial.print(" | %: ");
  Serial.println(moisturePercentage);
  
  delay(2000); 
}
