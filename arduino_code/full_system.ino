/*
 * ============================================================
 * Smart Parking System using Ultrasonic Sensors
 * ============================================================
 *
 * Platform:
 *   Arduino UNO
 *
 * Sensors:
 *   4 x HC-SR04 Ultrasonic Sensors
 *
 * Output:
 *   16x2 I2C LCD
 *   Green LED
 *   Red LED
 *   Buzzer
 *   Optional Servo Gate
 *
 * Parking Logic:
 *   Distance < SLOT_THRESHOLD  -> OCCUPIED
 *   Distance >= SLOT_THRESHOLD -> FREE
 *
 * ============================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ============================================================
// LCD CONFIGURATION
// ============================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ============================================================
// OPTIONAL SERVO
// ============================================================

Servo gateServo;

// ============================================================
// PIN CONFIGURATION
// ============================================================

// Ultrasonic Sensor 1
const byte TRIG_1 = 2;
const byte ECHO_1 = 3;

// Ultrasonic Sensor 2
const byte TRIG_2 = 4;
const byte ECHO_2 = 5;

// Ultrasonic Sensor 3
const byte TRIG_3 = 6;
const byte ECHO_3 = 7;

// Ultrasonic Sensor 4
const byte TRIG_4 = 8;
const byte ECHO_4 = 9;

// LEDs
const byte GREEN_LED = 10;
const byte RED_LED   = 11;

// Buzzer
const byte BUZZER = 12;

// Servo
const byte SERVO_PIN = 13;

// ============================================================
// PARKING CONFIGURATION
// ============================================================

const byte TOTAL_SLOTS = 4;

// Distance threshold in centimeters
const float SLOT_THRESHOLD = 15.0;

// Minimum valid distance
const float MIN_DISTANCE = 2.0;

// Maximum useful distance
const float MAX_DISTANCE = 400.0;

// Servo positions
const byte GATE_OPEN_ANGLE   = 90;
const byte GATE_CLOSED_ANGLE = 0;

// ============================================================
// SENSOR ARRAYS
// ============================================================

const byte trigPins[TOTAL_SLOTS] = {
  TRIG_1,
  TRIG_2,
  TRIG_3,
  TRIG_4
};

const byte echoPins[TOTAL_SLOTS] = {
  ECHO_1,
  ECHO_2,
  ECHO_3,
  ECHO_4
};

// ============================================================
// PARKING STATE
// ============================================================

float distanceCM[TOTAL_SLOTS];

bool slotOccupied[TOTAL_SLOTS];

byte availableSlots = 0;
byte occupiedSlots = 0;

// ============================================================
// TIMING
// ============================================================

unsigned long lastSensorRead = 0;
unsigned long lastLCDUpdate = 0;

const unsigned long SENSOR_INTERVAL = 500;
const unsigned long LCD_INTERVAL = 1000;

// ============================================================
// FUNCTION PROTOTYPES
// ============================================================

float readDistance(byte trigPin, byte echoPin);

void readAllSensors();

void updateSlotStates();

void updateParkingCount();

void updateIndicators();

void updateLCD();

void printSerialData();

void parkingFullAlert();

void controlGate();

void displaySlotStatus();


// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(9600);

  // ----------------------------------------------------------
  // Configure ultrasonic pins
  // ----------------------------------------------------------

  for (byte i = 0; i < TOTAL_SLOTS; i++)
  {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);

    digitalWrite(trigPins[i], LOW);
  }

  // ----------------------------------------------------------
  // Configure outputs
  // ----------------------------------------------------------

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // ----------------------------------------------------------
  // Initialize LCD
  // ----------------------------------------------------------

  lcd.init();
  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SMART PARKING");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  // ----------------------------------------------------------
  // Initialize Servo
  // ----------------------------------------------------------

  gateServo.attach(SERVO_PIN);

  gateServo.write(GATE_CLOSED_ANGLE);

  // ----------------------------------------------------------
  // Initialize slot states
  // ----------------------------------------------------------

  for (byte i = 0; i < TOTAL_SLOTS; i++)
  {
    distanceCM[i] = 999;
    slotOccupied[i] = false;
  }

  Serial.println();
  Serial.println("======================================");
  Serial.println(" SMART PARKING SYSTEM");
  Serial.println(" Arduino UNO");
  Serial.println("======================================");
  Serial.println("System initialized.");
  Serial.println();

  delay(1000);
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop()
{
  unsigned long currentMillis = millis();

  // ----------------------------------------------------------
  // Read sensors periodically
  // ----------------------------------------------------------

  if (currentMillis - lastSensorRead >= SENSOR_INTERVAL)
  {
    lastSensorRead = currentMillis;

    readAllSensors();

    updateSlotStates();

    updateParkingCount();

    updateIndicators();

    controlGate();

    printSerialData();
  }

  // ----------------------------------------------------------
  // Update LCD periodically
  // ----------------------------------------------------------

  if (currentMillis - lastLCDUpdate >= LCD_INTERVAL)
  {
    lastLCDUpdate = currentMillis;

    updateLCD();
  }
}


// ============================================================
// ULTRASONIC DISTANCE FUNCTION
// ============================================================

float readDistance(byte trigPin, byte echoPin)
{
  // Make sure trigger starts LOW
  digitalWrite(trigPin, LOW);

  delayMicroseconds(2);

  // Send 10 microsecond trigger pulse
  digitalWrite(trigPin, HIGH);

  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Measure echo duration
  unsigned long duration = pulseIn(
    echoPin,
    HIGH,
    30000
  );

  // ----------------------------------------------------------
  // Invalid echo
  // ----------------------------------------------------------

  if (duration == 0)
  {
    return -1;
  }

  // ----------------------------------------------------------
  // Distance calculation
  //
  // Speed of sound ≈ 0.0343 cm/us
  //
  // Distance = Time × Speed / 2
  // ----------------------------------------------------------

  float distance = (duration * 0.0343) / 2.0;

  // ----------------------------------------------------------
  // Validate distance
  // ----------------------------------------------------------

  if (distance < MIN_DISTANCE || distance > MAX_DISTANCE)
  {
    return -1;
  }

  return distance;
}


// ============================================================
// READ ALL ULTRASONIC SENSORS
// ============================================================

void readAllSensors()
{
  for (byte i = 0; i < TOTAL_SLOTS; i++)
  {
    float reading = readDistance(
      trigPins[i],
      echoPins[i]
    );

    distanceCM[i] = reading;
  }
}


// ============================================================
// UPDATE SLOT STATES
// ============================================================

void updateSlotStates()
{
  for (byte i = 0; i < TOTAL_SLOTS; i++)
  {
    // --------------------------------------------------------
    // Invalid reading
    // --------------------------------------------------------

    if (distanceCM[i] < 0)
    {
      // Keep previous state during invalid reading
      continue;
    }

    // --------------------------------------------------------
    // Occupied condition
    // --------------------------------------------------------

    if (distanceCM[i] < SLOT_THRESHOLD)
    {
      slotOccupied[i] = true;
    }

    // --------------------------------------------------------
    // Free condition
    // --------------------------------------------------------

    else
    {
      slotOccupied[i] = false;
    }
  }
}


// ============================================================
// COUNT AVAILABLE / OCCUPIED SLOTS
// ============================================================

void updateParkingCount()
{
  availableSlots = 0;
  occupiedSlots = 0;

  for (byte i = 0; i < TOTAL_SLOTS; i++)
  {
    if (slotOccupied[i])
    {
      occupiedSlots++;
    }
    else
    {
      availableSlots++;
    }
  }
}


// ============================================================
// UPDATE LED INDICATORS
// ============================================================

void updateIndicators()
{
  // ----------------------------------------------------------
  // Parking available
  // ----------------------------------------------------------

  if (availableSlots > 0)
  {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    noTone(BUZZER);
  }

  // ----------------------------------------------------------
  // Parking full
  // ----------------------------------------------------------

  else
  {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    parkingFullAlert();
  }
}


// ============================================================
// PARKING FULL ALERT
// ============================================================

void parkingFullAlert()
{
  // Short beep
  tone(BUZZER, 1000);

  delay(100);

  noTone(BUZZER);
}


// ============================================================
// SERVO GATE CONTROL
// ============================================================

void controlGate()
{
  // ----------------------------------------------------------
  // Open gate when parking space is available
  // ----------------------------------------------------------

  if (availableSlots > 0)
  {
    gateServo.write(GATE_OPEN_ANGLE);
  }

  // ----------------------------------------------------------
  // Close gate when parking is full
  // ----------------------------------------------------------

  else
  {
    gateServo.write(GATE_CLOSED_ANGLE);
  }
}


// ============================================================
// LCD UPDATE
// ============================================================

void updateLCD()
{
  lcd.clear();

  // ----------------------------------------------------------
  // If parking is full
  // ----------------------------------------------------------

  if (availableSlots == 0)
  {
    lcd.setCursor(0, 0);
    lcd.print("PARKING FULL");

    lcd.setCursor(0, 1);
    lcd.print("All 4 Slots OCC");

    return;
  }

  // ----------------------------------------------------------
  // Normal display
  // ----------------------------------------------------------

  lcd.setCursor(0, 0);

  lcd.print("Free:");
  lcd.print(availableSlots);

  lcd.print("  Occ:");
  lcd.print(occupiedSlots);

  // ----------------------------------------------------------
  // Display first two slot states
  // ----------------------------------------------------------

  lcd.setCursor(0, 1);

  lcd.print("S1:");

  if (slotOccupied[0])
  {
    lcd.print("OCC");
  }
  else
  {
    lcd.print("FREE");
  }

  lcd.print(" S2:");

  if (slotOccupied[1])
  {
    lcd.print("OCC");
  }
  else
  {
    lcd.print("FREE");
  }
}


// ============================================================
// SERIAL MONITOR OUTPUT
// ============================================================

void printSerialData()
{
  Serial.println("--------------------------------------");

  Serial.print("S1 Distance: ");
  Serial.print(distanceCM[0]);
  Serial.print(" cm | ");

  if (slotOccupied[0])
  {
    Serial.println("OCCUPIED");
  }
  else
  {
    Serial.println("FREE");
  }

  Serial.print("S2 Distance: ");
  Serial.print(distanceCM[1]);
  Serial.print(" cm | ");

  if (slotOccupied[1])
  {
    Serial.println("OCCUPIED");
  }
  else
  {
    Serial.println("FREE");
  }

  Serial.print("S3 Distance: ");
  Serial.print(distanceCM[2]);
  Serial.print(" cm | ");

  if (slotOccupied[2])
  {
    Serial.println("OCCUPIED");
  }
  else
  {
    Serial.println("FREE");
  }

  Serial.print("S4 Distance: ");
  Serial.print(distanceCM[3]);
  Serial.print(" cm | ");

  if (slotOccupied[3])
  {
    Serial.println("OCCUPIED");
  }
  else
  {
    Serial.println("FREE");
  }

  Serial.println();

  Serial.print("Available Slots: ");
  Serial.println(availableSlots);

  Serial.print("Occupied Slots: ");
  Serial.println(occupiedSlots);

  if (availableSlots == 0)
  {
    Serial.println("STATUS: PARKING FULL");
  }
  else
  {
    Serial.println("STATUS: SPACE AVAILABLE");
  }

  Serial.println("--------------------------------------");
}


// ============================================================
// END OF PROGRAM
// ============================================================