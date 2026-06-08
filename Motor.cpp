#include "Motor.h"

Motor::Motor(int pwm, int in1, int in2) {
  pwm_pin = pwm;
  in1_pin = in1;
  in2_pin = in2;
  
  pinMode(in1_pin, OUTPUT);
  pinMode(in2_pin, OUTPUT);
  
  // Новый API для ESP32 Core 3.x
  ledcAttach(pwm_pin, PWM_FREQ, PWM_RES);
}

void Motor::setSpeed(int speed) {
  // Ограничиваем диапазон PWM (8 бит = 0-255)
  speed = constrain(speed, -255, 255);

  if (speed > 0) {
    digitalWrite(in1_pin, HIGH);
    digitalWrite(in2_pin, LOW);
    ledcWrite(pwm_pin, speed);
  } else if (speed < 0) {
    digitalWrite(in1_pin, LOW);
    digitalWrite(in2_pin, HIGH);
    ledcWrite(pwm_pin, -speed);
  } else {
    digitalWrite(in1_pin, LOW);
    digitalWrite(in2_pin, LOW);
    ledcWrite(pwm_pin, 0);
  }
}

void Motor::stop() {
  setSpeed(0);
}