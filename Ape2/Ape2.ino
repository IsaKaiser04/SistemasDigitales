// C++ code
//
//Arreglo de los  puertos de los pins para su posterior declaracion
int LED_PINS[] = {2,3,4,5,6,7};
int numLeds = 6;

int BOTON_PIN = 8;
int patronActual = 0;

int estadoBoton = 0;
int ultimoEstadoBoton = 0;

void setup() {
  for (int i = 0; i < numLeds; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }

  pinMode(BOTON_PIN, INPUT_PULLUP);
}

void loop()
{
  leerBoton();

  switch (patronActual) {
    case 0: patronSecuencia(); break;
    case 1: patronPersecucion(); break;
    case 2: patronParpadeo(); break;
    case 3: patronAleatorio(); break;
    case 4: patronOnda(); break;
  }
}

void leerBoton() {
  estadoBoton = digitalRead(BOTON_PIN);

  if (estadoBoton == HIGH && ultimoEstadoBoton == LOW) {
    patronActual++;
    
    if (patronActual > 4) {
      patronActual = 0;
    }

  }

  ultimoEstadoBoton = estadoBoton;
}

void patronSecuencia() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(150);
    digitalWrite(LED_PINS[i], LOW);
  }
}

void patronPersecucion() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(100);
    digitalWrite(LED_PINS[i], LOW);
  }

  for (int i = numLeds - 1; i >= 0; i--) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(100);
    digitalWrite(LED_PINS[i], LOW);
  }
}

void patronParpadeo() {
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(LED_PINS[i], HIGH);
  }

  delay(300);

  for (int i = 0; i < numLeds; i++) {
    digitalWrite(LED_PINS[i], LOW);
  }

  delay(300);
}

void patronAleatorio() {
  int r = random(0, numLeds);

  digitalWrite(LED_PINS[r], HIGH);
  delay(200);
  digitalWrite(LED_PINS[r], LOW);
}

void patronOnda() {
  int centro = numLeds / 2;

  for (int i = 0; i <= centro; i++) {
    digitalWrite(LED_PINS[centro - i], HIGH);
    digitalWrite(LED_PINS[centro + i], HIGH);

    delay(150);

    digitalWrite(LED_PINS[centro - i], LOW);
    digitalWrite(LED_PINS[centro + i], LOW);
  }
}