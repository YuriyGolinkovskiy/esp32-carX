#include "MotorDriver.h"

MotorDriver::MotorDriver(Motor& m1, Motor& m2, int stby)
    : motorA(m1), motorB(m2), stby_pin(stby), enabled(false), lastSpeedA(0), lastSpeedB(0)
{
}

void MotorDriver::begin() {
    pinMode(stby_pin, OUTPUT);
    enable();
}

void MotorDriver::enable() {
    digitalWrite(stby_pin, HIGH);
    enabled = true;
}

void MotorDriver::disable() {
    digitalWrite(stby_pin, LOW);
    enabled = false;
}

void MotorDriver::setSpeed(int speedA, int speedB) {
    if (!enabled) {
        // Если драйвер выключен, игнорируем команды
        return;
    }
    
    // Обновляем только если скорость изменилась (оптимизация)
    if (speedA != lastSpeedA || speedB != lastSpeedB) {
        motorA.setSpeed(speedA);
        motorB.setSpeed(speedB);
        lastSpeedA = speedA;
        lastSpeedB = speedB;
    }
}

void MotorDriver::setSpeedBoth(int speed) {
    setSpeed(speed, speed);
}

void MotorDriver::stop() {
    setSpeed(0, 0);
}

void MotorDriver::emergencyStop() {
    disable();  // выключаем питание драйвера
    lastSpeedA = 0;
    lastSpeedB = 0;
}