#include <Controllino.h>
// Librerias para la comunicacion con la HMI STONE
#include "Stone_HMI_Define.h"
#include "Procesar_HMI.h"

// --- Variables para el LED 1 ---
// Pin de salida para el primer LED
const int led = CONTROLLINO_D0; 
// Valor PWM (0-255)
int pwmValue = 0;
// Valor de Duty Cycle (0-100) leido de la HMI
float dutyCyclePercent = 0; 

// --- Variables para el LED 2 ---
// Pin de salida para el segundo LED
const int led2 = CONTROLLINO_D6; 
int pwmValue2 = 0;
float dutyCyclePercent2 = 0;

// --- Variables de los Botones ---
// Pin de entrada para el Boton 1
const int boton = CONTROLLINO_I16;
// Pin de entrada para el Boton 2
const int boton2 = CONTROLLINO_I17; 

// Banderas (flags) para el estado On/Off de los LEDs
// 0 = Apagado, 1 = Encendido
char flag = 0;
char flag2 = 0;

void setup() {
  Serial.begin(115200);   // Comunicacion serial con el PC
  Serial2.begin(115200);  // Comunicacion serial con el HMI
  
  // Configurar pines de los LEDs como salida
  pinMode(led, OUTPUT); 
  pinMode(led2, OUTPUT);
  
  // Configurar pines de los botones como entrada
  pinMode(boton, INPUT); 
  // Nota: Falto el pinMode para boton2, pero
  // Arduino lo maneja como entrada por defecto.
  
  HMI_init(); // Inicializa el sistema de colas HMI
  
  // Asegura que los spin_box en la HMI inicien en 0
  Stone_HMI_Set_Value("spin_box", "spin_box1", NULL, 0); 
}

void loop() {
  // 1. LECTURA DE LA HMI
  // Lee los valores de los spin_box en cada ciclo
  dutyCyclePercent = HMI_get_value("spin_box", "spin_box1");
  dutyCyclePercent2 = HMI_get_value("spin_box", "spin_box2"); 

  // 2. LOGICA DE BOTONES (TOGGLE)
  // --- Logica para el Boton 1 ---
  if (digitalRead(boton) == HIGH && flag == 0) {
    flag = 1; // Estaba apagado, ahora se enciende
    Serial.println(flag);
    delay(1000); // Delay simple para anti-rebote
  } 
  else if (digitalRead(boton) == HIGH && flag == 1) {
    flag = 0; // Estaba encendido, ahora se apaga
    Serial.println(flag);
    delay(1000); // Delay simple para anti-rebote
  }

  // --- Logica para el Boton 2 ---
  if (digitalRead(boton2) == HIGH && flag2 == 0) {
    flag2 = 1;
    Serial.println(flag2);
    delay(1000);
  } 
  else if (digitalRead(boton2) == HIGH && flag2 == 1) {
    flag2 = 0;
    Serial.println(flag2);
    delay(1000);
  }

  // 3. LOGICA DE CONTROL PWM
  
  // --- Control LED 1 ---
  if (flag == 0) {
    // Si la bandera es 0 (Apagado), forzar PWM a 0
    analogWrite(led, 0);
  }
  
  // Si la bandera es 1 (Encendido)
  if (dutyCyclePercent >= 0 && dutyCyclePercent <= 100 && flag == 1) {
    // Mapea el porcentaje (0-100) al rango PWM (0-255)
    pwmValue = map(dutyCyclePercent, 0, 100, 0, 255);
    // Aplica el brillo
    analogWrite(led, pwmValue);
    
    // (Impresiones Serial para debug)
    Serial.print("Duty cycle (%): ");
    Serial.print(dutyCyclePercent);
    Serial.print(" -> PWM value: ");
    Serial.println(pwmValue);
    
  } else {
    //(Mensaje de error si el valor HMI esta fuera de rango)
     Serial.println("Ingresa un valor entre 0 y 100.");

  }

  // --- Control LED 2 ---
  if (flag2 == 0) {
    // Si la bandera 2 es 0 (Apagado), forzar PWM a 0
    analogWrite(led2, 0);
  }
  
  if (dutyCyclePercent2 >= 0 && dutyCyclePercent2 <= 100 && flag2 == 1) {
    pwmValue2 = map(dutyCyclePercent2, 0, 100, 0, 255);
    analogWrite(led2, pwmValue2);
    
    //(Impresiones Serial para debug)
    analogWrite(led2, pwmValue2);
    Serial.print("Duty cycle 2 (%): ");
    Serial.print(dutyCyclePercent2);
    Serial.print(" -> PWM value 2: ");
    Serial.println(pwmValue2);
    
  } else {
    //(Mensaje de error si el valor HMI esta fuera de rango)
    Serial.println("Ingresa un valor entre 0 y 100.");
  }
}