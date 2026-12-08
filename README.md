# 🖱️ Tik-Tok Mouse Bluetooth TAP-TAPER

![ESP32](https://img.shields.io/badge/ESP32-WROOM--32-007BFF?style=for-the-badge&logo=espressif)
![Arduino](https://img.shields.io/badge/Arduino_IDE-2.x-00979D?style=for-the-badge&logo=arduino)
![Bluetooth](https://img.shields.io/badge/Bluetooth-BLE_HID-0082FC?style=for-the-badge&logo=bluetooth)
![Android](https://img.shields.io/badge/Android-Probado-3DDC84?style=for-the-badge&logo=android)
![C++](https://img.shields.io/badge/Lenguaje-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus)

Un **mouse Bluetooth hecho con un ESP32** que hace **tap automático al centro de la pantalla de tu Android** con solo presionar un botón. Sin tocar el teléfono, sin cables, solo por Bluetooth. 📱⚡

> 🎥 **Video demostrativo:** próximamente en TikTok (canal Profe Iván Cruz).

---

## ❓ ¿Qué es?

Este proyecto convierte un ESP32 en un **mouse Bluetooth (BLE HID)**. El teléfono lo reconoce como un mouse normal y, al presionar un botón, el ESP32 empieza a hacer click solo, una y otra vez, en un punto alrededor del centro de la pantalla.

## 🎯 ¿Para qué sirve?

- **En un live de TikTok:** cada tap en la pantalla es un like, un apoyo al streamer. El mouse hace los taps solo mientras tú ves el live.
- **En cualquier app de Android** donde necesites toques repetidos en el mismo punto de la pantalla.
- **Para aprender:** un ejemplo práctico y completo de Bluetooth HID con ESP32.

## ⚙️ ¿Cómo funciona?

1. El ESP32 se anuncia por Bluetooth como un mouse HID.
2. Lo sincronizas desde el Bluetooth del teléfono, como cualquier mouse.
3. Presionas el botón y el ESP32 **calibra al centro** de la pantalla.
4. Empieza el auto-tap: **doble click cada 200 ms** en un punto aleatorio dentro de **± 5 pixeles** alrededor del centro, para que **nunca caiga dos veces en el mismo punto**.
5. Presionas el botón otra vez y se detiene. El LED te dice si está trabajando.

```text
Presiono el botón  →  Calibra al centro  →  TAP, TAP, TAP...
                                          (punto aleatorio ± 5 px)
Presiono el botón  →  Se detiene
```

## 🧰 Hardware necesario

| Componente | Descripción |
|---|---|
| ESP32-WROOM-32 DevKit V1 | El cerebro del proyecto (con Bluetooth) |
| 1 botón pulsador | Arranca / para el auto-tap |
| 1 LED | Indica si el auto-tap está activo |
| Cables y protoboard | Para las conexiones |

## 🔌 Conexiones

| Componente | Pin del ESP32 | Nota |
|---|---|---|
| Botón | **D4** (GPIO 4) | `INPUT_PULLUP`: lee LOW al presionar |
| LED | **D2** (GPIO 2) | HIGH = auto-tap activo |

## 💻 Software necesario

- **Arduino IDE** 2.x
- **Core ESP32** 3.x (desde el Gestor de Tarjetas: busca `arduino-esp32`)
- **NimBLE-Arduino** ≥ 2.3.8 (desde el Gestor de Librerías)
- **HijelHID_BLEMouse** (desde el Gestor de Librerías: busca `HijelHID`)
  - Librería BLE HID Mouse para ESP32, basada en NimBLE-Arduino.
  - Más información: https://registry.platformio.org/libraries/hijelhub/HijelHID_BLEMouse

## 🚀 Uso paso a paso

1. **Sube el código** al ESP32 desde el Arduino IDE.
2. **Abre el Monitor Serial** (115200 baudios). Verás:
   ```text
   Taper BLE listo. Busca ESP32-Taper-Mouse en Bluetooth.
   Pulsa el botón en D4 para arrancar / parar.
   ```
3. **Sincroniza en Android:** Ajustes → Bluetooth → busca `ESP32-Taper-Mouse` → Sincronizar. El teléfono lo ve como un mouse normal.
4. **Presiona el botón (D4):** el ESP32 calibra al centro y empieza el auto-tap. En el Monitor Serial verás:
   ```text
   Auto-tap ARRANCADO. Calibrando al centro...
   TAP en 201, 398
   TAP en 205, 399
   TAP en 198, 402
   ```
5. **Presiona el botón otra vez** para parar: `Auto-tap PARADO.`

## 🔧 Configuración

Todo se ajusta en las constantes al inicio del sketch:

| Constante | Valor por defecto | Qué hace |
|---|---|---|
| `CENTRO_X` | `200` | Coordenada X del centro donde cae el tap |
| `CENTRO_Y` | `400` | Coordenada Y del centro donde cae el tap |
| `RANGO_ALEATORIO` | `5` | El tap cae en CENTRO ± 5 px, en X e Y |
| `INTERVALO_MS` | `200` | Tiempo entre taps (200 ms) |
| `PIN_BOTON` | `4` | Pin del botón arranca / para |
| `PIN_LED` | `2` | Pin del LED indicador |
| Nombre Bluetooth | `ESP32-Taper-Mouse` | Nombre que aparece en el teléfono |

> 💡 **Ajusta el centro a tu pantalla:** cambia `CENTRO_X` y `CENTRO_Y` hasta que el tap caiga donde lo necesitas. El Monitor Serial te muestra en qué punto cayó cada tap.

## 📂 Estructura del repositorio

```text
Tik-Tok-Mouse-bluetooth-TAP-TAPER/
└── taper_bluetooth_esp32_wroom32_v3/
    └── taper_bluetooth_esp32_wroom32_v3.ino   ← el sketch (v3)
```

## ⚠️ Nota

Úsalo con responsabilidad y respeta las reglas de la plataforma donde lo uses. Este proyecto es educativo: su objetivo es aprender cómo funciona un mouse Bluetooth HID con ESP32.

---

## 👨‍🏫 Autor

**Profe Iván Cruz** — Electrónica, automatización y FPGA.

- GitHub: https://github.com/ingiavanbeto
- TikTok: Profe Iván Cruz
