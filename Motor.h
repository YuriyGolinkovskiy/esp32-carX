#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

// ========== НАСТРОЙКИ PWM ==========
#define PWM_FREQ 5000
#define PWM_RES 8  // 8 бит (0-255)

class Motor {
private:
  int pwm_pin;
  int in1_pin;
  int in2_pin;
  
public:
  Motor(int pwm, int in1, int in2);
  void setSpeed(int speed);
  void stop();
};

#endif