#include <Controllino.h>
#include "Stone_HMI_Define.h"
#include "Procesar_HMI.h"

// ===============================
// ----- Parámetros del PID ------
// ===============================
volatile float kp = 0.0f;
volatile float ki = 0.0f;
volatile float kd = 0.0f;

volatile int setPoint = 0;

float accionControl = 0.0f;          // Señal de salida u(k)
float errorMem[3] = {0, 0, 0};        // e(k), e(k-1), e(k-2)

const float Ts = 0.05f;               // Periodo de muestreo = 50 ms
const float fMuestreo = 1.0f / Ts;

// ===============================
// -------- Recursos I/O ---------
// ===============================
const int pinPWM = CONTROLLINO_D0;
const int pinEncoder = CONTROLLINO_IN1;

volatile unsigned long conteoPulsos = 0;
float rpmActual = 0.0f;

char textoSP[10];
char textoRPM[10];

const uint16_t PPR = 36;              // Pulsos por revolución

// ===============================
// ---- Control de actualización -
// ===============================
unsigned long tLecturaHMI = 0;
unsigned long tEnvioHMI = 0;

// Prototipo de la ISR del encoder
void contarPulsos();

// =======================================================
// ====================== SETUP ==========================
// =======================================================
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200);

  pinMode(pinPWM, OUTPUT);
  pinMode(pinEncoder, INPUT);

  // Inicialización de elementos gráficos
  Stone_HMI_Set_Value("slider", "slider1", NULL, 0);
  Stone_HMI_Set_Value("spin_box", "spin_box1", NULL, 0);
  Stone_HMI_Set_Value("spin_box", "spin_box2", NULL, 0);
  Stone_HMI_Set_Value("spin_box", "spin_box3", NULL, 0);

  STONE_push_series("line_series", "line_series1", 0);
  STONE_push_series("line_series", "line_series2", 0);
  STONE_push_series("line_series", "line_series3", 0);

  // --- Interrupción para el encoder ---
  attachInterrupt(digitalPinToInterrupt(pinEncoder), contarPulsos, FALLING);

  // --- Configuración Timer1 para 50 ms ---
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = 0;
  TCCR1B |= (1 << CS12);      // Prescaler = 256
  TIMSK1 |= (1 << OCIE1A);    // Habilitar interrupción por OCR1A
  OCR1A = 3125;               // Comparación para 50 ms
  interrupts();

  HMI_init();
}

// =======================================================
// ======================= LOOP ==========================
// =======================================================
void loop() {

  // -------------------------------
  //  Lectura de parámetros desde HMI
  // -------------------------------
  if (millis() - tLecturaHMI >= 50) {   // 50 ms = suficiente y robusto
    setPoint = HMI_get_value("slider", "slider1");
    kp = HMI_get_value("spin_box", "spin_box1");
    ki = HMI_get_value("spin_box", "spin_box2");
    kd = HMI_get_value("spin_box", "spin_box3");
    tLecturaHMI = millis();
  }

  // -------------------------------
  //  Refresco de pantalla
  // -------------------------------
  if (millis() - tEnvioHMI >= 100) {
    tEnvioHMI = millis();

    dtostrf(setPoint, 7, 2, textoSP);
    dtostrf(rpmActual, 7, 2, textoRPM);

    Stone_HMI_Set_Text("label", "label2", textoSP);
    Stone_HMI_Set_Text("label", "label4", textoRPM);

    STONE_push_series("line_series", "line_series1", setPoint);
    STONE_push_series("line_series", "line_series2", rpmActual);
    STONE_push_series("line_series", "line_series3", (int)accionControl);
  }
}

// =====================================================================
// ==       INTERRUPCIÓN DEL TIMER — EJECUCIÓN DEL ALGORITMO PID      ==
// =====================================================================
ISR(TIMER1_COMPA_vect) {
  TCNT1 = 0; // Reset del contador

  // -----------------------------
  //  Cálculo de la velocidad actual
  // -----------------------------
  float nuevaRPM = (float(conteoPulsos) * 60.0f * fMuestreo) / float(PPR);
  rpmActual = nuevaRPM;
  conteoPulsos = 0;

  // -----------------------------
  //  Actualización del vector de error
  // -----------------------------
  errorMem[2] = errorMem[1];
  errorMem[1] = errorMem[0];
  errorMem[0] = setPoint - rpmActual;

  // -----------------------------
  //  Cálculo del PID incremental
  // -----------------------------
  float du =
      kp * (errorMem[0] - errorMem[1]) +
      ki * Ts * errorMem[0] +
      kd / Ts * (errorMem[0] - 2 * errorMem[1] + errorMem[2]);

  // -----------------------------
  //  Anti-windup (evita acumulación cuando hay saturación)
  // -----------------------------
  bool saturadoArriba = (accionControl >= 255 && du > 0);
  bool saturadoAbajo  = (accionControl <= 0 && du < 0);

  if (!saturadoArriba && !saturadoAbajo) {
    accionControl += du;
  }

  accionControl = constrain(accionControl, 0, 255);

  analogWrite(pinPWM, (int)accionControl);
}

// =====================================================================
// ==                    ISR PARA EL ENCODER                           ==
// =====================================================================
void contarPulsos() {
  static unsigned long tUltimo = 0;
  unsigned long tAhora = micros();

  // Filtro anti-rebote por hardware mecánico / jitter
  if (tAhora - tUltimo > 200) {   // 200 µs
    conteoPulsos++;
    tUltimo = tAhora;
  }
}