/*
 * PROYECTO: Sistema de Iluminación Asistida (LDR + Relé)
 * AUTOR: Equipo Sistemas Programables
 * * Lógica:
 * - Poca luz (Noche) -> Prende el foco.
 * - Mucha luz (Día)  -> Apaga el foco.
 * - Histéresis: Usa dos umbrales para evitar parpadeos.
 */

// --- 1. CONFIGURACIÓN DE PINES ---
const int PIN_LDR = A0;      // El cable de señal del sensor va aquí
const int PIN_RELE = 8;      // El cable IN1 del relé va aquí

// --- 2. CONFIGURACIÓN DEL RELÉ (IMPORTANTE) ---
// Tu módulo de 4 canales es "Active LOW". Funciona al revés:
// LOW (0V)  = El Relé se ACTIVA (Luz Prende)
// HIGH (5V) = El Relé se DESACTIVA (Luz Apaga)
const int RELAY_ON = LOW;    
const int RELAY_OFF = HIGH;  

// --- 3. UMBRALES DE LUZ (CALIBRACIÓN) ---
// Abre el Monitor Serial para ver tus valores reales.
// Valores típicos: Oscuridad total ~100, Luz de cuarto ~800.

// Si la lectura baja de este número, se considera "OSCURO" -> PRENDE
const int UMBRAL_NOCHE = 30; 

// Si la lectura sube de este número, se considera "DÍA" -> APAGA
const int UMBRAL_DIA = 160;   

void setup() {
  // Iniciar comunicación para ver datos en pantalla
  Serial.begin(9600);
  
  // Configurar el pin del relé como salida
  pinMode(PIN_RELE, OUTPUT);
  
  // Iniciar con la luz APAGADA por seguridad
  digitalWrite(PIN_RELE, RELAY_OFF);
  
  Serial.println("--- SISTEMA INICIADO ---");
  delay(1000);
}

void loop() {
  // 1. Leer el sensor (Valor entre 0 y 1023)
  int lecturaLuz = analogRead(PIN_LDR);
  
  // 2. Imprimir en el Monitor Serial (Para que tú veas qué pasa)
  Serial.print("Nivel de Luz: ");
  Serial.print(lecturaLuz);
  
  // 3. Lógica de Control (Histéresis)
  
  // CASO A: Está muy oscuro (Noche/Tapado)
  if (lecturaLuz < UMBRAL_NOCHE) {
    digitalWrite(PIN_RELE, RELAY_ON); // Prender Foco
    Serial.println(" | Estado: LUZ PRENDIDA 💡");
  }
  
  // CASO B: Hay mucha luz (Día/Linterna)
  else if (lecturaLuz > UMBRAL_DIA) {
    digitalWrite(PIN_RELE, RELAY_OFF); // Apagar Foco
    Serial.println(" | Estado: LUZ APAGADA 🌑");
  }
  
  // CASO C: Zona Intermedia (ni muy oscuro ni muy claro)
  // NO HACEMOS NADA. Se queda como estaba antes.
  // Esto evita que la luz parpadee en el atardecer.
  else {
    Serial.println(" | Estado: MANTENER (Zona Muerta)");
  }

  // Pequeña pausa para estabilidad
  delay(500); 
}