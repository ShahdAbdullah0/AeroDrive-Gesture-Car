#include <SPI.h>
#include <NRFLite.h>

#define RADIO_ID          1
#define CSN_GPIO          8
#define CE_GPIO           7

#define RIGHT_FORWARD     5
#define RIGHT_BACKWARD    4
#define LEFT_FORWARD      3
#define LEFT_BACKWARD     2

NRFLite radio;

uint8_t Rx_Packet[2] = {0, 0};

volatile uint8_t pwmTick = 0;
volatile uint8_t dutyLeftFwd = 0;
volatile uint8_t dutyLeftRev = 0;
volatile uint8_t dutyRightFwd = 0;
volatile uint8_t dutyRightRev = 0;

static uint8_t clamp100(int val) {
  if (val <= 0) return 0;
  if (val >= 100) return 100;
  return (uint8_t)val;
}

void applyCommandAndSpeed(uint8_t cmd, uint8_t speed) {
  if (speed > 5) speed = 5;

  uint8_t lFwd = 0, lRev = 0, rFwd = 0, rRev = 0;

  if (cmd != 0 && speed > 0) {
    int baseDuty = speed * 20;        // 20, 40, 60, 80, 100
    int quarterDuty = baseDuty / 4;   // 1:4 ratio on the inner/slower side

    switch (cmd) {
      case 1: // L: left reverse, right forward (opposite directions)
        lRev = clamp100(baseDuty);
        rFwd = clamp100(baseDuty);
        break;
      case 2: // LU: forward-left (left 1:4 duty, right full duty)
        lFwd = clamp100(quarterDuty);
        rFwd = clamp100(baseDuty);
        break;
      case 3: // U: straight forward (same direction & speed)
        lFwd = clamp100(baseDuty);
        rFwd = clamp100(baseDuty);
        break;
      case 4: // RU: forward-right (left full duty, right 1:4 duty)
        lFwd = clamp100(baseDuty);
        rFwd = clamp100(quarterDuty);
        break;
      case 5: // R: left forward, right reverse (opposite directions)
        lFwd = clamp100(baseDuty);
        rRev = clamp100(baseDuty);
        break;
      case 6: // RD: reverse-right (left full reverse, right 1:4 reverse)
        lRev = clamp100(baseDuty);
        rRev = clamp100(quarterDuty);
        break;
      case 7: // D: straight reverse (same direction & speed)
        lRev = clamp100(baseDuty);
        rRev = clamp100(baseDuty);
        break;
      case 8: // LD: reverse-left (left 1:4 reverse, right full reverse)
        lRev = clamp100(quarterDuty);
        rRev = clamp100(baseDuty);
        break;
      default:
        break;
    }
  }

  noInterrupts();
  dutyLeftFwd  = lFwd;
  dutyLeftRev  = lRev;
  dutyRightFwd = rFwd;
  dutyRightRev = rRev;
  interrupts();
}

void setupTimer2Pwm() {
  noInterrupts();
  TCCR2A = 0;
  TCCR2B = 0;
  TCNT2  = 0;

  // 16 MHz / 64 prescaler = 250 kHz (4 us per tick).
  // OCR2A = 24 -> 100 us per tick; 100 ticks = 10 ms period (~100 Hz PWM).
  OCR2A = 24;
  TCCR2A |= (1 << WGM21);
  TCCR2B |= (1 << CS22);
  TIMSK2 |= (1 << OCIE2A);
  interrupts();
}

ISR(TIMER2_COMPA_vect) {
  uint8_t tick = pwmTick;
  uint8_t portMask = 0;

  if (tick < dutyLeftRev)  portMask |= (1 << PD2); // Pin 2: LEFT_BACKWARD
  if (tick < dutyLeftFwd)  portMask |= (1 << PD3); // Pin 3: LEFT_FORWARD
  if (tick < dutyRightRev) portMask |= (1 << PD4); // Pin 4: RIGHT_BACKWARD
  if (tick < dutyRightFwd) portMask |= (1 << PD5); // Pin 5: RIGHT_FORWARD

  PORTD = (PORTD & ~0x3C) | portMask;

  tick++;
  if (tick >= 100) {
    tick = 0;
  }
  pwmTick = tick;
}

void setup() {
  Serial.begin(115200);

  pinMode(RIGHT_FORWARD, OUTPUT);
  pinMode(RIGHT_BACKWARD, OUTPUT);
  pinMode(LEFT_FORWARD, OUTPUT);
  pinMode(LEFT_BACKWARD, OUTPUT);

  if (!radio.init(RADIO_ID, CE_GPIO, CSN_GPIO)) {
    Serial.println("UNO: Radio hardware not responding!");
    while (1) {}
  }

  setupTimer2Pwm();
  Serial.println("UNO Car Receiver (8-Sector 1:4 Diag + Timer2 PWM) Ready");
}

void loop() {
  while (radio.hasData()) {
    radio.readData(&Rx_Packet);
    uint8_t cmd   = Rx_Packet[0];
    uint8_t speed = Rx_Packet[1];

    applyCommandAndSpeed(cmd, speed);

    Serial.print("Cmd:"); Serial.print(cmd);
    Serial.print(" Spd:"); Serial.println(speed);
  }
}