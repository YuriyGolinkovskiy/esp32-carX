#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <Arduino.h>
#include "Motor.h"

class MotorDriver {
private:
    Motor& motorA;      // первый мотор на драйвере
    Motor& motorB;      // второй мотор на драйвере
    int stby_pin;       // пин standby (общий для обоих моторов)
    bool enabled;       // состояние драйвера
    int lastSpeedA;     // для оптимизации (отладки)
    int lastSpeedB;     // для оптимизации (отладки)
    
public:
    /**
     * Конструктор драйвера моторов
     * @param m1 - ссылка на первый мотор
     * @param m2 - ссылка на второй мотор  
     * @param stby - пин standby
     */
    MotorDriver(Motor& m1, Motor& m2, int stby);
    
    /**
     * Инициализация драйвера (настройка пина standby)
     * Вызвать в setup()
     */
    void begin();
    
    /**
     * Включить драйвер (подать питание на моторы)
     */
    void enable();
    
    /**
     * Выключить драйвер (моторы остановятся, экономия энергии)
     */
    void disable();
    
    /**
     * Проверить, включен ли драйвер
     */
    bool isEnabled() const { return enabled; }
    
    /**
     * Установить скорость для обоих моторов
     * @param speedA - скорость первого мотора (-MAX_SPEED..MAX_SPEED)
     * @param speedB - скорость второго мотора (-MAX_SPEED..MAX_SPEED)
     */
    void setSpeed(int speedA, int speedB);
    
    /**
     * Установить одинаковую скорость для обоих моторов
     * @param speed - скорость для обоих моторов
     */
    void setSpeedBoth(int speed);
    
    /**
     * Остановить оба мотора
     */
    void stop();
    
    /**
     * Аварийная остановка (выключает драйвер)
     */
    void emergencyStop();
    
    // Геттеры для отладки
    int getLastSpeedA() const { return lastSpeedA; }
    int getLastSpeedB() const { return lastSpeedB; }
};

#endif