
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_PN532.h>
#include "secrets.h"

// ========================================
// 1. COMPONENT PIN CONFIGURATION
// ========================================

const int relais = 23;
const int ledRouge = 25;
const int ledVerte = 26;
const int buzzer = 27;

// OLED: SDA = GPIO21, SCL = GPIO22
Adafruit_SSD1306 ecran(128, 64, &Wire, -1);

// PN532: I2C
Adafruit_PN532 nfc(21, 22);

// ========================================
// 2. ACCESS MANAGEMENT
// ========================================

bool accesAutorise = false;

unsigned long debutAcces = 0;
const unsigned long dureeAcces = 5000;

// ========================================
// 3. BUZZER FUNCTIONS
// ========================================

// Two high-pitched beeps: access granted
void sonAutorise() {
  tone(buzzer, 2000);
  delay(150);
  noTone(buzzer);

  delay(150);

  tone(buzzer, 2000);
  delay(150);
  noTone(buzzer);
}

// One low-pitched beep: access denied
void sonRefuse() {
  tone(buzzer, 700);
  delay(500);
  noTone(buzzer);
}

// ========================================
// 4. OLED DISPLAY
// ========================================

// 0 = waiting
// 1 = access granted
// 2 = access denied

void afficherEtat(int etat) {

  ecran.clearDisplay();
  ecran.setTextColor(SSD1306_WHITE);
  ecran.setTextSize(1);

  if (etat == 0) {
    ecran.setCursor(10, 30);
    ecran.println("APPROCHEZ UNE CARTE");
  }

  else if (etat == 1) {
    ecran.setCursor(28, 28);
    ecran.println("ACCES AUTORISE");

    ecran.setCursor(28, 44);
    ecran.println("Porte ouverte");
  }

  else if (etat == 2) {
    ecran.setCursor(28, 28);
    ecran.println("ACCES REFUSE");

    ecran.setCursor(28, 44);
    ecran.println("Carte inconnue");
  }

  ecran.display();
}

// ========================================
// 5. UID VERIFICATION
// ========================================

bool verifierCarte(uint8_t *uid, uint8_t longueur) {

  if (longueur != 4) {
    return false;
  }

  bool carte1 = true;
  bool carte2 = true;

  for (int i = 0; i < 4; i++) {

    if (uid[i] != tag1[i]) {
      carte1 = false;
    }

    if (uid[i] != tag2[i]) {
      carte2 = false;
    }
  }

  return carte1 || carte2;
}

// ========================================
// 6. INITIALIZATION
// ========================================

void setup() {

  Serial.begin(115200);

  pinMode(relais, OUTPUT);
  pinMode(ledRouge, OUTPUT);
  pinMode(ledVerte, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // Lock the door at startup
  digitalWrite(relais, HIGH);

  digitalWrite(ledRouge, HIGH);
  digitalWrite(ledVerte, LOW);

  noTone(buzzer);

  // OLED initialization
  if (!ecran.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED initialization error!");

    while (1) {
      delay(1000);
    }
  }

  // PN532 initialization
  nfc.begin();

  uint32_t version = nfc.getFirmwareVersion();

  if (!version) {

    Serial.println("Error: PN532 not detected!");

    ecran.clearDisplay();
    ecran.setCursor(10, 28);
    ecran.println("ERREUR PN532");
    ecran.display();

    while (1) {
      delay(1000);
    }
  }

  nfc.SAMConfig();

  afficherEtat(0);

  Serial.println("NFC ACCESS CONTROL SYSTEM READY");
  Serial.println("Approchez une carte...");
}

// ========================================
// 7. MAIN LOOP
// ========================================

void loop() {

  // --------------------------------------
  // FIVE-SECOND UNLOCK MANAGEMENT
  // --------------------------------------

  if (accesAutorise) {

    if (millis() - debutAcces >= dureeAcces) {

      accesAutorise = false;

      // Lock the door
      digitalWrite(relais, HIGH);

      digitalWrite(ledVerte, LOW);
      digitalWrite(ledRouge, HIGH);

      // Return to waiting screen
      afficherEtat(0);

      Serial.println("Time elapsed.");
      Serial.println("Door locked.");
      Serial.println("Approchez une carte...");
    }

    return;
  }

  // --------------------------------------
  // NFC CARD READING
  // --------------------------------------

  uint8_t uid[7];
  uint8_t uidLength;

  bool carteDetectee = nfc.readPassiveTargetID(
    PN532_MIFARE_ISO14443A,
    uid,
    &uidLength,
    100
  );

  if (carteDetectee) {

    Serial.println("Card detected!");

    // ----------------------------------
    // AUTHORIZED CARD
    // ----------------------------------

    if (verifierCarte(uid, uidLength)) {

      accesAutorise = true;
      debutAcces = millis();

      // Unlock the door
      digitalWrite(relais, LOW);

      digitalWrite(ledVerte, HIGH);
      digitalWrite(ledRouge, LOW);

      afficherEtat(1);

      // Two high-pitched beeps
      sonAutorise();

      Serial.println("ACCESS GRANTED!");
      Serial.println("Door unlocked for 5 seconds.");

    }

    // ----------------------------------
    // UNKNOWN CARD
    // ----------------------------------

    else {

      // Keep the door locked
      digitalWrite(relais, HIGH);

      digitalWrite(ledVerte, LOW);
      digitalWrite(ledRouge, HIGH);

      afficherEtat(2);

      // One low-pitched beep
      sonRefuse();

      Serial.println("ACCESS DENIED!");
      Serial.println("Unknown card.");

      delay(1000);

      // Return to waiting screen
      afficherEtat(0);

      Serial.println("Approchez une carte...");
    }
  }
}
