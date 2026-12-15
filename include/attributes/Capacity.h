#pragma once

// вместимость: люди / образцы / ёмкость аккумулятора, зависит от модуля
class Capacity {
public:
    Capacity();
    Capacity(int value);

    int getValue() const;

    void setValue(int newValue);  // меньше 0 нельзя

private:
    int value_;
};
