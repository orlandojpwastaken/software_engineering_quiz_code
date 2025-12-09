#define TILT_SENSOR 2
#define FORCE_SENSOR A2
#define LED 10
#define BUZZER 11
#define RESET_BUTTON 3


// pre defining constants
const int noiseFloor = 50;
const int forceThreshold = 300;

const unsigned long RECOVERY_TIME = 15000;       
const unsigned long LED_INTERVAL = 500; 
const unsigned long BUZZER_BEEP_TIME = 300;          
const unsigned long BUZZER_INTERVAL = 1000;        

// eeprom
const int ADDR_EVENT_COUNT = 0;

// state handlers

bool tilted = false;
int lastForceValue = 0;
bool lastForceDetected = false;

bool alarmMode = false;
bool eventLogged = false;

unsigned long lastIntrusionTime = 0;
unsigned long lastLedToggle = 0;
unsigned long lastBuzzerStart = 0;

unsigned long eventCount = 0;
unsigned long lastEventLogged = 0;

// methods

bool checkSensors() {
  bool tiltDetected = digitalRead(TILT_SENSOR) == LOW;
  int forceValue = analogRead(FORCE_SENSOR);
  bool forceDetected = (forceValue > forceThreshold && forceValue > noiseFloor);

  tilted = tiltDetected;
  lastForceValue = forceValue;
  lastForceDetected = forceDetected;

  return tiltDetected && forceDetected;
}

void triggerAlert() {
  unsigned long curr_time = millis();

  // LED handler
  if (curr_time - lastLedToggle >= LED_FLASH_INTERVAL) {
    lastLedToggle = curr_time;
    digitalWrite(LED, !digitalRead(LED));
  }

  // buzzer handler
  if (curr_time - lastBuzzerStart >= BUZZER_INTERVAL) {
    lastBuzzerStart = curr_time;
  }

  if (curr_time - lastBuzzerStart <= BUZZER_BEEP_TIME) {
    digitalWrite(BUZZER, HIGH);
  } else {
    digitalWrite(BUZZER, LOW);
  }
}

void recoverSystem() {
  alarmMode = false;

  digitalWrite(LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.println("System recovered. Back to normal mode.");
}

// eeprom not implemented

void setup() {
  Serial.begin(9600);

  pinMode(TILT_SENSOR, INPUT);
  pinMode(FORCE_SENSOR, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(RESET_BUTTON, INPUT_PULLUP);

  digitalWrite(LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.println("System Initialized");
}

void loop() {
  bool tiltDetected, forceDetected;
  int forceValue;

  bool intrusion = checkSensors();
  bool resetPressed = (digitalRead(RESET_BUTTON) == LOW);
  unsigned long now = millis();

  //normal state
  digitalWrite(LED, LOW);
  digitalWrite(BUZZER, LOW);

  if (intrusion) {
    Serial.println("INTRUSION DETECTED → ALARM ACTIVATED!");
    alarmMode = true;
    lastIntrusionTime = now;
    return;
  }
  
  // unfinished for alarm state
}
