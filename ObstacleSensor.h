#ifndef OBSTACLE_SENSOR_H
#define OBSTACLE_SENSOR_H

#include <Arduino.h>

class ObstacleSensor {
private:
    uint8_t leftPin;
    uint8_t rightPin;

public:
    /**
     * Конструктор
     * @param left - пин левого датчика
     * @param right - пин правого датчика
     */
    ObstacleSensor(uint8_t left, uint8_t right);

    /**
     * Инициализация пинов
     */
    void begin();

    /**
     * Чтение состояния датчиков
     * @return true если есть препятствие хотя бы с одной стороны
     */
    bool isObstacle() const;

    /**
     * Чтение левого датчика
     * @return true если препятствие слева
     */
    bool isLeftObstacle() const;

    /**
     * Чтение правого датчика
     * @return true если препятствие справа
     */
    bool isRightObstacle() const;
};

#endif
