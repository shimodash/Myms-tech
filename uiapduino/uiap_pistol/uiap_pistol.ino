/**
 * @file uiapduino_pin8.ino
 * @brief ボタン入力をトリガーにピストル音を鳴らし、LEDを0.5秒間ONにするプログラム
 */

// ピン定義
#define BUTTON_PIN 3  // 入力ボタン（プルアップ）
#define LED_PIN    8  // LED出力
#define BUZZER_PIN 12  // ブザー出力

void setup() {
  // 指定された初期化処理
  if (FLASH->STATR & (1<<14)) NVIC_SystemReset();  
  SystemReset_StartMode(Start_Mode_BOOT);  
  
  // ピンモード設定
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 3番ピン：プルアップ入力
  pinMode(8, OUTPUT);                // 8番ピン：LED出力 (元の指定通り '8' と記載)
  pinMode(BUZZER_PIN, OUTPUT);       // 9番ピン：ブザー出力
}

void loop() {
  // 3番ピン（ボタン）が押されて L（LOW）になったか判定
  if (digitalRead(BUTTON_PIN) == LOW) {
    
    // 1. ピストルの音を9番ピンにtone出力
    // 高い周波数から低い周波数へ高速に変化させてピストル音（シューンという降下音）を模擬します
    for (int freq = 2000; freq > 100; freq -= 15) {
      tone(BUZZER_PIN, freq);
      delay(2); // 音の変化のスピード調整
    }
    noTone(BUZZER_PIN); // 音を止める

    // 2. 8番ピンを0.5秒間 H（HIGH）にする
    digitalWrite(LED_PIN, HIGH);
    delay(500); // 0.5秒（500ミリ秒）待機

    // 3. 8番ピンを L（LOW）に戻す
    digitalWrite(LED_PIN, LOW);
  }
}