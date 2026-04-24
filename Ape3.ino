// CONFIGURACIÓN DE PINES
const int NUM_PINES = 2;
const int pines[NUM_PINES] = {2, 3};
const char* nombres[NUM_PINES] = {"555", "FlipFlop"};

// VARIABLES PARA MEDICIÓN DE FRECUENCIA Y PERÍODO
int estadoAnterior[NUM_PINES] = {LOW, LOW};
unsigned long tiempoUltimoFlanco[NUM_PINES] = {0, 0};
unsigned long periodo[NUM_PINES] = {0, 0};
int contadorFlancos[NUM_PINES] = {0, 0};
float frecuencia[NUM_PINES] = {0, 0};

// VARIABLES PARA DUTY CYCLE
unsigned long tiempoUltimoCambio[NUM_PINES] = {0, 0};
unsigned long tiempoHigh[NUM_PINES] = {0, 0};
unsigned long tiempoLow[NUM_PINES] = {0, 0};
float dutyCycle[NUM_PINES] = {0, 0};

// VARIABLES PARA CAPTURA DE GRÁFICA (primera fase)
const unsigned long TIEMPO_LECTURA = 10000;  // 10 segundos de gráfica
unsigned long inicioLectura;
boolean faseGrafica = true;
unsigned long tiempoPrevioMuestreo = 0;
const int INTERVALO_MUESTREO = 10;  // 10ms entre muestras (100Hz)


//============= SETUP ===================
void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_PINES; i++) {
    pinMode(pines[i], INPUT);
    tiempoUltimoCambio[i] = micros();
  }
    inicioLectura = millis();
  	tiempoPrevioMuestreo = millis();
  	faseGrafica = true;

}

// ==========LOOP================
void loop() {
  if (faseGrafica) {
    ejecutarFaseGrafica();
  } else {
  	for (int i = 0; i < NUM_PINES; i++) {
    	procesarSenial(i);
  	}
  }
}




//COFIGURACION PARTE GRAFICA


// ========FUNCIÓN: Ejecutar fase de gráfica========

void ejecutarFaseGrafica() {
  unsigned long ahora = millis();
  // Verificar si terminó el tiempo
  if (ahora - inicioLectura >= TIEMPO_LECTURA) {
    faseGrafica = false;
    return;  // Salir sin hacer muestreo
  }  
  controlarMuestreoGrafica();
}

// FUNCIÓN: Controlar muestreo para la gráfica
void controlarMuestreoGrafica() {
  unsigned long ahora = millis();
  
  if (ahora - tiempoPrevioMuestreo >= INTERVALO_MUESTREO) {
    tiempoPrevioMuestreo = ahora;
    enviarDatosPlotter();}
}
// FUNCIÓN: Enviar datos al Serial Plotter (FASE 1)
void enviarDatosPlotter() {
  int valor555 = digitalRead(pines[0]);
  int valorFlipFlop = digitalRead(pines[1]);
  
  int valor1 = escalarValor(pines[0], valor555);
  int valor2 = escalarValor(pines[1], valorFlipFlop);
  
  Serial.print(valor1);
  Serial.print(",");
  Serial.println(valor2);
}
// FUNCIÓN: Leer valor del pin y escalar (0-3 para 555, 5-8 para FlipFlop)
int escalarValor(int pin, int valorLeido) {
  if (pin == 2) {  // Pin del 555
    return (valorLeido == HIGH) ? 3 : 0;
  } else {  // Pin del FlipFlop
    return (valorLeido == HIGH) ? 8 : 5;}
}




// ============EJECUTAR FASE DE MEDICIONES=================


// FUNCIÓN: Procesar señal completa para un pin 
void procesarSenial(int i) {
  int estadoActual = digitalRead(pines[i]);
  unsigned long tiempoActual = micros();
  
  // Actualizar duty cycle
  actualizarDutyCycle(i, estadoActual, tiempoActual);
  
  // Detectar flanco ascendente
  if (estadoActual == HIGH && estadoAnterior[i] == LOW) {
    procesarFlancoAscendente(i, tiempoActual);
  }
  
  // Guardar estado actual
  estadoAnterior[i] = estadoActual;
}

// FUNCIÓN: Procesar flanco ascendente
void procesarFlancoAscendente(int i, unsigned long tiempoActual) {
  contadorFlancos[i]++;
  
  boolean esPrimerFlanco = (tiempoUltimoFlanco[i] == 0);
  
  if (!esPrimerFlanco) {
    actualizarFrecuencia(i, tiempoActual);
  }
  
  mostrarResultadosMedicion(i, esPrimerFlanco);
  tiempoUltimoFlanco[i] = tiempoActual;
}
//CALCULO DE FRECUENCIA Y PERIODO

// Actualizar frecuencia y Calculo del periodo
void actualizarFrecuencia(int i, unsigned long tiempoActual) {
  if (tiempoUltimoFlanco[i] != 0) {
    //Calculo del periodo
    periodo[i] = tiempoActual - tiempoUltimoFlanco[i];
    frecuencia[i] = calcularFrecuencia(periodo[i]);
  }
}

// FUNCIÓN: Calcular frecuencia
float calcularFrecuencia(unsigned long periodoMicrosegundos) {
  
  if (periodoMicrosegundos == 0) return 0;
  return 1000000.0 / periodoMicrosegundos;
}

//CALCULO DUTY CICLE

// FUNCIÓN: Actualizar duty cycle en cada cambio de estado
void actualizarDutyCycle(int i, int estadoActual, unsigned long tiempoActual) {
  if (estadoActual != estadoAnterior[i]) {
    if (estadoActual == HIGH) {
      tiempoLow[i] = tiempoActual - tiempoUltimoCambio[i];
    } else {
      tiempoHigh[i] = tiempoActual - tiempoUltimoCambio[i];
    }
    
    if (tiempoHigh[i] > 0 && tiempoLow[i] > 0) {
      dutyCycle[i] = calcularDutyCycle(tiempoHigh[i], tiempoLow[i]);
    }
    
    tiempoUltimoCambio[i] = tiempoActual;
  }
}

// FUNCIÓN: Calcular duty cycle
float calcularDutyCycle(unsigned long tHigh, unsigned long tLow) {
  unsigned long total = tHigh + tLow;
  if (total == 0) return 0;
  return (tHigh * 100.0) / total;
}

// FUNCIÓN: Mostrar resultados en Serial Monitor

void mostrarResultadosMedicion(int i, int esPrimerFlanco) {
  if (esPrimerFlanco) {
    Serial.print("[");
    Serial.print(nombres[i]);
    Serial.print("] Flanco #");
    Serial.print(contadorFlancos[i]);
    Serial.println(" | PRIMER FLANCO");
  } else {
    Serial.print("[");
    Serial.print(nombres[i]);
    Serial.print("] Flanco #");
    Serial.print(contadorFlancos[i]);
    Serial.print(" | Periodo: ");
    Serial.print(periodo[i]);
    Serial.print(" us | Frec: ");
    Serial.print(frecuencia[i], 2);
    Serial.print(" Hz | HIGH: ");
    Serial.print(tiempoHigh[i]);
    Serial.print(" us | LOW: ");
    Serial.print(tiempoLow[i]);
    Serial.print(" us | Duty: ");
    Serial.print(dutyCycle[i], 1);
    Serial.println("%");
  }
}


