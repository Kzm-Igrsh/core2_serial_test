#include <M5Unified.h>

unsigned long lastSendTime = 0;
const unsigned long SEND_INTERVAL = 1000; // 1秒ごとに送信
int counter = 0;

void setup() {
  // M5Unified初期化
  auto cfg = M5.config();
  M5.begin(cfg);
  
  // シリアル通信初期化（115200bps）
  Serial.begin(115200);
  
  // 起動メッセージ
  M5.Display.clear();
  M5.Display.setTextSize(2);
  M5.Display.setCursor(0, 0);
  M5.Display.println("Serial Test");
  M5.Display.println("");
  M5.Display.setTextSize(1);
  M5.Display.println("Waiting for");
  M5.Display.println("serial data...");
  M5.Display.println("");
  M5.Display.println("Sending counter");
  M5.Display.println("every 1 second");
  
  // シリアルモニタにもメッセージ送信
  Serial.println("M5Stack Core2 Serial Test Started");
  Serial.println("Waiting for data...");
}

void loop() {
  M5.update();
  
  // シリアル受信チェック
  if (Serial.available() > 0) {
    String received = Serial.readStringUntil('\n');
    received.trim(); // 改行コードを削除
    
    // 受信データを画面表示
    M5.Display.fillRect(0, 100, 320, 140, BLACK); // 受信エリアをクリア
    M5.Display.setCursor(0, 100);
    M5.Display.setTextSize(1);
    M5.Display.println("Received:");
    M5.Display.setTextSize(2);
    M5.Display.println(received);
    
    // エコーバック
    Serial.print("Echo: ");
    Serial.println(received);
  }
  
  // 1秒ごとにカウンター送信
  unsigned long currentTime = millis();
  if (currentTime - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = currentTime;
    
    // シリアルに送信
    Serial.print("Counter: ");
    Serial.println(counter);
    
    // 画面に送信データ表示
    M5.Display.fillRect(0, 60, 320, 30, BLACK);
    M5.Display.setCursor(0, 60);
    M5.Display.setTextSize(1);
    M5.Display.printf("Sent: Counter = %d", counter);
    
    counter++;
  }
  
  delay(10);
}