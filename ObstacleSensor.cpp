#include "ObstacleSensor.h"

ObstacleSensor::ObstacleSensor(uint8_t left, uint8_t right)
    : leftPin(left), rightPin(right) {
}

void ObstacleSensor::begin() {
    pinMode(leftPin, INPUT);
    pinMode(rightPin, INPUT);
}

bool ObstacleSensor::isObstacle() const {
    return isLeftObstacle() || isRightObstacle();
}

bool ObstacleSensor::isLeftObstacle() const {
    return digitalRead(leftPin) == LOW;
}

bool ObstacleSensor::isRightObstacle() const {
    return digitalRead(rightPin) == LOW;
}
