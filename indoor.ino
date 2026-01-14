#define BLYNK_TEMPLATE_ID "TMPL67y7gv_Cw"
#define BLYNK_TEMPLATE_NAME "OutDoor"
#define BLYNK_AUTH_TOKEN "F8saKfoGSD2EcKat_OmU-rw3G_mKyL8G"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>
BlynkTimer timer; 
// Định nghĩa thông tin WiFi
char ssid[] = "HA131NMC";
char pass[] = "HA131NMC";

Servo myServo;

// Định nghĩa các chân
const int touchPin1 = 12;      // Chân OUT của TTP223
const int motorEnableA = 14;   // Chân ENA của L298N
const int motorIn1 = 27;       // Chân IN1 của L298N
const int motorIn2 = 26;       // Chân IN2 của L298N

const int touchPin2 = 34;      // Chân OUT của TTP223
const int motorEnableB = 32; 
const int motorIn3 = 25;       // Chân IN1 của L298N
const int motorIn4 = 33;       // Chân IN2 của L298N

const int touchPin3 = 22; // Chân OUT của TTP223 (thay vì 16)
const int led_pin = 23;   // LED (thay vì 17)
const int ledPin2 = 19;
#define LIGHT_SENSOR_DO_PIN 13
// Biến điều khiển hướng quay động cơ
bool motorDirection1 = false; // Trạng thái hướng động cơ 1
bool motorDirection2 = false; // Trạng thái hướng động cơ 2

bool servoState = false; // Trạng thái servo (false: 0 độ, true: 90 độ)
void checkLightSensor() {
  int lightDetected = digitalRead(LIGHT_SENSOR_DO_PIN);

  if (lightDetected == LOW) { // Nếu cảm biến phát hiện ánh sáng
    digitalWrite(led_pin, LOW); // Bật LED
    Serial.println("Ánh sáng được phát hiện");
    Blynk.virtualWrite(V3, 1);
  } else {
    digitalWrite(led_pin, HIGH); // Tắt LED
    Serial.println("Không có ánh sáng đáng kể.");
    Blynk.virtualWrite(V3, 0);
  }
}

void setup() {
  // Khởi động Serial và kết nối WiFi
  Serial.begin(115200);
  Serial.println("Connecting to WiFi...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Connected to Blynk");

  myServo.attach(18);
  pinMode(touchPin3, INPUT);
  pinMode(led_pin, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(LIGHT_SENSOR_DO_PIN, INPUT);
   digitalWrite(led_pin, LOW);
    digitalWrite(ledPin2, LOW);
  // Cấu hình chân
  pinMode(touchPin1, INPUT);
  pinMode(motorEnableA, OUTPUT);
  pinMode(motorIn1, OUTPUT);
  pinMode(motorIn2, OUTPUT);

  pinMode(touchPin2, INPUT);
  pinMode(motorEnableB, OUTPUT);
  pinMode(motorIn3, OUTPUT);
  pinMode(motorIn4, OUTPUT);

  // Tắt động cơ ban đầu
  digitalWrite(motorEnableA, LOW);
  digitalWrite(motorIn1, LOW);
  digitalWrite(motorIn2, LOW);
  digitalWrite(motorEnableB, LOW);
  digitalWrite(motorIn3, LOW);
  digitalWrite(motorIn4, LOW);
   timer.setInterval(2000L, checkLightSensor);
}


// Hàm điều khiển động cơ
void controlMotor(int duration, bool direction, int enablePin, int in1, int in2) {
  digitalWrite(enablePin, HIGH);
  if (direction) {
    // Quay lùi
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } else {
    // Quay tới
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  }
  delay(duration); // Quay trong khoảng thời gian được chỉ định
  // Dừng động cơ
  digitalWrite(enablePin, LOW);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
}

// Xử lý tín hiệu từ Virtual Pin V0 (Điều khiển động cơ 1)
BLYNK_WRITE(V4) {
  int state = param.asInt();  // Lấy trạng thái của nút nhấn
  if (state == 1) {
    motorDirection1 = !motorDirection1; // Đổi hướng quay của động cơ 1
    controlMotor(2300, motorDirection1, motorEnableA, motorIn1, motorIn2); // Điều khiển động cơ 1
  }else{
    motorDirection1 = !motorDirection1; // Đổi hướng quay của động cơ 1
    controlMotor(2300, motorDirection1, motorEnableA, motorIn1, motorIn2); // Điều khiển động cơ 1
  }
}

// Xử lý tín hiệu từ Virtual Pin V1 (Điều khiển động cơ 2)
BLYNK_WRITE(V5) {
  int state = param.asInt();  // Lấy trạng thái của nút nhấn
  if (state == 1) {
    motorDirection2 = !motorDirection2; // Đổi hướng quay của động cơ 2
    controlMotor(900, motorDirection2, motorEnableB, motorIn3, motorIn4); // Điều khiển động cơ 2
    digitalWrite(ledPin2, HIGH);  // Bật LED
  }else{
     motorDirection2 = !motorDirection2; // Đổi hướng quay của động cơ 2
    controlMotor(900, motorDirection2, motorEnableB, motorIn3, motorIn4); // Điều khiển động cơ 2
     digitalWrite(ledPin2, LOW);  // Bật LED
  }
}
BLYNK_WRITE(V7) {
  int state = param.asInt();  // Lấy trạng thái của nút nhấn
  if (state == 1) {     // Nếu công tắc bật, servo quay 90 độ
    digitalWrite(ledPin2, HIGH);  // Bật LED
    Serial.println("bat");
  } else {
   
    digitalWrite(ledPin2, LOW);  // Bật LED
    Serial.println("tat");
  }
}
BLYNK_WRITE(V6) {
  int state = param.asInt();  // Lấy trạng thái của nút nhấn
  if (state == 1) {
    myServo.write(120);        // Nếu công tắc bật, servo quay 90 độ
    
    Serial.println("Servo quay 90 độ.");
  } else {
    myServo.write(0);       // Nếu công tắc tắt, servo quay 180 độ
   
    Serial.println("Servo quay 180 độ.");
  }
}


void loop() {
  Blynk.run();
  timer.run();
  // Kiểm tra cảm biến TTP223 đầu tiên	-+*
  if (digitalRead(touchPin1) == HIGH) {
    motorDirection1 = !motorDirection1; // Đổi hướng quay
    controlMotor(2300, motorDirection1, motorEnableA, motorIn1, motorIn2); // Điều khiển động cơ 1
    delay(500); // Debounce
  }

  // Kiểm tra cảm biến TTP223 thứ 2
  if (digitalRead(touchPin2) == HIGH) {
    motorDirection2 = !motorDirection2; // Đổi hướng quay
    controlMotor(900, motorDirection2, motorEnableB, motorIn3, motorIn4); // Điều khiển động cơ 2
    delay(500); // Debounce
  }

  if (digitalRead(touchPin3) == HIGH) {
    servoState = !servoState;  // Đổi trạng thái servo

    // Nếu trạng thái servo là false, quay đến 90 độ, nếu true quay đến 0 độ
    if (servoState) {
      myServo.write(120);  // Quay servo đến 90 độ

      Serial.println("Servo quay 90 độ.");
    } else {
      myServo.write(0);   // Quay servo về 0 độ

      Serial.println("Servo quay về 0 độ.");
    }

    delay(500); // Debounce, tránh chạm quá nhanh
  }


  // int lightDetected = digitalRead(LIGHT_SENSOR_DO_PIN);

  // if (lightDetected == LOW) { // Nếu cảm biến phát hiện ánh sáng
  //   digitalWrite(led_pin, LOW); // Bật LED
  //   Serial.println("Ánh sáng được phát hiện");
  //   Blynk.virtualWrite(V3, 1);
  // } else {
  //   digitalWrite(led_pin, HIGH); // Tắt LED
  //   Serial.println("Không có ánh sáng đáng kể.");
  //    Blynk.virtualWrite(V3, 0);
  // }

  delay(300); // Giảm tải cho vi điều khiển
  // Hiển thị trạng thái trên Serial Monitor
  // Serial.print("MotorDirection1: ");
  // Serial.println(motorDirection1);
  // Serial.print("MotorDirection2: ");
  // Serial.println(motorDirection2);
}
