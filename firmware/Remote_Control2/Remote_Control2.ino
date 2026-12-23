#include <SPI.h>
#include <NRFLite.h>
#include <Wire.h>
#include <MPU6050.h>
#include <math.h>

#define RADIO_ID          0
#define RECEIVER_ID       1
#define CSN_GPIO          10
#define CE_GPIO           9
#define TX_ENABLE_KEY     A0
#define TX_LED            8

#define TILT_DEADBAND_DEG 8.0f
#define MAX_TILT_DEG      35.0f
#define BTN_HIGH_THRESH   512

NRFLite radio;
MPU6050 accelgyro;

int16_t ax, ay, az, gx, gy, gz;
uint8_t Tx_Enable_Flag = 0;
uint8_t TX_Key_Pressed = 0;

// Packet layout: [0] = cmd (0:stop, 1..8: L,LU,U,RU,R,RD,D,LD), [1] = speed (0..5)
uint8_t Tx_Packet[2] = {0, 0};

void computeSectorAndSpeed(float pitchDeg, float rollDeg, uint8_t &cmd, uint8_t &speed) {
  float fwd = -pitchDeg;
  float right = -rollDeg;
  float mag = sqrt(fwd * fwd + right * right);

  if (mag < TILT_DEADBAND_DEG) {
    cmd = 0;
    speed = 0;
    return;
  }

  // Angle clockwise from U (fwd): 0 deg = U, 90 deg = R, 180 deg = D, 270 deg = L
  float deg = atan2(right, fwd) * 180.0f / PI;
  if (deg < 0.0f) deg += 360.0f;

  uint8_t sectorIdx = (uint8_t)floorf((deg + 22.5f) / 45.0f) % 8;

  // Swapped LU<->RU (2<->4) and RD<->LD (6<->8) across sectors 0..7
  static const uint8_t sectorToCmd[8] = {3, 2, 5, 8, 7, 6, 1, 4};
  cmd = sectorToCmd[sectorIdx];

  float clampedMag = (mag > MAX_TILT_DEG) ? MAX_TILT_DEG : mag;
  float norm = (clampedMag - TILT_DEADBAND_DEG) / (MAX_TILT_DEG - TILT_DEADBAND_DEG);
  int spd = 1 + (int)floorf(norm * 4.999f);
  if (spd < 1) spd = 1;
  if (spd > 5) spd = 5;
  speed = (uint8_t)spd;
}

void setup() {
  Serial.begin(115200);
  pinMode(TX_ENABLE_KEY, INPUT);
  pinMode(TX_LED, OUTPUT);
  digitalWrite(TX_LED, LOW);

  if (!radio.init(RADIO_ID, CE_GPIO, CSN_GPIO)) {
    Serial.println("Nano: Radio hardware not responding!");
    while (1) {}
  }

  Wire.begin();
  accelgyro.initialize();
  Serial.println("Nano 8-Sector Tilt Remote Ready! Press A0 button to toggle TX.");
}

void loop() {
  accelgyro.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  int btnVal = analogRead(TX_ENABLE_KEY);
  bool btnPressedNow = (btnVal > BTN_HIGH_THRESH);

  if (btnPressedNow && (TX_Key_Pressed == 0)) {
    TX_Key_Pressed = 1;
    if (Tx_Enable_Flag == 0) {
      Tx_Enable_Flag = 1;
      digitalWrite(TX_LED, HIGH);
      Serial.println(">>> ENABLED <<<");
    } else {
      Tx_Enable_Flag = 0;
      digitalWrite(TX_LED, LOW);
      Tx_Packet[0] = 0;
      Tx_Packet[1] = 0;
      radio.send(RECEIVER_ID, &Tx_Packet, sizeof(Tx_Packet));
      Serial.println(">>> PAUSED <<<");
    }
  } else if (!btnPressedNow && (TX_Key_Pressed == 1)) {
    TX_Key_Pressed = 0;
  }

  float fx = (float)ax;
  float fy = (float)ay;
  float fz = (float)az;
  float pitchDeg = atan2(-fx, sqrt(fy * fy + fz * fz)) * 180.0f / PI;
  float rollDeg  = atan2(fy, fz) * 180.0f / PI;

  uint8_t cmd = 0, speed = 0;
  computeSectorAndSpeed(pitchDeg, rollDeg, cmd, speed);

  if (Tx_Enable_Flag) {
    Tx_Packet[0] = cmd;
    Tx_Packet[1] = speed;
    uint8_t ok = radio.send(RECEIVER_ID, &Tx_Packet, sizeof(Tx_Packet));

    Serial.print("Pitch:"); Serial.print(pitchDeg, 1);
    Serial.print(" Roll:");  Serial.print(rollDeg, 1);
    Serial.print(" -> Cmd:");  Serial.print(cmd);
    Serial.print(" Spd:");     Serial.print(speed);
    Serial.println(ok ? " [OK]" : " [FAIL]");
  }

  delay(50);
}