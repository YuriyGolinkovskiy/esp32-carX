#ifndef CAR_CONTROLLER_H
#define CAR_CONTROLLER_H

#include <Arduino.h>
#include "MotionControl.h"
#include "Vader3Gamepad.h"
#include "ObstacleSensor.h"

class CarController {
private:
    MotionControl& motion;
    Vader3Gamepad& gamepad;
    ObstacleSensor* obstacleSensor;
    
    // Состояние робота
    bool enabled;
    bool turboMode;
    bool autopilotEnabled;
    unsigned long lastTurboPress;
    bool lastYState;  // для детекции фронта кнопки Y
    bool lastStartState; // для детекции кнопки START

    // Настройки управления
    int deadzone;
    int minThrottleForTurn;  // минимальный газ для поворота на месте
    
    // Для отладки
    unsigned long lastDebugPrint;
    int debugInterval;
    
    // Приватные методы
    void handleTurboButton();
    void handleButtonCommands();
    void handleStickControl();
    void processStickValues(int leftX, int leftY, int& throttle, int& steering);
    void applyDeadzone(int& x, int& y);
    
public:
    /**
     * Конструктор контроллера
     * @param motion - ссылка на объект управления движением
     * @param gamepad - ссылка на объект геймпада
     * @param sensor - указатель на объект датчиков препятствий (опционально)
     */
    CarController(MotionControl& motion, Vader3Gamepad& gamepad, ObstacleSensor* sensor = nullptr);
    
    /**
     * Инициализация (вызывать в setup)
     */
    void begin();
    
    /**
     * Основной цикл (вызывать в loop)
     */
    void update();

    /**
     * Управление автопилотом
     */
    void setAutopilot(bool enable);
    bool isAutopilot() const { return autopilotEnabled; }

        /**
     * Настройки управления
     */
    void setDeadzone(int dz) { deadzone = dz; }
    void setDebugInterval(int ms) { debugInterval = ms; }

private:
    void handleAutopilot();
    
    /**
     * Включить/выключить контроллер
     */
    void enable() { enabled = true; }
    void disable() { enabled = false; motion.stop(); }
    bool isEnabled() const { return enabled; }
    
    /**
     * Управление турбо-режимом
     */
    void setTurbo(bool turbo);
    void toggleTurbo();
    bool isTurbo() const { return turboMode; }
    
    /**
     * Прямые команды (для тестирования или автономного режима)
     */
    void commandForward(int speed) { motion.forward(speed); }
    void commandBackward(int speed) { motion.backward(speed); }
    void commandTurnLeft(int speed) { motion.turnLeft(speed); }
    void commandTurnRight(int speed) { motion.turnRight(speed); }
    void commandStop() { motion.stop(); }
};

#endif