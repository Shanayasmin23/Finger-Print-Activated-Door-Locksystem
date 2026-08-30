#include <Adafruit_Fingerprint.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

SoftwareSerial mySerial(8, 9);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(9600);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    for(;;); 
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  pinMode(2, INPUT);  // IR Sensor
  pinMode(3, OUTPUT); // Relay
  pinMode(4, OUTPUT); // Buzzer

  finger.begin(57600);
  delay(500);
  
  if (finger.verifyPassword()) {
    t("SYSTEM READY");
  } else {
    t("SENSOR ERROR");
  }
}

void loop() {
  // 1. IR DETECTION - Beeps as long as object is present
  if (digitalRead(2) == LOW) {
    display.setCursor(0, 50);
    display.print("USER PRESENT");
    display.display();
    
    // Chirp every time the loop detects you
    tone(4, 2000, 50); 
  } 

  // 2. FINGERPRINT SCANNING
  int result = getID();
  
  if (result > 0) { // MATCH FOUND
    t("ACCESS GRANTED");
    tone(4, 2500, 400);    // Success beep
    digitalWrite(3, HIGH); // Open Lock
    delay(5000);           // Hold 5s
    digitalWrite(3, LOW);  // Close Lock
    t("SYSTEM READY");
  } 
  else if (result == -1) { // NO MATCH
    t("ACCESS DENIED");
    tone(4, 500, 1000);    // Long Error Beep
    delay(1000);
    t("SYSTEM READY");
  }

  // Small delay to prevent the buzzer from sounding like a solid tone
  delay(100); 
}

void t(const char* m) {
  display.clearDisplay();
  display.setCursor(0,0);
  display.print(m);
  display.display();
}

int getID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return 0;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return 0;

  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK) return -1;
  
  return finger.fingerID;
}