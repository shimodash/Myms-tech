# M5Stack NFCタグライター

M5Stack Core（Basic/Gray）とM5Stack RFID 2 Unit（WS1850S/MFRC522 I2C）を使用し、NFCタグのNDEFデータを削除または選択したURLへ書き込むArduinoスケッチです。

![M5StackとRFID 2 Unit](m5stack_rfid2.jpg)

既存のNDEFデータは書き込み時に置き換えられます。

## 選択項目

1. Erase
2. https://omisoka-hackathon.connpass.com/event/414680/
3. https://www.pref.kanagawa.jp/osirase/0604/robolink/index.html
4. https://wiki.nicotech.jp/nico_tech/index.php?NT%E6%B9%98%E5%8D%972026
5. https://shimodash.github.io/Myms-tech/

項目は [m5stack_rfid2.ino](m5stack_rfid2.ino) の `kNfcOptions` 配列で変更できます。

## 必要なもの

- M5Stack Core（Basic/Gray）
- M5Stack RFID 2 Unit（MFRC522 I2C版）
- Mifare ClassicまたはMifare Ultralight等、NDEFへ対応したNFCタグ
- USBケーブル
- Arduino CLIまたはArduino IDE

## 配線

M5Stack CoreのPort A（I2C）へRFID 2 Unitを接続します。

![配線例](m5stack_rfid2.jpg)

- I2Cアドレス: `0x28`
- SDA: GPIO21
- SCL: GPIO22

スケッチ内の次の設定を使用しています。

```cpp
Wire.begin(21, 22);
MFRC522 mfrc522(0x28);
```

## ソフトウェア構成

### 使用ライブラリ

- M5Unified
- MFRC522_I2C（このスケッチフォルダー内）
- NfcAdapter（このスケッチフォルダー内）
- NDEF関連ライブラリ（このスケッチフォルダー内）

### 画面表示

画面回転は次の設定です。

```cpp
M5.Display.setRotation(0);
```

起動時には画面に`Place NFC tag`と表示します。タグ検出時は、MFRC522のタグ種別とUIDをシリアルへ出力し、選択画面を表示します。

### 書き込み動作

1. 起動時にMFRC522を初期化します。
2. NFCタグを定期的に検出します。
3. タグを検出すると選択画面を表示します。
4. Aボタンで前の項目、Bボタンで次の項目を選択します。
5. Cボタンで選択項目を確定します。
6. Eraseを選ぶと既存のNDEFデータを削除します。
7. URLを選ぶとNDEF URIレコードを書き込みます。
8. 成功時は短いビープ音、失敗時は長いビープ音を鳴らします。

操作完了後は結果を500ms表示し、その後`Place NFC tag`に戻ります。

## Arduino CLIでビルド

M5Stack Core向けには、次のFQBNと`Huge APP`パーティションを使用します。

```powershell
$cli = "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
$fqbn = "m5stack:esp32:m5stack_core:PartitionScheme=huge_app"
$sketch = "C:\Users\toydoctor\Documents\Arduino\m5stack_rfid2"

& $cli compile --fqbn $fqbn `
  --libraries "C:\Users\toydoctor\Documents\Arduino\libraries" `
  $sketch `
  --output-dir "$sketch\build"
```

ビルド成果物は次のフォルダーに出力されます。

```text
build\m5stack_rfid2.ino.bin
build\m5stack_rfid2.ino.bootloader.bin
build\m5stack_rfid2.ino.partitions.bin
```

## 書き込み

M5StackをUSBで接続し、ポートを確認します。

```powershell
arduino-cli board list
```

COM4へ書き込む例です。

```powershell
$cli = "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
$fqbn = "m5stack:esp32:m5stack_core:PartitionScheme=huge_app"
$sketch = "C:\Users\toydoctor\Documents\Arduino\m5stack_rfid2"

& $cli upload --input-dir "$sketch\build" `
  --fqbn $fqbn `
  --port COM4 `
  $sketch
```

書き込み後、Arduino CLIは自動でボードをリセットします。

## シリアルログ

ボーレートは`115200`です。

```powershell
arduino-cli monitor --port COM4 --config baudrate=115200
```

終了するには`Ctrl+C`を押します。表示例は次のとおりです。

```text
NFC tag writer
PICC type: ...
UID      : ...
Selected: 2/5 1 omisoka-hackathon
https://omisoka-hackathon.connpass.com/event/414680/
Writing fixed URL: https://omisoka-hackathon.connpass.com/event/414680/
Write success
```

## 使用方法

1. M5StackとRFID 2 Unitを接続します。
2. USB経由またはバッテリーでM5Stackを起動します。
3. 画面に`Place NFC tag`が表示されるまで待ちます。
4. NFCタグをRFID 2 Unitの読み取り面へ置きます。
5. Aボタンで項目を戻し、Bボタンで項目を進めます。
6. Cボタンで選択項目を確定します。
7. 結果は`Erased`、`Written`など約500ms表示されます。
8. 書き込んだURLはスマートフォン等のNFCリーダーで確認できます。
