// =====================================================================
//  Smart Pillbox - Caixa de Medicamentos Inteligente
//  Felipe Castilho (a047152) & Juliana Moreira (a047188)
//
//  Material: Arduino Uno (USB ao PC), breadboard, 2 LEDs (amarelo + azul),
//            sensor de toque TTP223 (3 pinos: I/O, GND, VCC),
//            modulo Bluetooth HC-05, ecra LCD 16x2, buzzer.
//
//  Como funciona:
//   1. Chega a "hora da toma"  -> LED AMARELO pisca + aviso no telemovel/PC
//   2. Se a pessoa tocar no sensor (tampa da caixa) dentro do prazo
//      -> dose TOMADA, LEDs apagam
//   3. Se o prazo passar sem toque -> LED AZUL acende e e enviado
//      um ALERTA por Bluetooth para o telemovel (e tambem para o PC por USB)
//   O ecra LCD mostra sempre o estado e o tempo que falta.
//   Enquanto a dose estiver esquecida (LED azul), o buzzer apita.
//
//  Comandos (no Serial Monitor OU na app Bluetooth do telemovel):
//   a -> forcar a hora da toma agora (para a demonstracao)
//   r -> reiniciar o ciclo
//   s -> mostrar estado atual
//   p -> ver o que o sensor de toque esta a ler agora (para testar)
// =====================================================================

#include <SoftwareSerial.h>
#include <LiquidCrystal.h>

// ---------- PINOS ----------
const int PIN_TOQUE        = 2;   // I/O do sensor de toque
const int PIN_LED_TOMA     = 3;   // LED amarelo - hora da toma
const int PIN_LED_ALERTA   = 4;   // LED azul    - alerta
const int PIN_BT_RX        = 10;  // liga ao TXD do HC-05
const int PIN_BT_TX        = 11;  // liga ao RXD do HC-05 (com divisor de tensao)
const int PIN_BUZZER       = 9;   // perna + do buzzer (a outra vai ao GND)
// LCD: RS -> 12, E -> 13, D4 -> 5, D5 -> 6, D6 -> 7, D7 -> 8 (ver mais abaixo)

// O TTP223 normalmente da HIGH quando e tocado.
// Se o comando 'p' disser "TOCADO" sem ninguem lhe tocar, mudem para LOW.
const int TOQUE_ATIVO = HIGH;

SoftwareSerial bt(PIN_BT_RX, PIN_BT_TX);

// ---------- ECRA LCD 16x2 ----------
//                RS  E  D4 D5 D6 D7
LiquidCrystal lcd(12, 13, 5, 6, 7, 8);
unsigned long ultimoLcd = 0;
unsigned long mensagemAte = 0;     // mostra "Dose tomada!" durante uns segundos

// ---------- TEMPOS (curtos para a demo; em segundos) ----------
// Na vida real seria p.ex. 8 horas entre tomas e 30 min de tolerancia.
const unsigned long INTERVALO_ENTRE_TOMAS = 60;   // segundos ate a proxima toma
const unsigned long TOLERANCIA            = 20;   // segundos para tomar antes do alerta
const unsigned long REPETIR_ALERTA        = 15;   // repete o alerta a cada X segundos

// ---------- ESTADOS ----------
enum Estado { ESPERA, HORA_DA_TOMA, ESQUECIDA };
Estado estado = ESPERA;

unsigned long inicioEstado = 0;
unsigned long ultimoPisca  = 0;
unsigned long ultimoAlerta = 0;
unsigned long ultimoBip    = 0;
bool ledTomaLigado = false;
int tomasFeitas = 0;
int tomasEsquecidas = 0;

// Escreve uma linha inteira no LCD (preenche com espacos o que sobrar)
void linhaLcd(int linha, String texto) {
  while (texto.length() < 16) texto += ' ';
  lcd.setCursor(0, linha);
  lcd.print(texto.substring(0, 16));
}

// ---------- ENVIAR PARA PC (USB) E TELEMOVEL (BLUETOOTH) AO MESMO TEMPO ----------
template <typename T> void enviar(T x)   { Serial.print(x);   bt.print(x); }
template <typename T> void enviarLn(T x) { Serial.println(x); bt.println(x); }

// ---------------------------------------------------------------------
unsigned long segundosNoEstado() {
  return (millis() - inicioEstado) / 1000;
}

void mudarEstado(Estado novo) {
  estado = novo;
  inicioEstado = millis();
}

void apagarLeds() {
  digitalWrite(PIN_LED_TOMA, LOW);
  digitalWrite(PIN_LED_ALERTA, LOW);
  ledTomaLigado = false;
  noTone(PIN_BUZZER);          // o buzzer cala-se sempre que os LEDs apagam
  digitalWrite(PIN_BUZZER, LOW);
}

bool sensorTocado() {
  return digitalRead(PIN_TOQUE) == TOQUE_ATIVO;
}

// So conta quando o sensor PASSA de "livre" para "tocado".
// Assim, se alguem ja tinha o dedo no sensor antes da hora, nao conta logo.
bool toqueAnterior = true;   // comeca "tocado" para obrigar a largar primeiro

bool toqueDetetado() {
  bool agora = sensorTocado();
  bool novoToque = agora && !toqueAnterior;
  toqueAnterior = agora;
  return novoToque;
}

void comecarToma() {
  mudarEstado(HORA_DA_TOMA);
  toqueAnterior = true;      // ignora o sensor ate ele ser largado
  enviarLn(F("HORA DA TOMA: tome o seu medicamento!"));
  if (sensorTocado()) {
    enviarLn(F("(o sensor esta a ser tocado - larguem e toquem outra vez)"));
  }
}

void mostrarEstado() {
  enviar(F("[ESTADO] "));
  switch (estado) {
    case ESPERA:
      enviar(F("A espera. Proxima toma em "));
      enviar(INTERVALO_ENTRE_TOMAS - segundosNoEstado());
      enviarLn(F(" s"));
      break;
    case HORA_DA_TOMA:
      enviar(F("Hora da toma! Faltam "));
      enviar(TOLERANCIA - segundosNoEstado());
      enviarLn(F(" s para o alerta"));
      break;
    case ESQUECIDA:
      enviarLn(F("Dose ESQUECIDA - alerta ativo"));
      break;
  }
  enviar(F("Tomas feitas: "));
  enviar(tomasFeitas);
  enviar(F(" | Esquecidas: "));
  enviarLn(tomasEsquecidas);
}

void tratarComando(char c) {
  if (c == 'a') {
    enviarLn(F(">> Toma forcada pelo utilizador"));
    comecarToma();
  } else if (c == 'r') {
    enviarLn(F(">> Ciclo reiniciado"));
    apagarLeds();
    mudarEstado(ESPERA);
  } else if (c == 's') {
    mostrarEstado();
  } else if (c == 'p') {
    enviar(F("Sensor de toque agora: "));
    enviarLn(sensorTocado() ? F("TOCADO") : F("livre"));
  }
}

void lerComandos() {
  if (Serial.available()) tratarComando(Serial.read());
  if (bt.available())     tratarComando(bt.read());
}

// Atualiza o ecra 4 vezes por segundo
void atualizarLcd() {
  if (millis() - ultimoLcd < 250) return;
  ultimoLcd = millis();

  if (millis() < mensagemAte) return;   // ainda a mostrar "Dose tomada!"

  switch (estado) {
    case ESPERA:
      linhaLcd(0, "Smart Pillbox");
      linhaLcd(1, "Prox toma: " + String(INTERVALO_ENTRE_TOMAS - segundosNoEstado()) + "s");
      break;
    case HORA_DA_TOMA:
      linhaLcd(0, "HORA DA TOMA!");
      linhaLcd(1, "Toque: " + String(TOLERANCIA - segundosNoEstado()) + "s");
      break;
    case ESQUECIDA:
      linhaLcd(0, "DOSE ESQUECIDA!");
      linhaLcd(1, "Toque na caixa");
      break;
  }
}

void mostrarDoseTomada() {
  linhaLcd(0, "Dose tomada!");
  linhaLcd(1, "OK:" + String(tomasFeitas) + "  Falhas:" + String(tomasEsquecidas));
  mensagemAte = millis() + 3000;
}

// ---------------------------------------------------------------------
void setup() {
  Serial.begin(9600);
  bt.begin(9600);            // velocidade por defeito do HC-05
  pinMode(PIN_LED_TOMA, OUTPUT);
  pinMode(PIN_LED_ALERTA, OUTPUT);
  pinMode(PIN_TOQUE, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  lcd.begin(16, 2);
  linhaLcd(0, "Smart Pillbox");
  linhaLcd(1, "A arrancar...");

  // O TTP223 calibra-se sozinho ao ligar: nao lhe toquem nestes 3 segundos.
  enviarLn(F("Smart Pillbox a arrancar... (nao toquem no sensor)"));
  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_LED_TOMA, HIGH);
    digitalWrite(PIN_LED_ALERTA, HIGH);
    delay(500);
    apagarLeds();
    delay(500);
  }

  enviarLn(F("Smart Pillbox pronta!"));
  enviarLn(F("Comandos: a = toma agora | r = reiniciar | s = estado | p = sensor"));
  mudarEstado(ESPERA);
}

void loop() {
  lerComandos();
  atualizarLcd();

  switch (estado) {

    // 1) A espera da proxima toma
    case ESPERA:
      if (segundosNoEstado() >= INTERVALO_ENTRE_TOMAS) {
        comecarToma();
      }
      break;

    // 2) Hora da toma: LED amarelo pisca, espera pelo toque
    case HORA_DA_TOMA:
      if (millis() - ultimoPisca >= 500) {
        ultimoPisca = millis();
        ledTomaLigado = !ledTomaLigado;
        digitalWrite(PIN_LED_TOMA, ledTomaLigado);
      }

      if (toqueDetetado()) {
        tomasFeitas++;
        apagarLeds();
        enviar(F("OK: dose tomada apos "));
        enviar(segundosNoEstado());
        enviarLn(F(" s"));
        mudarEstado(ESPERA);
        mostrarDoseTomada();
      } else if (segundosNoEstado() >= TOLERANCIA) {
        tomasEsquecidas++;
        apagarLeds();
        digitalWrite(PIN_LED_ALERTA, HIGH);
        enviarLn(F("ALERTA: a medicacao NAO foi tomada a horas!"));
        mudarEstado(ESQUECIDA);
        ultimoAlerta = millis();
        ultimoBip = millis() - 1000;   // comeca a apitar logo
      }
      break;

    // 3) Esquecida: LED azul aceso ate a pessoa tocar no sensor
    case ESQUECIDA:
      if (toqueDetetado()) {
        tomasFeitas++;
        apagarLeds();
        enviar(F("OK: dose tomada com atraso de "));
        enviar(TOLERANCIA + segundosNoEstado());
        enviarLn(F(" s"));
        mudarEstado(ESPERA);
        mostrarDoseTomada();
      } else {
        // Bip curto a cada segundo: 0,2 s a apitar, 0,8 s calado
        if (millis() - ultimoBip >= 1000) {
          ultimoBip = millis();
          tone(PIN_BUZZER, 2000, 200);
        }
        if (millis() - ultimoAlerta >= REPETIR_ALERTA * 1000UL) {
          ultimoAlerta = millis();
          enviarLn(F("ALERTA: a medicacao continua por tomar!"));
        }
      }
      break;
  }

  delay(50);
}
