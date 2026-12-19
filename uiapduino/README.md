# uiapduino

このフォルダは、Arduino互換ボードの「uiapduino」向けのスケッチを格納しています。

## 概要

`uiapduino` は、uiapduinoマイコン制御用のサンプルスケッチです。
シリアルや入出力ピンを使った簡単な制御・テスト用途を想定しています。リポジトリ内のソースは主にArduinoのスケッチで書かれています。

## 必要環境

- Arduino IDE または PlatformIO
- Arduino 互換ボード（UIAPduino）
- 必要に応じて追加ライブラリ（スケッチ内の include を確認してください）

## インストール・ビルド方法

1. このフォルダ全体を Arduino のスケッチフォルダへコピーするか、Arduino IDE で `uiapduino.ino`（または対応するスケッチファイル）を開きます。
2. ツール -> ボード から使用するボードを選択します。
3. シリアルポートを選択して、アップロードを実行します。

PlatformIO を使う場合は、プロジェクトルートに `platformio.ini` を配置してビルド/アップロードしてください。

## フォルダ構成

```text
uiapduino/
├── README.md                         # このフォルダの説明
├── VL53L0X_to_Buzzer_Scale/
│   ├── VL53L0X_to_Buzzer_Scale.ino  # 距離センサーの値でブザー音階を演奏
│   ├── Hid.cpp
│   └── Hid.h
├── demo_pikokey_hid_hw/
│   ├── README.md                     # CH32V003 USB HIDキーボードデモ
│   ├── pikokey.c
│   ├── funconfig.h
│   ├── usb_config.h
│   ├── Makefile
│   ├── uiap-button-Body.stl          # ボタン部品（3Dモデル）
│   └── uiap-button-Body.3mf          # ボタン部品（3MF）
├── uiap_joycon_servo_buzzer/
│   ├── README.md                     # ジョイコンとサーボ・ブザー制御
│   └── uiap_joycon_servo_buzzer.ino
├── uiap_neopixel_scroll_text/
│   ├── README.md                     # NeoPixelテキストスクロール表示
│   └── uiap_neopixel_scroll_text.ino
├── uiap_pistol/
│   └── uiap_pistol.ino               # ボタン操作でピストル音とLED制御
└── uiap_tone_game_servo/
    ├── Readme.md                     # LED反応ゲーム
    ├── uiap_tone_game_servo.ino
    ├── pitches.h
    └── uiapduino_tone_game.png
```

## 使用上の注意

- 実機に接続して動作させる際は、電源や配線に注意してください。短絡や過電流によりボードを破損する恐れがあります。
- センサや外部回路を接続する場合は、データシートに従った配線・電圧で行ってください。

## 貢献

バグ報告や改善提案、プルリクエストは歓迎です。Issue を作成してください。

## ライセンス

特に指定がない場合はリポジトリのライセンスに従います。
