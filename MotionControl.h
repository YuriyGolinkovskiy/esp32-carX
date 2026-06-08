#ifndef MOTION_CONTROL_H
#define MOTION_CONTROL_H

#include <Arduino.h>
#include "MotorDriver.h"

class MotionControl {
private:
    MotorDriver& leftDriver;   // левый борт (2 мотора)
    MotorDriver& rightDriver;  // правый борт (2 мотора)
    
    int maxSpeed;              // текущая максимальная скорость
    bool turboMode;            // турбо-режим
    bool enabled;              // включено ли управление
    
    // Для оптимизации (отправляем только изменившиеся значения)
    int lastLeftSpeed;
    int lastRightSpeed;
    
    // Константы
    const int NORMAL_MAX = 100;
    const int BOOST_MAX = 200;
    const int MIN_START_NORMAL = 25;
    const int MIN_START_BOOST = 40;
    const int MAX_RAW = 127;   // максимальное значение стика
    
    /**
     * Масштабирует и нормализует значения для дифференциального привода
     */
    void calculateSpeeds(int throttle, int steering, int& leftSpeed, int& rightSpeed);
    
public:
    /**
     * Конструктор
     * @param left - драйвер левого борта
     * @param right - драйвер правого борта
     */
    MotionControl(MotorDriver& left, MotorDriver& right);
    
    /**
     * Включить/выключить управление
     */
    void enable() { enabled = true; }
    void disable() { enabled = false; stop(); }
    bool isEnabled() const { return enabled; }
    
    /**
     * Управление турбо-режимом
     */
    void setTurbo(bool turbo);
    void toggleTurbo();
    bool isTurbo() const { return turboMode; }
    
    /**
     * Установить максимальную скорость (если не хотите использовать турбо)
     */
    void setMaxSpeed(int speed);
    
    /**
     * Главный метод управления - дифференциальный привод
     * @param throttle - газ (-127..127) положительный = вперед
     * @param steering - поворот (-127..127) положительный = вправо
     */
    void drive(int throttle, int steering);
    
    /**
     * Простые команды движения
     */
    void forward(int speed);
    void backward(int speed);
    void turnLeft(int speed);
    void turnRight(int speed);
    void stop();
    
    /**
     * Плавное движение с оптимизацией (отправляет только изменившиеся значения)
     */
    void driveSilent(int throttle, int steering);
    
    /**
     * Аварийная остановка (мгновенно выключает драйверы)
     */
    void emergencyStop();
};

#endif