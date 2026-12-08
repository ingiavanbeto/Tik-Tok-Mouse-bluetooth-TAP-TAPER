# 🖱️📱 TikTok · Mouse Bluetooth TAP-TAPER con un ESP32 (tap automático en Android)

![Arduino](https://img.shields.io/badge/Arduino-IDE_2.x-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-WROOM--32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Bluetooth](https://img.shields.io/badge/Bluetooth-BLE_HID-0082FC?style=for-the-badge&logo=bluetooth&logoColor=white)
![Lenguaje](https://img.shields.io/badge/Lenguaje-C%2B%2B%20%2F%20Arduino-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Licencia](https://img.shields.io/badge/Licencia-MIT-green?style=for-the-badge)

> **Mini proyecto en donde el ESP32 se convierte en mouse Bluetooth que hace tap automático al centro de la pantalla de tu Android.**
> Presionas un botón y el ESP32 empieza a hacer click solo, una y otra vez, sin tocar el teléfono — ideal para un live de TikTok, donde cada tap es un like.

---

## ✨ ¿Qué hace?

Con un solo botón, el ESP32 hace **doble click automático** en un punto alrededor del centro de la pantalla de tu teléfono Android, como si fuera un mouse inalámbrico normal.

| Acción | Qué pasa |
| :--- | :--- |
| 👇 **1 pulsación del botón** | ▶️ Arranca el auto-tap (calibra al centro y empieza) |
| 👇 **Otra pulsación** | ⏸️ Para el auto-tap |
| 💡 **LED encendido** | El auto-tap está trabajando |
| 💡 **LED apagado** | El auto-tap está parado (o no hay Bluetooth) |
| 👆 **Cada 200 ms** | Doble click en un punto aleatorio dentro de ± 5 px del centro |

Cada tap cae en un **punto distinto sorteado al azar** dentro de 5 pixeles alrededor del centro (200, 400): hay 11 × 11 = 121 puntos posibles. Así el tap nunca cae siempre exactamente en el mismo pixel.

Ejemplo real del Monitor Serie:

```
Auto-tap ARRANCADO. Calibrando al centro...
TAP en 201, 398
TAP en 205, 399
TAP en 201, 399
TAP en 198, 402
```

El ESP32 se anuncia por Bluetooth como **`ESP32-Taper-Mouse`** y el teléfono lo ve como un mouse inalámbrico normal. No necesitas drivers, ni una app, ni un receptor USB.

---

## 🧰 Materiales

| Cant. | Componente |
| :---: | :--- |
| 1 | ESP32-WROOM-32 · **DevKit V1 de 30 pines** (DOIT) |
| 1 | Botón pulsador |
| 1 | LED (o el LED integrado de la placa, GPIO 2) |
| 2 | Cables Dupont hembra-hembra (para el botón) |
| 1 | Cable USB (Micro-USB o USB-C, según tu placa) para alimentar y programar |
| 1 | Teléfono Android con Bluetooth (probado en Motorola) |

> ⚡ **El botón va a 3.3 V con `INPUT_PULLUP` interno.** No necesitas resistencia externa: el pin lee HIGH normalmente y LOW al pulsar.
>
> 💡 **El LED de la DevKit V1 ya está en el GPIO 2.** Si usas esa placa, no necesitas LED externo: el código prende y apaga el LED integrado.

---

## 🔌 Diagrama de conexión

### Tabla de conexiones

| Componente | ESP32 DevKit V1 | GPIO | Función |
| :--- | :--- | :---: | :--- |
| Botón | `D4` | **GPIO 4** | Arranca / para el auto-tap · a GND al pulsar · pull-up interno |
| LED | `D2` | **GPIO 2** | HIGH = auto-tap activo · LOW = parado (LED integrado de la placa) |

### Esquema

```
                    ESP32-WROOM-32
                 DevKit V1 · 30 pines
                ┌─────────────────────┐
                │                     │
   BOTÓN        │  GND  ────────────► │ un lado del botón
   ┌────────┐   │                     │
   │        │   │  D4 (GPIO 4) ─────► │ otro lado del botón
   │  SW  ──┼───┼──► INPUT_PULLUP     │
   └────────┘   │                     │
                │  D2 (GPIO 2) ─────► │ LED integrado de la placa
                │                     │
                └─────────────────────┘

        Botón = digital, LOW al pulsar (a GND)
        LED = HIGH cuando el auto-tap está activo
```

### ¿Por qué GPIO 4?

Es un pin digital seguro para el botón, con `INPUT_PULLUP` interno, así no necesitas resistencia externa. El código además tiene un **antirrebote de 50 ms**: si el botón cambia de estado, espera 50 ms antes de tomarlo en cuenta, para que un solo pulso no se lea como varios.

### ¿Por qué el LED en GPIO 2?

Es el LED integrado de la DevKit V1. El código lo prende cuando el auto-tap está activo y lo apaga cuando está parado (o cuando no hay Bluetooth), así sabes de un vistazo si está trabajando.

---

## 🧠 ¿Cómo funciona el TAP-TAPER?

Este es el corazón del proyecto. No es magia, son 3 ideas juntas:

### 1. El ESP32 se hace pasar por un mouse HID

El teléfono no ve un "ESP32", ve un **dispositivo HID (Human Interface Device)** por Bluetooth Low Energy (BLE), igual que un mouse inalámbrico de tienda.

```
ESP32 ──(BLE, perfil HID)──► Teléfono Android
        "Soy un mouse"
              │
              ▼
   El teléfono recibe clicks
   como si vinieran de un mouse real
```

El perfil HID de mouse manda en cada reporte cuánto se movió el cursor y qué botones están pulsados. Por eso funciona sin instalar nada en el teléfono.

### 2. La calibración: primero a la esquina, luego al centro

La librería trabaja con **posiciones absolutas** (`moveTo`), pero el ESP32 no sabe dónde está el cursor cuando se conecta. Por eso, antes de cada tap, el código hace este truco:

1. `mouse.move(5, 0)` — un empujoncito para despertar el enlace.
2. `mouse.moveTo(-1000, -1000)` — se va a la esquina superior izquierda, un punto que siempre existe. Así "resetea" su posición.
3. `mouse.moveTo(X, Y)` — ya desde la esquina, se mueve al punto exacto donde debe caer el tap.

Hay dos versiones: `irAlCentro()` (lenta, pasos de 250 ms) cuando arranca el auto-tap, e `irAlCentroRapido()` (pasos de 25 ms) antes de cada tap, para no perder tiempo entre un tap y otro.

### 3. El punto aleatorio: nunca el mismo pixel

El centro está en `CENTRO_X = 200`, `CENTRO_Y = 400`, y cada tap sortea su punto:

```cpp
tapX = CENTRO_X + random(-RANGO_ALEATORIO, RANGO_ALEATORIO + 1);
tapY = CENTRO_Y + random(-RANGO_ALEATORIO, RANGO_ALEATORIO + 1);
```

Con `RANGO_ALEATORIO = 5`, cada tap cae en CENTRO ± 5 px en X y en Y. Son 121 puntos posibles, así el tap no cae siempre exactamente en el mismo pixel. Cada ciclo hace un **doble click** (`mouse.doubleClick`), que es lo que en TikTok suma el like.

```mermaid
flowchart TD
    A[¿Bluetooth emparejado?] -->|No| B[LED apagado, espera]
    B --> A
    A -->|Sí| C[¿Botón D4 pulsado?]
    C -->|Sí| D[Arranca o para el auto-tap]
    D --> E[Calibra al centro: 200, 400]
    E --> F[Sortea punto aleatorio ± 5 px]
    F --> G[Mueve rápido al punto y doble click]
    G --> H[Espera 200 ms]
    H --> F
    C -->|No| I{¿Auto-tap activo?}
    I -->|Sí| F
    I -->|No| A
```

---

## ⚠️ PRIMERO: instala estas 2 librerías (en este orden)

> **Este es el paso que hace que funcione.** Sin estas librerías, el proyecto no compila.

### 1️⃣ NimBLE-Arduino

1. En Arduino IDE: **Sketch > Incluir librería > Administrar bibliotecas...**
2. Busca: `NimBLE-Arduino`
3. Autor: **h2zero**
4. Versión: **2.3.8 o mayor**
5. Dale a **Instalar**.

### 2️⃣ HijelHID_BLEMouse

1. En la misma ventana de **Administrar bibliotecas...**
2. Busca: `HijelHID_BLEMouse`
3. Autor: **hijelhub**
4. Dale a **Instalar**.

---

## 💻 Instalación y carga del código

### Requisitos

- **Arduino IDE 2.x**
- **Core ESP32 3.x** instalado *(Herramientas > Placa > Gestor de tarjetas > busca `esp32` de Espressif)*
- Las 2 librerías de arriba, en ese orden

### Configuración de la placa

| Ajuste | Valor |
| :--- | :--- |
| Placa | **DOIT ESP32 DEVKIT V1** o **ESP32 Dev Module** |
| Puerto | El puerto COM / USB de tu ESP32 |
| Upload Speed | 921600 *(o 115200 si te falla la carga)* |

### Pasos

1. Clona o descarga este repositorio.
2. Abre `taper_bluetooth_esp32_wroom32_v3/taper_bluetooth_esp32_wroom32_v3.ino` en Arduino IDE.
3. Conecta el ESP32 por USB y selecciona su puerto.
4. Dale a **Subir** (flecha →).
5. Abre el Monitor Serie a **115200 baudios**. Debe decir:

```
Taper BLE listo. Busca ESP32-Taper-Mouse en Bluetooth.
Pulsa el botón en D4 para arrancar / parar.
```

---

## 📲 Emparejar con el teléfono

### Android

1. Abre **Ajustes > Bluetooth** y prende el Bluetooth.
2. Espera y elige **`ESP32-Taper-Mouse`** en la lista de dispositivos disponibles.
3. Dale a **Sincronizar**. No pide PIN.
4. Queda en "Dispositivos conectados" y el teléfono lo ve como un mouse.

### Windows / macOS / Linux

Configuración / Preferencias > Bluetooth > buscar dispositivos > `ESP32-Taper-Mouse` > Emparejar. El mismo código funciona como mouse normal en la computadora.

> 💡 El ESP32 solo acepta **una conexión BLE a la vez**. Si no aparece en el teléfono, revisa que no siga conectado a tu computadora.

> ✅ **Lo que funcionó en la primera prueba:** el ESP32 se sincronizó con un teléfono Android (Motorola), el botón arrancó el auto-tap y los taps empezaron a llegar al live de TikTok. Al final del video se ven **210 likes enviados** sin tocar la pantalla.

---

## 💾 Código

El código completo está en [`taper_bluetooth_esp32_wroom32_v3/taper_bluetooth_esp32_wroom32_v3.ino`](taper_bluetooth_esp32_wroom32_v3/taper_bluetooth_esp32_wroom32_v3.ino).

```cpp
#include <HijelHID_BLEMouse.h>
#define nombre "ESP32-Taper-Mouse"
HijelBLEMouse mouse(nombre, "Crucito", 100);

const uint8_t PIN_BOTON = 4;
const uint8_t PIN_LED   = 2;
const int CENTRO_X = 200;
const int CENTRO_Y = 400;
const int RANGO_ALEATORIO = 5;
const unsigned long INTERVALO_MS = 200;

bool tocando = false;
bool botonAntes = false;
unsigned long ultimoCambioBoton = 0;
unsigned long ultimoTap = 0;
int ultimoTapX = -1;
int ultimoTapY = -1;
bool band = true;

void irAlCentro(int X, int Y) {
  mouse.move(5, 0);
  delay(250);
  mouse.moveTo(-1000, -1000, 250);
  mouse.moveTo(X, Y, 250);
}

void irAlCentroRapido(int X, int Y) {
  mouse.move(5, 0);
  delay(25);
  mouse.moveTo(-4000, -4000, 25);
  mouse.moveTo(X-100, Y-100, 25);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  //if(band) mouse.clearBonds();

  mouse.begin();
  Serial.print("Taper BLE listo. Busca ");
  Serial.print( nombre);
  Serial.println("en Bluetooth.");
  Serial.println("Pulsa el botón en D4 para arrancar / parar.");
}

void loop() {
  if (!mouse.isPaired()) {
    digitalWrite(PIN_LED, LOW);
    delay(200);
    return;
  }

  bool boton = (digitalRead(PIN_BOTON) == LOW);
  unsigned long ahora = millis();
  if (boton != botonAntes && ahora - ultimoCambioBoton >= 50) {
    ultimoCambioBoton = ahora;
    if (boton) {
      tocando = !tocando;
      if (tocando) {
        Serial.println("Auto-tap ARRANCADO. Calibrando al centro...");
        irAlCentro(CENTRO_X,CENTRO_Y);
        ultimoTap = millis();
      }
      else { Serial.println("Auto-tap PARADO."); }
    }
    botonAntes = boton;
  }

  digitalWrite(PIN_LED, tocando ? HIGH : LOW);
  if (tocando && ahora - ultimoTap >= INTERVALO_MS) {
    int tapX, tapY;
    tapX = CENTRO_X + random(-RANGO_ALEATORIO, RANGO_ALEATORIO + 1);
    tapY = CENTRO_Y + random(-RANGO_ALEATORIO, RANGO_ALEATORIO + 1);
    //tapX = CENTRO_X;
    //tapY = CENTRO_Y;

    irAlCentroRapido(tapX,tapY);
    if(band==true)
    {
      band = false;
      mouse.doubleClick(MouseButton::Left);
      delay(15);
      Serial.println("doble TAP");
    }
    mouse.doubleClick(MouseButton::Left);
    Serial.print("TAP en ");
    Serial.print(tapX);
    Serial.print(", ");
    Serial.println(tapY);
    ultimoTap = ahora;
  }

  delay(15);
}
```

### Las constantes que puedes cambiar

| Constante | Valor | Qué hace |
| :--- | :---: | :--- |
| `CENTRO_X` | `200` | Coordenada X del centro donde cae el tap |
| `CENTRO_Y` | `400` | Coordenada Y del centro donde cae el tap |
| `RANGO_ALEATORIO` | `5` | El tap cae en CENTRO ± 5 px, en X e Y |
| `INTERVALO_MS` | `200` | Tiempo entre taps (200 ms = 5 taps por segundo) |
| `PIN_BOTON` | `4` | Pin del botón arranca / para |
| `PIN_LED` | `2` | Pin del LED indicador |
| `nombre` | `"ESP32-Taper-Mouse"` | Nombre Bluetooth que aparece en el teléfono |

> 💡 **Ajusta el centro a tu pantalla:** cambia `CENTRO_X` y `CENTRO_Y` hasta que el tap caiga donde lo necesitas. El Monitor Serie te muestra en qué punto cayó cada tap.

---

## 🧪 La prueba

Lo que se ve en el video de la prueba (live de TikTok, objetivo de regalos 242/7777):

| Momento | Qué pasa |
| :--- | :--- |
| Al subir el código | El Monitor Serie dice `Taper BLE listo. Busca ESP32-Taper-Mouse en Bluetooth.` |
| Al sincronizar | El teléfono muestra `ESP32-Taper-Mouse25` en Bluetooth y queda en "Dispositivos conectados" |
| Al pulsar el botón | El Monitor Serie dice `Auto-tap ARRANCADO. Calibrando al centro...` y el LED se prende |
| Durante el auto-tap | El Monitor Serie muestra un tap cada 200 ms: `TAP en 201, 398`, `TAP en 205, 399`, `TAP en 201, 399`... |
| Al final del live | Se ven **210 likes enviados** sin tocar la pantalla |
| Al pulsar el botón otra vez | El Monitor Serie dice `Auto-tap PARADO.` y el LED se apaga |

---

## 🛠️ Solución de problemas

| Problema | Causa probable | Solución |
| :--- | :--- | :--- |
| `HijelHID_BLEMouse.h: No such file or directory` | Falta la librería | Instala **primero** NimBLE-Arduino **2.3.8 o mayor**, luego **HijelHID_BLEMouse** |
| Error `std::string` en `BleMouse.cpp` | Librería T-vK vieja con core 3.x | **No uses T-vK.** Usa el código de este repo, con `HijelHID_BLEMouse.h` |
| No aparece `ESP32-Taper-Mouse` en Bluetooth | Ya está conectado a otro dispositivo | Desconéctalo de la computadora, presiona RST en el ESP32 y busca de nuevo |
| Se conecta pero el tap no llega al teléfono | Quedó conectado pero no emparejado del todo | **Desconecta y vuelve a conectar** el Bluetooth en el teléfono |
| El tap cae fuera del centro de la pantalla | El centro depende de tu teléfono | Ajusta `CENTRO_X` y `CENTRO_Y` hasta que caiga donde lo necesitas |
| El tap cae siempre en el mismo punto | `RANGO_ALEATORIO` en 0 o el sorteo no se aplica | Revisa que `RANGO_ALEATORIO` sea 5 y que el código use `random()` como en el repo |
| El botón no arranca / para | Botón mal conectado | El botón va de **D4 a GND** al pulsar, con `INPUT_PULLUP`, sin resistencia externa |
| El LED nunca prende | LED externo mal conectado | Usa el **LED integrado de la DevKit V1 (GPIO 2)**, que es el que controla el código |

---

## 🚀 Ideas para ampliarlo

Proyectos hermanos de la serie ESP32 + Bluetooth:

- [x] **Mouse Bluetooth con joystick** — [Tik-Tok-Mouse-bluetooth-con-un-esp32-Joystick](https://github.com/ingiavanbeto/Tik-Tok-Mouse-bluetooth-con-un-esp32-Joystick)
- [x] **Teclado Bluetooth con joystick** — [Tik-Tok-Teclado-bluetooth-con-un-esp32-Joystick](https://github.com/ingiavanbeto/Tik-Tok-Teclado-bluetooth-con-un-esp32-Joystick)
- [x] **TAP-TAPER** (este repo)
- [ ] **Que nunca repita el punto anterior**: guardar el último tap y volver a sortear si sale el mismo punto.
- [ ] **Velocidad ajustable sin recompilar**: un segundo botón para subir o bajar `INTERVALO_MS` en caliente.
- [ ] **Modo clic simple / doble click**: cambiar entre clic simple y doble click con una pulsación larga del botón.
- [ ] **Batería portátil**: alimentar el ESP32 con una powerbank para usarlo lejos de la PC.

---

## 🎬 Video

- TikTok **[@profe.ivan.cruz](https://www.tiktok.com/@profe.ivan.cruz)** — video "Mouse Bluetooth con ESP32: TAP automático en Android" (en producción), donde se explica qué es un mouse Bluetooth, cómo se sincroniza, cómo funciona el tap automático y la prueba en un live de TikTok.

---

## 👤 Autor

**Ivan Cruz** — [@ingiavanbeto](https://github.com/ingiavanbeto)

Proyecto hermano de [Tik-Tok-Mouse-bluetooth-con-un-esp32-Joystick](https://github.com/ingiavanbeto/Tik-Tok-Mouse-bluetooth-con-un-esp32-Joystick): mismo ESP32, misma librería, ahora haciendo tap automático en Android.

Si te sirvió, dale ⭐ al repo y compártelo.

---

### 📄 Licencia

MIT — úsalo, modifícalo y compártelo libremente, solo conserva el crédito al autor.
