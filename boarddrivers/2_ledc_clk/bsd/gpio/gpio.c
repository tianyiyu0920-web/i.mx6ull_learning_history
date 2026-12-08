#include "gpio.h"

void gpio_init(GPIO_InitTypeDef *init, GPIO_Type *base, uint8_t pin)
{
    __IO uint32_t *_icr;
    uint32_t _reg;
    uint8_t _icr_shift;
    if(pin < 16)
    {
        _icr = &(base->ICR1);
        _icr_shift = pin*2;
    }
    else
    {
        _icr = &(base->ICR2);
        _icr_shift = (pin - 16)*2;
    }

    base->IMR &= ~(1U << pin);           //disable exit
    base->EDGE_SEL &= ~(1U << pin);      //clear edge_sel
    switch (init->mode)
    {
        case GPIO_MODE_INPUT:
            base->GDIR &= ~(1U << pin);
            break;
        case GPIO_MODE_OUTPUT:
            if (init->init_state == GPIO_INIT_STATE_SET)
            {
                base->DR |= (1U << pin);
            }
            else
            {
                base->DR &= ~(1U << pin);
            }
            base->GDIR |= (1U << pin);
            break;
        case GPIO_MODE_IT_HIGH:
            base->GDIR &= ~(1U << pin);
            _reg = *_icr;
            _reg &= ~(3U << _icr_shift);
            _reg |= (1U << _icr_shift);
            *_icr = _reg;
            base->ISR = (1U << pin); 
            base->IMR |= (1U << pin);
            break;
        case GPIO_MODE_IT_LOW:
            base->GDIR &= ~(1U << pin);
            _reg = *_icr;
            _reg &= ~(3U << _icr_shift);
            *_icr = _reg;
            base->ISR = (1U << pin); 
            base->IMR |= (1U << pin);
            break;
        case GPIO_MODE_IT_RISING:
            base->GDIR &= ~(1U << pin);
            _reg = *_icr;
            _reg &= ~(3U << _icr_shift);
            _reg |= (2U << _icr_shift);
            *_icr = _reg;
            base->ISR = (1U << pin); 
            base->IMR |= (1U << pin);
            break;
        case GPIO_MODE_IT_FALLING:
            base->GDIR &= ~(1U << pin);
            _reg = *_icr;
            _reg |= (3U << _icr_shift);
            *_icr = _reg;
            base->ISR = (1U << pin); 
            base->IMR |= (1U << pin);
            break;
        case GPIO_MODE_IT_BOTH_EDGE:
            base->GDIR &= ~(1U << pin);
            base->EDGE_SEL |= (1U << pin);
            base->ISR = (1U << pin); 
            base->IMR |= (1U << pin);
            break;
    }
}