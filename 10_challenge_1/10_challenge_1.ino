#include <Servo.h>
#include <math.h>
#define PIN_SERVO 10
#define PIN_TRIG 12
#define PIN_ECHO 13

Servo myServo;

unsigned long MOVING_TIME = 2000; 
unsigned long moveStartTime;
int angleClosed = 120;  
int angleOpen   = 30; 

bool isOpen = false;  // 현재 차단기 상태 (false=닫힘, true=열림)

// sigmoid 함수 (입력 t: 0~1 → 출력: 0~1 부드러운 곡선)
float sigmoid(float x) {
  return 1.0 / (1.0 + exp(-x));
}

// 거리 측정 함수 (cm 단위)
long getDistance() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duration = pulseIn(PIN_ECHO, HIGH, 30000); 
  if (duration == 0) return -1; 
  return duration * 0.034 / 2; 
}

// 시그모이드 기반 서보 부드러운 움직임
void smoothMove(int startAngle, int stopAngle) {
  moveStartTime = millis();
  while (millis() - moveStartTime <= MOVING_TIME) {
    float t = (float)(millis() - moveStartTime) / MOVING_TIME; // 0~1
    float s = sigmoid((t - 0.5) * 6); // 곡선 완만하게 (기존 10 → 6)
    int angle = startAngle + (stopAngle - startAngle) * s;
    myServo.write(angle);
    delay(20);
  }
}

void setup() {
  myServo.attach(PIN_SERVO);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  myServo.write(angleClosed); 
}

void loop() {
  long dist = getDistance();

  if (dist > 0 && dist < 20 && !isOpen) {
    // 차량 접근했고 아직 안 열렸으면 → 열기
    smoothMove(angleClosed, angleOpen);
    isOpen = true;
  } 
  else if ((dist == -1 || dist >= 20) && isOpen) {
    // 차량 없고 아직 안 닫혔으면 → 닫기
    smoothMove(angleOpen, angleClosed);
    isOpen = false;
  }

  delay(200);
}
