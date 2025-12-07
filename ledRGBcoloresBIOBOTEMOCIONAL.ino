// Joystick
const int xPin = A0;
const int yPin = A1;

// LED RGB
const int redPin   = 9;
const int greenPin = 10;
const int bluePin  = 11;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int x = analogRead(xPin); // estímulo
  int y = analogRead(yPin); // adaptación

  // Normalizamos valores 0–255
  int stim = map(x, 0, 1023, 0, 255);
  int adapt = map(y, 0, 1023, 0, 255);

  // Cálculo biológico del color:
  // - El estímulo fuerte tiende al rojo
  // - La adaptación tiende al verde
  // - La mezcla genera equilibrio
  int red   = stim;                  // estrés biológico
  int green = adapt;                 // capacidad adaptativa
  int blue  = 255 - (stim / 2 + adapt / 2); // homeostasis

  // Si el estímulo y la adaptación son extremos → estado crítico
  if (stim > 230 && adapt < 30) {
    red = 150;
    green = 0;
    blue = 150; // morado crítico
  }

  // Centro perfecto = turquesa de equilibrio
  if (x > 480 && x < 540 && y > 480 && y < 540) {
    red = 0;
    green = 180;
    blue = 180;
  }

  // Aplicamos al LED RGB
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);

  delay(20);
}

