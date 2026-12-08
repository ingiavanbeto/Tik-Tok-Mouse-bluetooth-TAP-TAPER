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
