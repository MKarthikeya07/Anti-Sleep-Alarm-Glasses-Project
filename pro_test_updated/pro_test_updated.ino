#include <LiquidCrystal_I2C.h>

// Initialize the LCD object (address, columns, rows)
// Check your module's address, commonly 0x27 or 0x3F.
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Pin Definitions 
const int blinkPin = 2;         // Eye Blink Sensor Input 
const int motorRelayPin = 13;   // Motor Relay (ASSUMED: HIGH to RUN, LOW to STOP)
const int buzzerRelayPin = 12;  // Buzzer Relay (ASSUMED: LOW to ON, HIGH to OFF)


void setup() {
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  
  // Pin setup
  pinMode(motorRelayPin, OUTPUT);
  pinMode(buzzerRelayPin, OUTPUT);
  pinMode(blinkPin, INPUT);
  
  // Start in SAFE mode: Buzzer OFF (HIGH), Motor ON (HIGH)
  digitalWrite(buzzerRelayPin, HIGH); 
  digitalWrite(motorRelayPin, HIGH); 
  
  lcd.setCursor(0, 0);
  lcd.print("System Initialized");
  delay(1500);
  lcd.clear();
}

void loop() {
  
  // *** STANDARD ASSUMPTION: If sensor is HIGH, eyes are OPEN (SAFE) ***
  if (digitalRead(blinkPin)) { 
    // --- SAFE: Eyes are OPEN ---
    
    // 1. Buzzer MUST NOT RING (HIGH signal to relay turns it OFF)
    digitalWrite(buzzerRelayPin, HIGH);  
    
    // 2. Motor MUST ROTATE (HIGH signal to relay turns it ON/RUNS)
    digitalWrite(motorRelayPin, HIGH);   
    
    // 3. Display SAFE message
    lcd.setCursor(0, 0);
    lcd.print("   Danger   ");
    lcd.setCursor(0, 1);  
    lcd.print("     wake up   ");

  } 
  
  else {
    // --- DANGER: Eyes are CLOSED (Sensor is LOW) ---
    
    // 1. Buzzer MUST RING (LOW signal to relay turns it ON)
    digitalWrite(buzzerRelayPin, LOW);  
    
    // 2. Motor MUST STOP (LOW signal to relay turns it OFF/STOPS)
    digitalWrite(motorRelayPin, LOW);   
    
    // 3. Display DANGER message
    lcd.setCursor(0, 0);
    lcd.print(" ** safe ** ");
    lcd.setCursor(0, 1);
    lcd.print("      happy journey       ");
  }
}
