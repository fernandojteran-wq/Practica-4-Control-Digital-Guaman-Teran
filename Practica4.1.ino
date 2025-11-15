#include <Controllino.h> // Libreria de controllino

// Arreglo con los pines de los LEDs en el orden
// exacto de la secuencia espiral solicitada en el reto.
int LEDS[9] = {
    CONTROLLINO_D0, CONTROLLINO_D6, CONTROLLINO_D12,
    CONTROLLINO_D13, CONTROLLINO_D14, CONTROLLINO_D8,
    CONTROLLINO_D2, CONTROLLINO_D1, CONTROLLINO_D7
};

// Variables para la temporizacion no bloqueante (millis)
unsigned long t_actual = 0;
unsigned long t_previo = 0;
unsigned long intervalo = 500; // 500 milisegundos

// Indice para recorrer el arreglo de LEDs
int i = 0;
// Puntero que apunta al inicio del arreglo LEDS
int* ptr = LEDS;

void setup() {
    // Se configuran todos los pines del arreglo como salidas.
    // (Este bloque se podria optimizar con un bucle for)
    pinMode(CONTROLLINO_D0, OUTPUT);  // Salida digital D0
    pinMode(CONTROLLINO_D1, OUTPUT);  // Salida digital D1
    pinMode(CONTROLLINO_D2, OUTPUT);  // Salida digital D2
    pinMode(CONTROLLINO_D6, OUTPUT);  // Salida digital D6
    pinMode(CONTROLLINO_D7, OUTPUT);  // Salida digital D7
    pinMode(CONTROLLINO_D8, OUTPUT);  // Salida digital D8
    pinMode(CONTROLLINO_D12, OUTPUT); // Salida digital D12
    pinMode(CONTROLLINO_D13, OUTPUT); // Salida digital D13
    pinMode(CONTROLLINO_D14, OUTPUT); // Salida digital D14
}

void loop() {
    // Se obtiene el tiempo actual en cada ciclo
    t_actual = millis();
    
    // 1. Enciende el LED actual (en la posicion 'i')
    // Se usa aritmetica de punteros: *(ptr+i) es igual a LEDS[i]
    digitalWrite(*(ptr+i), HIGH);

    // 2. Comprueba si ha pasado el intervalo de 500ms
    if (t_actual - t_previo >= intervalo) {
        
        // Resetea el temporizador para la proxima espera
        t_previo = t_actual;
        
        // 3. Apaga el LED que acaba de cumplir su tiempo
        digitalWrite(*(ptr+i), LOW);

        // 4. Avanza al siguiente LED en la secuencia
        if (i < 8) {
            i++; // Incrementa el indice
        } else {
            i = 0; // Vuelve al inicio de la secuencia
        }
        // El bucle se repite, y la linea (1) encendera
        // el *nuevo* LED (i+1) en la siguiente iteracion.
    }
}