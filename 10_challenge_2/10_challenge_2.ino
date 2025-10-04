#include <Servo.h>
#include <math.h>
#define PIN_SERVO 10
#define PIN_TRIG 12
#define PIN_ECHO 13

Servo myServo;

unsigned long MOVING_TIME = 2000; 
unsigned long moveStartTime;
int angleClosed = 120;   // 닫힌 상태 (수평)
int angleOpen   = 30;    // 열린 상태 (수직에 가까움)

bool isOpen = false;  // 현재 상태 저장

// Cosine easing (0~1 → 0~1 부드럽게)
float easeCosine(float t) {
  return (1 - cos(t * PI)) / 2;
}

// 거리 측정 (cm 단위)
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

// 부드러운 움직임 (Cosine Easing)
void smoothMove(int startAngle, int stopAngle) {
  moveStartTime = millis();
  while (millis() - moveStartTime <= MOVING_TIME) {
    float t = (float)(millis() - moveStartTime) / MOVING_TIME; // 0~1
    float s = easeCosine(t);  // 코사인 보간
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
    // 차량 접근 → 차단기 올리기
    smoothMove(angleClosed, angleOpen);
    isOpen = true;
  } 
  else if ((dist == -1 || dist >= 20) && isOpen) {
    // 차량 없음 → 차단기 닫기
    smoothMove(angleOpen, angleClosed);
    isOpen = false;
  }

  delay(200);
}
