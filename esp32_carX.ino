#include "globals.h"
#include "Motor.h"
#include "MotorDriver.h"
#include "MotionControl.h"
#include "CarController.h"
#include "Vader3Gamepad.h"
#include "ObstacleSensor.h"

// ========== МОТОРЫ ==========
Motor leftFront(PWMA1, AIN1, AIN2);
Motor leftRear(PWMB1, BIN1, BIN2);
Motor rightFront(PWMA2, AIN3, AIN4);
Motor rightRear(PWMB2, BIN3, BIN4);

// ========== ДРАЙВЕРЫ ==========
MotorDriver leftDriver(leftFront, leftRear, STBY1);
MotorDriver rightDriver(rightFront, rightRear, STBY2);

// ========== ДАТЧИКИ ПРЕПЯТСТВИЙ ==========
ObstacleSensor obstacleSensor(OBSTACLE_LEFT, OBSTACLE_RIGHT);

// ========== УПРАВЛЕНИЕ ==========
MotionControl motion(leftDriver, rightDriver);
Vader3Gamepad gamepad;
CarController car(motion, gamepad, &obstacleSensor);

// ========== НЕБЛОКИРУЮЩИЙ ЦИКЛ ==========
unsigned long lastUpdate = 0;
const unsigned long updateInterval = 20; // мс

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Инициализация датчиков препятствий
    obstacleSensor.begin();

    // Инициализация железа
    leftDriver.begin();
    rightDriver.begin();

    // Инициализация геймпада
    gamepad.begin();

    // Настройка контроллера
    car.begin();
    car.setDeadzone(15);
    car.setDebugInterval(2000);

    Serial.println("✅ Car ready!");
}

void loop() {
    if (millis() - lastUpdate >= updateInterval) {
        lastUpdate = millis();
        car.update();
    }
}