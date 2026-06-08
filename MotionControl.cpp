#include "MotionControl.h"

MotionControl::MotionControl(MotorDriver& left, MotorDriver& right)
    : leftDriver(left), rightDriver(right)
{
    maxSpeed = NORMAL_MAX;
    turboMode = false;
    enabled = true;
    lastLeftSpeed = 0;
    lastRightSpeed = 0;
}

void MotionControl::setTurbo(bool turbo) {
    turboMode = turbo;
    maxSpeed = turbo ? BOOST_MAX : NORMAL_MAX;
}

void MotionControl::toggleTurbo() {
    setTurbo(!turboMode);
}

void MotionControl::setMaxSpeed(int speed) {
    maxSpeed = constrain(speed, 0, BOOST_MAX);
    turboMode = (maxSpeed > NORMAL_MAX);
}

void MotionControl::calculateSpeeds(int throttle, int steering, int& leftSpeed, int& rightSpeed) {
    // ===== ДИФФЕРЕНЦИАЛЬНЫЙ ПРИВОД =====
    int leftRaw = throttle + steering;
    int rightRaw = throttle - steering;
    
    // ===== НОРМАЛИЗАЦИЯ (сохраняем пропорции, но не выходим за 127) =====
    int maxAbs = max(abs(leftRaw), abs(rightRaw));
    if (maxAbs > MAX_RAW) {
        leftRaw = leftRaw * MAX_RAW / maxAbs;
        rightRaw = rightRaw * MAX_RAW / maxAbs;
    }
    
    // ===== МАСШТАБИРОВАНИЕ до текущей максимальной скорости =====
    leftSpeed = leftRaw * maxSpeed / MAX_RAW;
    rightSpeed = rightRaw * maxSpeed / MAX_RAW;
    
    // ===== МИНИМАЛЬНАЯ СКОРОСТЬ ДЛЯ СТАРТА =====
    int minStart = turboMode ? MIN_START_BOOST : MIN_START_NORMAL;
    
    if (leftSpeed != 0 && abs(leftSpeed) < minStart) {
        leftSpeed = (leftSpeed > 0) ? minStart : -minStart;
    }
    if (rightSpeed != 0 && abs(rightSpeed) < minStart) {
        rightSpeed = (rightSpeed > 0) ? minStart : -minStart;
    }
}

void MotionControl::drive(int throttle, int steering) {
    if (!enabled) return;
    
    // Ограничиваем входные значения
    throttle = constrain(throttle, -MAX_RAW, MAX_RAW);
    steering = constrain(steering, -MAX_RAW, MAX_RAW);
    
    int leftSpeed, rightSpeed;
    calculateSpeeds(throttle, steering, leftSpeed, rightSpeed);
    
    // Отправляем драйверам
    leftDriver.setSpeedBoth(leftSpeed);
    rightDriver.setSpeedBoth(rightSpeed);
}

void MotionControl::driveSilent(int throttle, int steering) {
    if (!enabled) return;
    
    throttle = constrain(throttle, -MAX_RAW, MAX_RAW);
    steering = constrain(steering, -MAX_RAW, MAX_RAW);
    
    int leftSpeed, rightSpeed;
    calculateSpeeds(throttle, steering, leftSpeed, rightSpeed);
    
    // Отправляем только если изменилось
    if (leftSpeed != lastLeftSpeed || rightSpeed != lastRightSpeed) {
        lastLeftSpeed = leftSpeed;
        lastRightSpeed = rightSpeed;
        
        leftDriver.setSpeedBoth(leftSpeed);
        rightDriver.setSpeedBoth(rightSpeed);
        
        // Отладка
        if (leftSpeed != 0 || rightSpeed != 0) {
            Serial.printf("L:%3d R:%3d [%s]\n", leftSpeed, rightSpeed, turboMode ? "BOOST" : "NORMAL");
        }
    }
}

void MotionControl::forward(int speed) {
    speed = constrain(speed, 0, maxSpeed);
    drive(speed, 0);
}

void MotionControl::backward(int speed) {
    speed = constrain(speed, 0, maxSpeed);
    drive(-speed, 0);
}

void MotionControl::turnLeft(int speed) {
    speed = constrain(speed, 0, maxSpeed);
    drive(0, -speed);  // отрицательный steering = поворот налево
}

void MotionControl::turnRight(int speed) {
    speed = constrain(speed, 0, maxSpeed);
    drive(0, speed);   // положительный steering = поворот направо
}

void MotionControl::stop() {
    drive(0, 0);
    lastLeftSpeed = 0;
    lastRightSpeed = 0;
}

void MotionControl::emergencyStop() {
    enabled = false;
    leftDriver.emergencyStop();
    rightDriver.emergencyStop();
    lastLeftSpeed = 0;
    lastRightSpeed = 0;
}