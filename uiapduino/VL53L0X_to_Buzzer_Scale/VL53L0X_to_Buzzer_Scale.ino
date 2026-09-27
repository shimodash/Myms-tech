/*
 * VL53L0X_to_Buzzer_Scale.ino — 距離センサーの値でブザーの音階を変える
 *
 * VL53L0Xの測距値(0〜8190mm想定)を「ドレミファソラシド」8段階の
 * 音階インデックスにマッピングし、対応する音をブザーで鳴らします。
 * 距離が近いほど低い音（ド）、遠いほど高い音（高いド）になります。
 *
 * 配線:
 *   VL53L0X SDA → I2C SDA (PC1 / D3)
 *   VL53L0X SCL → I2C SCL (PC2 / D4)
 *   VL53L0X の I2Cプルアップ: 4.7kOhm推奨
 *   ブザー → A3 (BUZZER_PIN)
 */

#include <Wire.h>
#include <VL53L0X.h>
#include <WebHID.h>
#include "Hid.h"

#define BUZZER_PIN A3

// センサー値の想定レンジ（mm）
#define SENSOR_MIN 100
#define SENSOR_MAX 300

// ドレミファソラシド (C4 スケール)
static const unsigned int scale[] = {
  262,  // C4 ド
  294,  // D4 レ
  330,  // E4 ミ
  349,  // F4 ファ
  392,  // G4 ソ
  440,  // A4 ラ
  494,  // B4 シ
  523,  // C5 ド
};
static const int SCALE_LEN = 8;

VL53L0X sensor;

void setup()
{
  WebHID.begin();
  delay(5000);

  hid.Clear();
  hid.Println("VL53L0X -> Buzzer Scale");
  hid.Println("---");

  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin();

  sensor.setTimeout(500);
  if (!sensor.init())
  {
    hid.Println("Failed to detect and initialize sensor!");
    while (1) {}
  }
  sensor.startContinuous();

  while (true)
  {
    uint16_t range = sensor.readRangeContinuousMillimeters();

    if (sensor.timeoutOccurred())
    {
      hid.Println("TIMEOUT");
      delay(50);
      continue;
    }

    // 0〜8190 の範囲にクランプ
    uint16_t clamped = range;
    if (clamped < SENSOR_MIN) clamped = SENSOR_MIN;
    if (clamped > SENSOR_MAX) clamped = SENSOR_MAX;

    // 距離を音階インデックス(0〜7)にマッピング
    int noteIndex = map(clamped, SENSOR_MIN, SENSOR_MAX, 0, SCALE_LEN - 1);
    noteIndex = constrain(noteIndex, 0, SCALE_LEN - 1);

    hid.Print("Range: ");
    hid.Print((int)range);
    hid.Print(" mm  Note: ");
    hid.Print(noteIndex);
    hid.Print(" (");
    hid.Print((int)scale[noteIndex]);
    hid.Println(" Hz)");

    // 150 ms 鳴らして自動停止（tone() 内部で delay(150) が走る）
    tone(BUZZER_PIN, scale[noteIndex], 150);

    // 次の測定までの短い無音区間
    delay(50);
  }
}

void loop() {}
