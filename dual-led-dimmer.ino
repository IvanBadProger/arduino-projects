const int potPin = A0; 
const int btnPin = 2;
const int ledPin_1 = 9;
const int ledPin_2 = 10;  
int sensorValue = 0;  
int brightness = 0;    
int activePin = ledPin_1;
 
void setup() {
  pinMode(ledPin_1, OUTPUT);
  pinMode(ledPin_2, OUTPUT);
  pinMode(btnPin, INPUT_PULLUP);
}

void loop() {
  if (isButtonPressed()) {
    const int previous = activePin;
    switchActiveLed();
    resetBrightnessOnPin(previous);
    delay(300);
  }
  
  updateBrightnessOnPin(activePin);
  delay(15);
}

void updateBrightnessOnPin(int pin) {
  sensorValue = analogRead(potPin);
  brightness = map(sensorValue, 0, 1023, 0, 255);
  analogWrite(pin, brightness);
}

void resetBrightnessOnPin(int pin) {
  analogWrite(pin, 0);
}

void switchActiveLed() {
  activePin = activePin == ledPin_1 ? ledPin_2 : ledPin_1;
}

boolean isButtonPressed() {
  return digitalRead(btnPin) == LOW;
}
