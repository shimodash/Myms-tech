// Simple NFC URL Writer for M5Stack RFID 2 Unit (WS1850S/MFRC522 I2C)
// M5Stack Core (Basic/Gray) with M5Unified
#include <M5Unified.h>
#include "MFRC522_I2C.h"
#include "NfcAdapter.h"

struct NfcOption {
  const char* label;
  const char* url;
};

const NfcOption kNfcOptions[] = {
  {"Erase", nullptr},
  {"1 omisoka-hackathon", "https://omisoka-hackathon.connpass.com/event/414680/"},
  {"2 kanagawa-pref", "https://www.pref.kanagawa.jp/osirase/0604/robolink/index.html"},
  {"3 Nico-Tech Shonan 2026", "https://wiki.nicotech.jp/nico_tech/index.php?NT%E6%B9%98%E5%8D%972026"},
  {"4 Myms-tech", "https://shimodash.github.io/Myms-tech/"}
};

const int kNfcOptionCount = sizeof(kNfcOptions) / sizeof(kNfcOptions[0]);

MFRC522 mfrc522(0x28);
NfcAdapter nfc = NfcAdapter(&mfrc522);
int tagCheckCount = 0;

enum class AppState {
  WaitingForTag,
  TagFound,
  ShowingResult
};

AppState appState = AppState::WaitingForTag;
unsigned long resultDeadline = 0;
int selectedOption = 0;

void drawText(const char* line) {
  M5.Log.println(line);
  M5.Display.setRotation(0);
  M5.Display.clear();
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setTextWrap(true);
  M5.Display.setTextDatum(textdatum_t::top_left);
  M5.Display.setTextSize(0.75, 1);
  M5.Display.setFont(&fonts::lgfxJapanGothic_40);
  M5.Display.setCursor(0, 0);
  M5.Display.println(line);
}

void logUid(const MFRC522::Uid &uid) {
  Serial.print("UID      :");
  for (byte i = 0; i < uid.size; i++) {
    if (uid.uidByte[i] < 0x10) {
      Serial.print(" 0");
    } else {
      Serial.print(" ");
    }
    Serial.print(uid.uidByte[i], HEX);
  }
  Serial.println();
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.delay(500);
  Wire.begin(21, 22); // M5Stack Core Port A: SDA, SCL
  Serial.begin(115200);
  M5.Display.setRotation(0);

  mfrc522.PCD_Init();
  nfc.begin();

  M5.Log.println("NFC tag writer");
  drawText("Place NFC tag");
}

void drawSelection() {
  char selectionText[160];
  snprintf(
    selectionText,
    sizeof(selectionText),
    "A/B Select  C:Confirm\n%d/%d %s",
    selectedOption + 1,
    kNfcOptionCount,
    kNfcOptions[selectedOption].label
  );
  drawText(selectionText);

  M5.Log.printf(
    "Selected: %d/%d %s\n",
    selectedOption + 1,
    kNfcOptionCount,
    kNfcOptions[selectedOption].label
  );
  if (kNfcOptions[selectedOption].url != nullptr) {
    M5.Log.println(kNfcOptions[selectedOption].url);
  }
}

void nfcWriter() {
  if (appState == AppState::WaitingForTag) {
    // Reduce the NFC polling frequency.
    if (tagCheckCount < 10) {
      tagCheckCount++;
      return;
    }
    tagCheckCount = 0;

    if (!nfc.tagPresent()) {
      return;
    }

    byte piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
    Serial.print("PICC type: ");
    Serial.println(mfrc522.PICC_GetTypeName(piccType));
    logUid(mfrc522.uid);

    appState = AppState::TagFound;
    selectedOption = 0;
    drawSelection();
  }
  else if (appState == AppState::ShowingResult) {
    if (static_cast<long>(millis() - resultDeadline) >= 0) {
      nfc.haltTag();
      appState = AppState::WaitingForTag;
      drawText("Place NFC tag");
    }
  }
}

void loop() {
  M5.update();

  if (appState == AppState::TagFound) {
    if (M5.BtnA.wasPressed()) {
      selectedOption = (selectedOption - 1 + kNfcOptionCount) % kNfcOptionCount;
      drawSelection();
    }
    else if (M5.BtnB.wasPressed()) {
      selectedOption = (selectedOption + 1) % kNfcOptionCount;
      drawSelection();
    }
    else if (M5.BtnC.wasPressed()) {
      bool success;

      if (kNfcOptions[selectedOption].url == nullptr) {
        M5.Log.println("Erasing NDEF data");
        success = nfc.erase();

        if (success) {
          M5.Speaker.tone(4000, 50);
          drawText("Erased");
          M5.Log.println("Erase success");
        } else {
          M5.Speaker.tone(4000, 500);
          drawText("Erase failed");
          M5.Log.println("Erase failed");
        }
      } else {
        M5.Log.printf("Writing fixed URL: %s\n", kNfcOptions[selectedOption].url);
        NdefMessage message = NdefMessage();
        message.addUriRecord(kNfcOptions[selectedOption].url);
        success = nfc.write(message);

        if (success) {
          M5.Speaker.tone(4000, 50);
          drawText("Written");
          M5.Log.println("Write success");
        } else {
          M5.Speaker.tone(4000, 500);
          drawText("Write failed");
          M5.Log.println("Write failed");
        }
      }

      nfc.haltTag();
      appState = AppState::ShowingResult;
      resultDeadline = millis() + 500;
    }
  }

  nfcWriter();
  delay(100);
}
