# Smart Pillbox

Projeto Smart Object · Redes de Sensores e Internet das Coisas · UMAIA · 2026

Uma caixa de medicamentos que avisa à hora da toma e insiste quando a dose é esquecida, construída com um Arduino Uno.

## Índice

- [Smart Pillbox](#smart-pillbox)
  - [Índice](#índice)
  - [1. A ideia do Smart Object](#1-a-ideia-do-smart-object)
  - [2. Protótipo](#2-protótipo)
  - [3. Documentos](#3-documentos)
  - [4. Componentes e pinos](#4-componentes-e-pinos)
    - [Componentes](#componentes)
    - [Pinos do Arduino](#pinos-do-arduino)
    - [Ecrã LCD 16x2](#ecrã-lcd-16x2)
    - [Divisor de tensão do Bluetooth](#divisor-de-tensão-do-bluetooth)
  - [5. Bibliotecas usadas](#5-bibliotecas-usadas)
  - [6. Como usar](#6-como-usar)
  - [7. Comandos](#7-comandos)
  - [8. Autores](#8-autores)

---

## 1. A ideia do Smart Object

**O problema:** Muitas pessoas esquecem-se de tomar os medicamentos à hora certa, sobretudo pessoas idosas, doentes crónicos e quem faz tratamentos longos com várias tomas por dia. Uma dose falhada ou repetida torna o tratamento menos eficaz.

**A solução:** O Smart Pillbox avisa quando chega a hora da toma. Se a dose for esquecida, alerta com luz, som e mensagens até alguém ir à caixa. Junta os três elementos de um Smart Object:

| Elemento | Componente | Papel |
|---|---|---|
| Sensor | Sensor de toque TTP223 | Deteta quando a pessoa vai à caixa buscar o medicamento |
| Atuadores | 2 LEDs, buzzer e ecrã LCD 16x2 | Avisam à hora da toma e alertam quando a dose é esquecida |
| Comunicação | Módulo Bluetooth HC-05 | O telemóvel controla a caixa com comandos |

**O ciclo:** A caixa repete três estados: espera, hora da toma e dose esquecida. Na demonstração os tempos são curtos (60 s entre tomas e 20 s de tolerância); numa caixa real seriam, por exemplo, 8 horas e 30 minutos.

**Só conta um toque novo:** se alguém já tiver o dedo no sensor quando começa a hora da toma, tem de o largar e tocar outra vez. Assim a dose nunca é dada como tomada por engano.

---

## 2. Protótipo

O protótipo montado em cada fase do ciclo:

| Espera | Hora da toma |
|:-:|:-:|
| ![Protótipo em espera](images/espera.jpeg) | ![Protótipo na hora da toma](images/hora.jpeg) |
| LEDs apagados e o ecrã com o tempo até à próxima toma (`Prox toma: 56s`) | O LED amarelo pisca e o ecrã mostra `HORA DA TOMA!` |

| Dose tomada | Dose esquecida |
|:-:|:-:|
| ![Protótipo depois do toque](images/tomada.jpeg) | ![Protótipo com a dose esquecida](images/esquecida.jpeg) |
| Depois do toque, o ecrã mostra `Dose tomada!` e a contagem `OK:1 Falhas:1` | O LED azul acende, o buzzer apita e o ecrã mostra `DOSE ESQUECIDA!` |

O vídeo da caixa a funcionar está em [`video/Video_SmartPill.mp4`](video/Video_SmartPill.mp4).

---

## 3. Documentos

- [Relatório (Markdown)](docs/Relatorio_SmartPillbox.md)
- [Relatório (Word)](docs/Relatorio_SmartPillbox.md)
- [Apresentação (PowerPoint)](docs/Apresentacao_Smart_Pillbox.pptx)
- [Proposta inicial (PDF)](docs/Proposta_SmartPillbox.pdf)
- [Código](src/Code_SmartPillbox.ino)
- [Vídeo](video/Video_SmartPill.mp4)

```
SmartPillbox/
├── README.md
├── src/
│   └── Code_SmartPillbox.ino
│
├── docs/
│   ├── Relatorio_SmartPillbox.docx
│   ├── Relatorio_SmartPillbox.md
│   └── Apresentacao_Smart_Pillbox.pptx
│
├── images/
│   ├── espera.jpeg
│   ├── hora.jpeg
│   ├── tomada.jpeg
│   └── esquecida.jpeg
└── video/
    └── Video_SmartPill.mp4
```


## 4. Componentes e pinos

### Componentes

| Componente | Função |
|---|---|
| Arduino Uno + cabo USB | Corre o programa e controla tudo |
| Breadboard e fios | Ligações sem soldar |
| Sensor de toque TTP223 | Deteta que a pessoa foi à caixa |
| LED amarelo | Aviso de hora da toma (pisca) |
| LED azul | Aviso de dose esquecida (aceso fixo) |
| Buzzer | Alerta sonoro da dose esquecida |
| Ecrã LCD 16x2 | Mostra o estado e o tempo que falta |
| Módulo Bluetooth HC-05 | Recebe os comandos do telemóvel |
| Resistência 1 kΩ | Divisor de tensão do Bluetooth |
| Resistência 2 kΩ | Divisor de tensão do Bluetooth |
| Telemóvel Android | Envia comandos pela app Serial Bluetooth Terminal |

### Pinos do Arduino

Todos os componentes partilham a alimentação das filas + (5 V) e − (GND) da breadboard.

| Pino | Componente | Notas |
|:-:|---|---|
| 0, 1 | — | Sem ligação: reservados para o USB |
| 2 | Sensor de toque (I/O) | VCC → +, GND → − |
| 3 | LED amarelo | Perna curta → − |
| 4 | LED azul | Perna curta → − |
| 5, 6, 7, 8 | LCD D4, D5, D6, D7 | Modo de 4 bits |
| 9 | Buzzer (+) | Perna − → − |
| 10 | HC-05 TXD | |
| 11 | HC-05 RXD | Através do divisor de tensão |
| 12 | LCD RS | |
| 13 | LCD E | |
| 5V / GND | Filas + e − | Ponte entre os dois lados da breadboard |

### Ecrã LCD 16x2

| Pino do ecrã | Liga a |
|:-:|---|
| VSS, V0, RW, K | Fila − |
| VDD, A | Fila + |
| RS | Pino 12 |
| E | Pino 13 |
| D4, D5, D6, D7 | Pinos 5, 6, 7, 8 |
| D0–D3 | Não se ligam |

### Divisor de tensão do Bluetooth

O RXD do HC-05 funciona a 3,3 V e o Arduino envia 5 V. O pino 11 passa por uma resistência de 1 kΩ até ao RXD, e o RXD liga ao GND por uma de 2 kΩ, o que baixa o sinal para cerca de 3,3 V. Não liguem o RXD diretamente ao pino 11.

---

## 5. Bibliotecas usadas

As duas bibliotecas já vêm incluídas no Arduino IDE; não é preciso instalar nada.

| Biblioteca | Para quê |
|---|---|
| `SoftwareSerial` | Falar com o HC-05 nos pinos 10 e 11, deixando os pinos 0 e 1 livres para o USB |
| `LiquidCrystal` | Controlar o ecrã LCD em modo de 4 bits |

O programa é uma máquina de estados que não bloqueia: os tempos são medidos com `millis()`, por isso o Arduino continua a ler o sensor e os comandos enquanto os LEDs piscam e o buzzer apita. Os tempos ajustam-se no início do código:

```cpp
const unsigned long INTERVALO_ENTRE_TOMAS = 60;   // segundos até à próxima toma
const unsigned long TOLERANCIA            = 20;   // segundos para tomar antes do alerta
const unsigned long REPETIR_ALERTA        = 15;   // repete o alerta a cada X segundos
```

---

## 6. Como usar

**Carregar o programa**

1. Instalem o [Arduino IDE](https://www.arduino.cc/en/software).
2. Abram `src/SmartPillbox.ino`.
3. Escolham **Ferramentas → Placa → Arduino Uno** e a porta certa.
4. Carreguem em **Carregar**.
5. Abram o **Serial Monitor** a **9600 baud**.

Ao ligar, os LEDs piscam 3 vezes e o ecrã mostra `A arrancar...`. Não toquem no sensor nesses 3 segundos, porque o TTP223 está a calibrar-se.

**Ligar o telemóvel**

1. Emparelhem o telemóvel com o HC-05 nas definições de Bluetooth.
2. Abram a app **Serial Bluetooth Terminal** e liguem-se ao HC-05.
3. Enviem os comandos da secção seguinte.

**No dia a dia**

| O que acontece | O que fazer |
|---|---|
| O LED amarelo pisca e o ecrã mostra `HORA DA TOMA!` | Tocar no sensor nos 20 s seguintes |
| O LED azul acende e o buzzer apita | Tocar no sensor para dar a dose como tomada e calar o alerta |
| O ecrã mostra `Dose tomada!` | Nada: o ciclo recomeça sozinho |

O Arduino pode ser alimentado pelo PC ou por um powerbank. Sem o PC, os LEDs, o buzzer e o ecrã funcionam na mesma, e a caixa continua a aceitar comandos do telemóvel.


---

## 7. Comandos

Funcionam no Serial Monitor e na app Bluetooth.

| Comando | O que faz |
|:-:|---|
| `a` | Força a hora da toma agora (para demonstrações) |
| `r` | Reinicia o ciclo e cala os alertas |
| `s` | Mostra o estado e o número de tomas feitas e esquecidas |
| `p` | Mostra se o sensor está a ser tocado (`TOCADO` ou `livre`) |

Se o comando `p` disser `TOCADO` sem ninguém tocar no sensor, mudem `TOQUE_ATIVO` de `HIGH` para `LOW` no código.

---

## 8. Autores

| Nome | Número |
|---|:-:|
| Felipe Castilho | a047152 |
| Juliana Moreira | a047188 |

