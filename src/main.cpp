//消防逃生
//2026.1.13
#include <Arduino.h>
// 定义引脚
const int emergencyLightPin = 2;//应急照明
const int strobeLightPin = 3;//频闪灯
const int pirPin = 6;//人体红外

// 状态变量
bool emergencyState = false;
bool strobeState = false;
unsigned long lastPirTriggerTime = 0; // 上次红外触发时间
const unsigned long PIR_DEBOUNCE_TIME = 1000; // 防抖时间1秒

void setup() {
  Serial.begin(9600);
  
  // 设置输入引脚
  pinMode(pirPin, INPUT_PULLUP);
  // 设置输出引脚
  pinMode(emergencyLightPin, OUTPUT);
  pinMode(strobeLightPin, OUTPUT);
  
  // 初始状态
  digitalWrite(emergencyLightPin, LOW);
  digitalWrite(strobeLightPin, LOW);
}
void checkPIRSensors();
void processSerialCommands();
void loop() {
  //检查人体红外传感器
  checkPIRSensors();
  // 处理串口指令
  processSerialCommands();
  delay(100); 
}

void checkPIRSensors() {
    unsigned long currentTime = millis();
    bool pirState = digitalRead(pirPin);
    
    if (pirState == LOW && (currentTime - lastPirTriggerTime > PIR_DEBOUNCE_TIME)) {
      Serial.println("PIR_1_ON");
      lastPirTriggerTime = currentTime;
    }
}

void processSerialCommands() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    // 处理应急照明灯
    if (command.equals("EMERGENCY_LIGHT_ON")) {
      digitalWrite(emergencyLightPin, HIGH);
      emergencyState = true;
    } 
    else if (command == "EMERGENCY_LIGHT_OFF") {
      digitalWrite(emergencyLightPin, LOW);
      emergencyState = false;
    }
    
    // 处理频闪灯
    else if (command == "STROBE_LIGHT_ON") {
      digitalWrite(strobeLightPin, HIGH);
      strobeState = true;
    }
    else if (command == "STROBE_LIGHT_OFF") {
      digitalWrite(strobeLightPin, LOW);
      strobeState = false;
    }
  }
}