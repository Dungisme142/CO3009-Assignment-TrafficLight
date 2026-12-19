#include "traffic_light.h"
#include "main.h"

static void set_road_color(GPIO_TypeDef *port_a, uint16_t pin_a,
                           GPIO_TypeDef *port_b, uint16_t pin_b,
                           enum Color color) {
    GPIO_PinState a = GPIO_PIN_RESET;
    GPIO_PinState b = GPIO_PIN_RESET;

    switch (color) {
    case OFF:   a = GPIO_PIN_RESET; b = GPIO_PIN_RESET; break;
    case AMBER: a = GPIO_PIN_RESET; b = GPIO_PIN_SET;   break;
    case GREEN: a = GPIO_PIN_SET;   b = GPIO_PIN_RESET; break;
    case RED:   a = GPIO_PIN_SET;   b = GPIO_PIN_SET;   break;
    }

    HAL_GPIO_WritePin(port_a, pin_a, a);
    HAL_GPIO_WritePin(port_b, pin_b, b);
}

void traffic_pair(enum Color road1, enum Color road2) {
    set_road_color(TL1_A_GPIO_Port, TL1_A_Pin, TL1_B_GPIO_Port, TL1_B_Pin, road1);
    set_road_color(TL2_A_GPIO_Port, TL2_A_Pin, TL2_B_GPIO_Port, TL2_B_Pin, road2);
}
