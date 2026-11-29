const uint8_t RC0_PIN = 2;
const uint8_t RC1_PIN = 3;
const uint8_t DIRL_PIN = 5;
const uint8_t DIRR_PIN = 6;
const uint8_t USW_PIN = 7;
const uint8_t ERA_PIN = 8;
const uint8_t PWML_PIN = 9;
const uint8_t PWMR_PIN = 10;
const uint8_t PWMLS_PIN = 11;
const uint8_t ERB_PIN = 12;
const uint8_t LED_PIN = 13;
const uint8_t VIN_SENS_PIN = A0;
const uint8_t VM_SENS_PIN = A1;
const uint8_t ELB_PIN = A2;
const uint8_t ELA_PIN = A3;

volatile unsigned long rc0PulseWidth = 0;
volatile unsigned long rc1PulseWidth = 0;



class FastInput {
  public:
    FastInput(uint8_t pin) {
      uint8_t port = digitalPinToPort(pin);
      inputRegister = portInputRegister(port);
      bitMask = digitalPinToBitMask(pin);
    }
    inline bool digitalRead() {
      return *inputRegister & bitMask;
    }
  private:
    volatile uint8_t *inputRegister;
    uint8_t bitMask;
};

class RcChannel {
  public:
    void update(unsigned long currentMicros, bool currentValue, volatile unsigned long &pulseWidth) {
      if (currentValue == previousValue) return;
      if (currentValue) risingTime = currentMicros;
      else fallingTime = currentMicros;
      previousValue = currentValue;
      eventCount++;
      if (eventCount < 2) return;
      pulseWidth = fallingTime - risingTime;
      eventCount = 0;
    }
  private:
    bool previousValue = 0;
    unsigned long risingTime;
    unsigned long fallingTime;
    uint8_t eventCount = 0;
};



void rcIsr() {
  static FastInput rc0Input(RC0_PIN);
  static FastInput rc1Input(RC1_PIN);
  static RcChannel rc0Channel;
  static RcChannel rc1Channel;
  unsigned long currentMicros = micros();
  bool rc0CurrentValue = rc0Input.digitalRead();
  bool rc1CurrentValue = rc1Input.digitalRead();
  rc0Channel.update(currentMicros, rc0CurrentValue, rc0PulseWidth);
  rc1Channel.update(currentMicros, rc1CurrentValue, rc1PulseWidth);
}

template <typename ValueType>
void printValue(const char *label, ValueType value) {
  Serial.print(label);
  Serial.write(':');
  Serial.print(value);
  Serial.write(' ');
}



void setup() {
  // setup pins
  pinMode(RC0_PIN, INPUT);
  pinMode(RC1_PIN, INPUT);
  pinMode(DIRL_PIN, OUTPUT);
  pinMode(DIRR_PIN, OUTPUT);
  pinMode(USW_PIN, INPUT_PULLUP);
  pinMode(ERA_PIN, INPUT_PULLUP);
  pinMode(PWML_PIN, OUTPUT);
  pinMode(PWMR_PIN, OUTPUT);
  pinMode(PWMLS_PIN, OUTPUT);
  pinMode(ERB_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(VIN_SENS_PIN, INPUT);
  pinMode(VM_SENS_PIN, INPUT);
  pinMode(ELB_PIN, INPUT_PULLUP);
  pinMode(ELA_PIN, INPUT_PULLUP);

  // setup serial
  Serial.begin(115200);

  // setup rc interrupts
  while (true) {
    static unsigned long startMicros = micros();
    if (digitalRead(RC0_PIN) || digitalRead(RC1_PIN)) startMicros = micros();
    else if ((micros() - startMicros) >= 5000) break;
  }
  attachInterrupt(digitalPinToInterrupt(RC0_PIN), rcIsr, CHANGE);
  attachInterrupt(digitalPinToInterrupt(RC1_PIN), rcIsr, CHANGE);
}



void loop() {
  delay(50);
  printValue("RC0", rc0PulseWidth);
  printValue("RC1", rc1PulseWidth);
  long driveValue = map((long)rc0PulseWidth, 1000, 2000, -255, 255);
  long turnValue = map((long)rc1PulseWidth, 1000, 2000, -255, 255);
  printValue("DRV", driveValue);
  printValue("TRN", turnValue);
  long leftValue = constrain((driveValue - turnValue), -255, 255);
  long rightValue = constrain((driveValue + turnValue), -255, 255);
  if (abs(leftValue) < 15) leftValue = 0;
  if (abs(rightValue) < 15) rightValue = 0;
  printValue("L", leftValue);
  printValue("R", rightValue);
  Serial.println();

  digitalWrite(DIRL_PIN, (leftValue < 0));
  analogWrite(PWML_PIN, abs(leftValue));

  digitalWrite(DIRR_PIN, (rightValue < 0));
  analogWrite(PWMR_PIN, abs(rightValue));
}

