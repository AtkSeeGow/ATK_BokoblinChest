#include "PowerManager.h"

#include <Arduino.h>
#include <avr/sleep.h>

#if defined(__AVR_ATmega32U4__)
constexpr uint8_t kReedSwitchPin = 14;  // PB3 / PCINT3
#define REED_PCIF_BIT PCIF0
#define REED_PCIE_BIT PCIE0
#define REED_PCINT_BIT PCINT3
#define REED_PCMSK PCMSK0
#elif defined(__AVR_ATmega328P__)
constexpr uint8_t kReedSwitchPin = A0;  // PCINT8
#define REED_PCIF_BIT PCIF1
#define REED_PCIE_BIT PCIE1
#define REED_PCINT_BIT PCINT8
#define REED_PCMSK PCMSK1
#else
#error "PowerManager supports only ATmega32U4 and ATmega328P."
#endif

// SoftwareSerial already supplies the pin-change interrupt handler. Enabling
// the reed switch mask is enough to wake the MCU from power-down.
void PowerManager::sleepUntilReedSwitchChanges(uint8_t expectedState) {
  const uint8_t previousAdcsra = ADCSRA;
  ADCSRA = 0;

  set_sleep_mode(SLEEP_MODE_PWR_DOWN);

  noInterrupts();
  PCIFR |= _BV(REED_PCIF_BIT);
  REED_PCMSK |= _BV(REED_PCINT_BIT);
  PCICR |= _BV(REED_PCIE_BIT);

  // Do not sleep if the reed switch changed after its last debounced read.
  if (digitalRead(kReedSwitchPin) != expectedState) {
    REED_PCMSK &= ~_BV(REED_PCINT_BIT);

    if (REED_PCMSK == 0) {
      PCICR &= ~_BV(REED_PCIE_BIT);
    }

    interrupts();
    ADCSRA = previousAdcsra;
    return;
  }

  sleep_enable();

#if defined(BODS) && defined(BODSE)
  sleep_bod_disable();
#endif

  interrupts();
  sleep_cpu();

  sleep_disable();
  noInterrupts();
  REED_PCMSK &= ~_BV(REED_PCINT_BIT);

  if (REED_PCMSK == 0) {
    PCICR &= ~_BV(REED_PCIE_BIT);
  }

  interrupts();
  ADCSRA = previousAdcsra;
}

#undef REED_PCIF_BIT
#undef REED_PCIE_BIT
#undef REED_PCINT_BIT
#undef REED_PCMSK
