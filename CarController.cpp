#include "CarController.h"

CarController::CarController(MotionControl& motion, Vader3Gamepad& gamepad, ObstacleSensor* sensor)
    : motion(motion), gamepad(gamepad), obstacleSensor(sensor)
{
    enabled = true;
    turboMode = false;
    autopilotEnabled = false;
    lastTurboPress = 0;
    lastYState = false;
    lastStartState = false;
    deadzone = 15;
    minThrottleForTurn = 20;
    lastDebugPrint = 0;
    debugInterval = 2000;  // печатать отладку раз в 2 секунды
}

void CarController::begin() {
    Serial.println("CarController initialized");
    Serial.println("Controls:");
    Serial.println("  Left Stick - Drive");
    Serial.println("  A - STOP");
    Serial.println("  B - FORWARD (full speed)");
    Serial.println("  X - BACKWARD (full speed)");
    Serial.println("  LB - TURN LEFT");
    Serial.println("  RB - TURN RIGHT");
    Serial.println("  Y - TURBO MODE (press alone)");
}

void CarController::setTurbo(bool turbo) {
    turboMode = turbo;
    motion.setTurbo(turbo);
    if (turbo) {
        Serial.println("⚡ TURBO MODE ACTIVATED! Speed: 0-200");
    } else {
        Serial.println("🐢 NORMAL MODE. Speed: 0-100");
    }
}

void CarController::toggleTurbo() {
    setTurbo(!turboMode);
}

void CarController::applyDeadzone(int& x, int& y) {
    if (abs(x) < deadzone) x = 0;
    if (abs(y) < deadzone) y = 0;
}

void CarController::handleTurboButton() {
    bool yPressed = gamepad.pressed(BTN_Y);

    // Детекция фронта (нажатие): был 0, стал 1
    if (yPressed && !lastYState && (millis() - lastTurboPress > 200)) {
        toggleTurbo();
        lastTurboPress = millis();
    }
    lastYState = yPressed;
}

void CarController::handleButtonCommands() {
    // Кнопки имеют приоритет над стиком
    if (gamepad.pressed(BTN_A)) {
        motion.stop();
        return;
    }
    
    int maxSpeed = turboMode ? 200 : 100;
    
    if (gamepad.pressed(BTN_B)) {
        motion.forward(maxSpeed);
        return;
    }
    if (gamepad.pressed(BTN_X)) {
        motion.backward(maxSpeed);
        return;
    }
    if (gamepad.pressed(BTN_LB)) {
        motion.turnRight(maxSpeed);
        return;
    }
    if (gamepad.pressed(BTN_RB)) {
        motion.turnLeft(maxSpeed);
        return;
    }
}

void CarController::processStickValues(int leftX, int leftY, int& throttle, int& steering) {
    // Инверсия осей (зависит от того, как вы держите геймпад)
    throttle = -leftY;   // вверх стика = вперед
    steering = -leftX;   // влево стика = поворот налево
    
    // При движении назад инвертируем поворот (логика автомобиля)
    if (throttle < 0) {
        steering = -steering;
    }
    
    // Плавное ограничение поворота
    int maxSteering = abs(throttle);
    
    // Поворот на месте (добавляем минимальный газ)
    if (throttle == 0 && steering != 0) {
        throttle = (steering > 0) ? minThrottleForTurn : -minThrottleForTurn;
        maxSteering = abs(throttle);
    }
    
    // Ограничиваем поворот величиной газа
    if (abs(steering) > maxSteering) {
        steering = (steering > 0) ? maxSteering : -maxSteering;
    }
}

void CarController::handleStickControl() {
    // Проверка препятствий
    if (obstacleSensor && obstacleSensor->isObstacle()) {
        motion.stop();
        return;
    }

    int leftX = gamepad.getLeftX();
    int leftY = gamepad.getLeftY();

    // Применяем мертвую зону
    applyDeadzone(leftX, leftY);

    // Если стик в центре — останавливаемся
    if (leftX == 0 && leftY == 0) {
        motion.stop();
        return;
    }

    int throttle, steering;
    processStickValues(leftX, leftY, throttle, steering);

    // Отправляем команду в MotionControl
    motion.driveSilent(throttle, steering);
}

void CarController::setAutopilot(bool enable) {
    autopilotEnabled = enable;
    if (enable) {
        Serial.println("🤖 AUTOPILOT ON");
    } else {
        Serial.println("👤 MANUAL MODE");
    }
}

void CarController::handleAutopilot() {
    if (!obstacleSensor) {
        motion.stop();
        return;
    }

    int autopilotSpeed = (turboMode ? 200 : 100) / 2; // половина от текущей макс скорости

    bool leftObs = obstacleSensor->isLeftObstacle();
    bool rightObs = obstacleSensor->isRightObstacle();

    if (leftObs || rightObs) {
        motion.stop();
        delay(100);

        // Отъезжаем немного назад
        motion.backward(autopilotSpeed / 2);
        delay(200);
        motion.stop();
        delay(100);

        // Крутимся в сторону, противоположную препятствию
        if (leftObs) {
            // Препятствие слева -> крутимся влево (от него)
            motion.turnLeft(autopilotSpeed);
        } else if (rightObs) {
            // Препятствие справа -> крутимся вправо (от него)
            motion.turnRight(autopilotSpeed);
        }
        delay(300); // время поворота
        motion.stop();
    } else {
        // Нет препятствий - едем вперед
        motion.forward(autopilotSpeed);
    }
}

void CarController::update() {
    if (!enabled) return;

    // Обновляем состояние геймпада
    gamepad.update();

    // Если геймпад не подключен — останавливаемся
    if (!gamepad.isConnected()) {
        static unsigned long lastWarn = 0;
        if (millis() - lastWarn > 1000) {
            Serial.println("⏳ Waiting for gamepad...");
            lastWarn = millis();
        }
        motion.stop();
        return;
    }

    // Проверка кнопки START для автопилота
    bool startPressed = gamepad.pressed(BTN_START);
    if (startPressed && !lastStartState) {
        setAutopilot(!autopilotEnabled);
    }
    lastStartState = startPressed;

    // Любое ручное управление отключает автопилот
    bool anyManualInput = gamepad.pressed(BTN_A) || gamepad.pressed(BTN_B) ||
                          gamepad.pressed(BTN_X) || gamepad.pressed(BTN_LB) ||
                          gamepad.pressed(BTN_RB) ||
                          abs(gamepad.getLeftX()) > deadzone ||
                          abs(gamepad.getLeftY()) > deadzone;

    if (anyManualInput && autopilotEnabled) {
        setAutopilot(false);
    }

    // Если включен автопилот
    if (autopilotEnabled) {
        handleAutopilot();
        return;
    }

    // Обработка турбо-режима
    handleTurboButton();

    // Обработка кнопочных команд (имеют приоритет)
    bool anyButtonPressed = gamepad.pressed(BTN_A) || gamepad.pressed(BTN_B) ||
                            gamepad.pressed(BTN_X) || gamepad.pressed(BTN_LB) ||
                            gamepad.pressed(BTN_RB);

    if (anyButtonPressed) {
        handleButtonCommands();
    } else {
        handleStickControl();
    }

    // Отладка
    if (debugInterval > 0 && (millis() - lastDebugPrint > debugInterval)) {
        Serial.printf("Status: %s | Autopilot: %s",
                      turboMode ? "TURBO" : "NORMAL",
                      autopilotEnabled ? "ON" : "OFF");
        lastDebugPrint = millis();
    }
}