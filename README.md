# Sistema Automático de Iluminación para Asistencia Geriátrica 💡🏠

Este repositorio contiene el código fuente y la documentación técnica de un sistema domótico diseñado para automatizar el encendido y apagado de luces en habitaciones de personas con movilidad reducida (Tercera Edad).

## 📋 Descripción del Proyecto
El objetivo principal es eliminar la necesidad de interacción física con interruptores de pared, reduciendo el riesgo de caídas en la oscuridad y aumentando la autonomía del usuario. El sistema monitorea constantemente la luz ambiental y controla una lámpara de 120V AC mediante un relevador.

### 🚀 Características Principales
* **Automatización Total:** No requiere intervención humana.
* **Algoritmo de Histéresis:** Implementación de doble umbral (Día/Noche) para evitar el parpadeo de la luz durante el atardecer (falsos positivos).
* **Seguridad:** Aislamiento de la etapa de potencia (120V) mediante módulo de relé optoacoplado.
* **Bajo Costo:** Implementado con componentes accesibles (Arduino + LDR).

## 🛠️ Hardware Utilizado
* **Microcontrolador:** Arduino Uno R3.
* **Sensor:** Fotorresistencia (LDR) GL5528.
* **Actuador:** Módulo de Relé de 4 Canales (5V) - Configuración *Active LOW*.
* **Componentes Pasivos:** Resistencia de 10kΩ (Pull-down para divisor de voltaje).
* **Carga:** Lámpara doméstica (120V AC).

## 🔌 Diagrama de Conexiones (Pinout)

| Componente | Pin Arduino | Notas |
| :--- | :--- | :--- |
| **LDR (Señal)** | `A0` | Divisor de voltaje con R de 10kΩ |
| **Relé (IN1)** | `Pin 8` | Control Digital |
| **Relé (VCC)** | `5V` | Alimentación |
| **Relé (GND)** | `GND` | Tierra Común |

> **Nota Técnica:** El módulo de relé utilizado opera con **Lógica Inversa** (Active LOW).
> * `LOW` (0V) -> Enciende la Lámpara 💡
> * `HIGH` (5V) -> Apaga la Lámpara 🌑

## 💻 Lógica del Código (Snippet)
El sistema utiliza dos umbrales para estabilizar la lectura:

```cpp
// Umbrales calibrados
const int UMBRAL_NOCHE = 300; // Menor a esto = Oscuridad
const int UMBRAL_DIA = 700;   // Mayor a esto = Luz de día

if (lecturaLuz < UMBRAL_NOCHE) {
    encenderLuz();
} else if (lecturaLuz > UMBRAL_DIA) {
    apagarLuz();
}
// Si está entre 300 y 700, no se hace nada (Zona Muerta)
