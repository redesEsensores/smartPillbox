# Smart Pillbox – Caixa de Medicamentos Inteligente

**Relatório do projeto** · Projeto Smart Object

**Autores:** Felipe Castilho (a047152) e Juliana Moreira (a047188)  
**Unidade curricular:** Redes de Sensores e Internet das Coisas – UMaia  
**Data:** dezembro de 2026

## Índice

- [Smart Pillbox – Caixa de Medicamentos Inteligente](#smart-pillbox--caixa-de-medicamentos-inteligente)
  - [Índice](#índice)
  - [1. Introdução](#1-introdução)
  - [2. Funcionamento](#2-funcionamento)
    - [2.1 O protótipo em cada estado](#21-o-protótipo-em-cada-estado)
  - [3. Material utilizado](#3-material-utilizado)
  - [4. Montagem e ligações](#4-montagem-e-ligações)
    - [4.1 Ligações completas](#41-ligações-completas)
  - [5. Software](#5-software)
  - [6. Testes, problemas e soluções](#6-testes-problemas-e-soluções)
    - [6.1 Testes realizados](#61-testes-realizados)
  - [7. Limitações e melhorias futuras](#7-limitações-e-melhorias-futuras)
    - [7.1 Escalabilidade](#71-escalabilidade)
    - [7.2 Novas funcionalidades](#72-novas-funcionalidades)
  - [8. Da proposta à versão implementada](#8-da-proposta-à-versão-implementada)
  - [9. Conclusão](#9-conclusão)

---

## 1. Introdução

O Smart Pillbox é uma caixa de medicamentos que avisa quando chega a hora da toma e alerta com luz, som e o ecrã, e a versão futura avisaria um cuidador/doente que toma. O objetivo é ajudar quem se esquece de tomar medicamentos à hora certa, como pessoas idosas ou com tratamentos prolongados.

O protótipo foi construído com um Arduino Uno e cumpre os três elementos de um Smart Object:

- **Sensor:** um sensor de toque deteta quando a pessoa abre a caixa para tirar o medicamento.

- **Atuadores:** dois LEDs, um buzzer e um ecrã LCD dão avisos visuais e sonoros.

- **Comunicação:** um módulo Bluetooth liga a caixa a um telemóvel, a partir do qual se enviam comandos. As mensagens e os alertas aparecem no Serial Monitor, além do ecrã.

## 2. Funcionamento

A caixa repete um ciclo de três estados: espera, hora da toma e dose tomada/esquecida. Na demonstração os tempos são curtos (60 s entre tomas e 20 s de tolerância); numa caixa real seriam, por exemplo, 8 horas e 30 minutos.

![ciclo da caixa · 3 estados](../images/ciclo.jpg)

*Figura 1: Ciclo de funcionamento da caixa: espera, hora da toma e dose esquecida*

1.  **Espera:** Os LEDs estão apagados e o ecrã mostra quanto falta para a próxima toma.

2.  **Hora da toma:** O LED amarelo pisca, o ecrã mostra “HORA DA TOMA!” e o Serial Monitor do PC mostra um aviso. A pessoa tem 20 s para tocar no sensor.

3.  **Dose tomada:** Se a pessoa tocar no sensor a tempo, os LEDs apagam, o ecrã mostra “Dose tomada!” e o ciclo recomeça.

4.  **Dose esquecida:** Se o prazo passar, o LED azul acende, o buzzer apita uma vez por segundo, o ecrã mostra “DOSE ESQUECIDA!” e o Serial Monitor do PC mostra um ALERTA, repetido a cada 15 s. O alerta só para quando alguém toca no sensor.

Só conta um toque novo: se alguém já tiver o dedo no sensor quando começa a hora da toma, tem de o largar e tocar outra vez. Assim evita-se que a dose seja dada como tomada por engano.

### 2.1 O protótipo em cada estado

As fotografias mostram o protótipo montado em cada fase do ciclo.

**Espera:** LEDs apagados e o ecrã com o tempo até à próxima toma (“Prox toma: 56s”).

![Protótipo em espera: LEDs apagados e ecrã com Smart Pillbox, Prox toma: 56s](../images/espera.jpeg)

*Figura 2: Protótipo em espera: LEDs apagados e o ecrã com o tempo até à próxima toma*

**Hora da toma:** o LED amarelo pisca e o ecrã mostra “HORA DA TOMA!”.

![Protótipo na hora da toma: LED amarelo aceso e ecrã HORA DA TOMA!](../images/hora.jpeg)

*Figura 3: Protótipo na hora da toma: LED amarelo aceso e ecrã com "HORA DA TOMA!"*

**Dose tomada:** depois do toque no sensor, o ecrã mostra “Dose tomada!” e a contagem de tomas (“OK:1 Falhas:1”).

![Protótipo depois do toque: ecrã Dose tomada! com OK:1 Falhas:1](../images/tomada.jpeg)

*Figura 4: Protótipo depois do toque: ecrã com "Dose tomada!" e o contador OK/Falhas*

**Dose esquecida:** o LED azul acende, o buzzer apita e o ecrã mostra “DOSE ESQUECIDA!”.

![Protótipo com a dose esquecida: LED azul aceso e ecrã DOSE ESQUECIDA!](../images/esquecida.jpeg)

*Figura 5: Protótipo com a dose esquecida: LED azul aceso, buzzer a apitar e ecrã com "DOSE ESQUECIDA!"*

## 3. Material utilizado

| Componente             | Função                                                        |
|------------------------|---------------------------------------------------------------|
| Arduino Uno + cabo USB | Controla tudo e corre o programa                              |
| Breadboard e fios      | Ligações sem soldar                                           |
| Sensor de toque TTP223 | Deteta que a pessoa foi à caixa                               |
| LED amarelo            | Aviso de hora da toma (pisca)                                 |
| LED azul               | Aviso de dose esquecida (aceso fixo)                          |
| Buzzer                 | Alerta sonoro da dose esquecida                               |
| Ecrã LCD 16x2          | Mostra o estado e o tempo que falta                           |
| Módulo Bluetooth HC-05 | Recebe os comandos enviados do telemóvel                      |
| Resistência 1 kΩ       | Divisor de tensão do Bluetooth                                |
| Resistência 2 kΩ       | Divisor de tensão do Bluetooth                                |
| Telemóvel Android      | Envia os comandos a, r, s e p (app Serial Bluetooth Terminal) |

O Arduino pode ser alimentado pelo PC (USB) ou por um powerbank. Sem o PC, a caixa funciona na mesma (LEDs, buzzer e ecrã) e continua a aceitar comandos do telemóvel.

## 4. Montagem e ligações

Todos os componentes partilham a alimentação das filas + (5V) e - (GND) da breadboard. A tabela resume onde cada componente liga ao Arduino.

| Pino do Arduino | Componente            | Notas                                   |
|-----------------|-----------------------|-----------------------------------------|
| 0, 1            | Livres                | usados pela ligação USB                 |
| 2               | Sensor de toque (I/O) | VCC → +, GND → -                        |
| 3               | LED amarelo           | perna curta → -                         |
| 4               | LED azul              | perna curta → -                         |
| 5, 6, 7, 8      | LCD D4, D5, D6, D7    | modo de 4 bits                          |
| 9               | Buzzer (+)            | perna - → -                             |
| 10              | HC-05 TXD             |                                         |
| 11              | HC-05 RXD             | através do divisor de tensão            |
| 12              | LCD RS                |                                         |
| 13              | LCD E                 |                                         |
| 5V / GND        | filas + e -           | ponte entre os dois lados da breadboard |

**Ecrã LCD:** Está encaixado na breadboard (colunas 40 a 55). VSS, V0, RW e K ligam a - . VDD e A ligam a + . D0 a D3 não são usados.

**Divisor de tensão:** O RXD do HC-05 funciona a 3,3 V e o Arduino envia 5 V. Por isso o pino 11 passa por uma resistência de 1 kΩ até ao RXD, e o RXD liga ao GND por uma de 2 kΩ, o que baixa o sinal para cerca de 3,3 V.

### 4.1 Ligações completas

As tabelas seguintes indicam, buraco a buraco, onde está cada componente na breadboard e onde liga cada fio. As colunas têm números e as linhas letras: os buracos a-e da mesma coluna estão ligados entre si, tal como os f-j.

**Energia**

| De                                      | Para               |
|-----------------------------------------|--------------------|
| 5V do Arduino                           | fila +             |
| GND do Arduino                          | fila -             |
| Ponte entre os dois lados da breadboard | \+ com + e - com - |

**LED amarelo (hora da toma) → pino 3**

| O quê       | Onde         |
|-------------|--------------|
| Perna longa | a10          |
| Perna curta | a11          |
| Fio         | e10 → pino 3 |
| Fio         | b11 → fila - |

**LED azul (alerta) → pino 4**

| O quê       | Onde         |
|-------------|--------------|
| Perna longa | a15          |
| Perna curta | a16          |
| Fio         | e15 → pino 4 |
| Fio         | b16 → fila - |

**Buzzer → pino 9**

| O quê              | Onde         |
|--------------------|--------------|
| Perna comprida (+) | c20          |
| Perna curta (-)    | c23          |
| Fio                | e20 → pino 9 |
| Fio                | e23 → fila - |

**Sensor de toque (TTP223)**

| Pino do sensor | Liga a |
|----------------|--------|
| VCC            | fila + |
| GND            | fila - |
| I/O            | pino 2 |

**Bluetooth HC-05**

| Pino do HC-05 | Liga a                           |
|---------------|----------------------------------|
| +5V           | fila +                           |
| GND           | fila -                           |
| TXD           | pino 10                          |
| RXD           | fio para e35 (divisor de tensão) |
| STATE, EN     | não ligar                        |

**Divisor de tensão** (baixa os 5 V do Arduino para cerca de 3,3 V no RXD)

| O quê            | Onde          |
|------------------|---------------|
| Fio              | pino 11 → e28 |
| Resistência 1 kΩ | c28 → c35     |
| Resistência 2 kΩ | a35 → fila -  |

**Ecrã LCD 16x2** (encaixado na breadboard, com os pinos em f40 a f55; cada fio sai do buraco j da mesma coluna)

| Coluna | Pino do ecrã | Fio de j… para |
|--------|--------------|----------------|
| 40     | VSS          | fila -         |
| 41     | VDD          | fila +         |
| 42     | V0           | fila -         |
| 43     | RS           | pino 12        |
| 44     | RW           | fila -         |
| 45     | E            | pino 13        |
| 46–49  | D0–D3        | não ligar      |
| 50     | D4           | pino 5         |
| 51     | D5           | pino 6         |
| 52     | D6           | pino 7         |
| 53     | D7           | pino 8         |
| 54     | A            | fila +         |
| 55     | K            | fila -         |

São usadas 2 resistências no total, 1 de 1 kΩ e 1 de 2 kΩ, ambas no divisor de tensão do Bluetooth.

## 5. Software

O programa (SmartPillbox.ino) é uma máquina de estados com três estados: *ESPERA*, *HORA_DA_TOMA* e *ESQUECIDA*. O ciclo *loop()* corre a cada 50 ms e não bloqueia: os tempos são medidos com *millis()*, por isso o Arduino continua a ler o sensor e os comandos enquanto os LEDs piscam e o buzzer apita.

**Bibliotecas usadas** (já incluídas no Arduino IDE):

- *SoftwareSerial*, para falar com o HC-05 nos pinos 10 e 11, deixando os pinos 0 e 1 livres para o USB;

- *LiquidCrystal*, para controlar o ecrã em modo de 4 bits.

**O que o ecrã mostra:**

| Situação              | Linha 1         | Linha 2        |
|-----------------------|-----------------|----------------|
| Ao ligar              | Smart Pillbox   | A arrancar...  |
| Espera                | Smart Pillbox   | Prox toma: 45s |
| Hora da toma          | HORA DA TOMA!   | Toque: 15s     |
| Dose esquecida        | DOSE ESQUECIDA! | Toque na caixa |
| Depois de tocar (3 s) | Dose tomada!    | OK:1 Falhas:0  |

**Comandos** (no Serial Monitor ou na app Bluetooth):

| Comando | O que faz                                               |
|---------|---------------------------------------------------------|
| a       | força a hora da toma (para demonstrações)               |
| r       | reinicia o ciclo e cala os alertas                      |
| s       | mostra o estado e o número de tomas feitas e esquecidas |
| p       | mostra se o sensor está a ser tocado                    |

O programa envia as mensagens para o PC (USB) e para o Bluetooth através do Serial Monitor.

## 6. Testes, problemas e soluções

O projeto mudou durante a montagem por causa de três problemas de hardware. Cada um foi isolado com testes simples (por exemplo, o comando p e um programa só para o ecrã).

| Problema                                                                                         | Como foi diagnosticado                                                                                            | Solução                                                                                                                             |
|--------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------|
| O sensor de presença PIR (HC-SR501) indicava movimento a toda a hora, mesmo tapado               | Com o pino 2 ligado ao GND o Arduino lia “parado”; com o PIR ligado lia sempre “ativo”, mesmo com os fios certos. | Concluiu-se que o sensor estava avariado e foi substituído por um sensor de toque TTP223                                            |
| Os LEDs não acendiam                                                                             | Nas fotos da montagem viu-se que a perna curta dos LEDs não tinha ligação ao GND                                  | Ligou-se a perna curta de cada LED à fila –                                                                                         |
| O ecrã LCD acendia mas não escrevia nada (mostrava só uma fila de quadrados ou ficava em branco) | Um programa de teste só para o ecrã também falhava, o que apontou para as ligações                                | O ecrã, que estava ligado por fios soltos diretamente aos pinos, foi encaixado na breadboard; com contacto firme passou a funcionar |

**Problema por resolver: o telemóvel não recebe mensagens.** O telemóvel liga-se ao HC-05 e os comandos a, r, s e p funcionam, mas não recebe SMS como planeado inicialmente.

Também se corrigiu o código para só contar um toque novo, depois de se ver que um sensor já ativo dava a dose como tomada em 0 s.

### 6.1 Testes realizados

Cada componente foi testado isoladamente antes de se testar o ciclo completo. A tabela resume os testes, pela ordem em que foram feitos.

| Componente      | Teste                                                                   | Resultado                                                                        |
|-----------------|-------------------------------------------------------------------------|----------------------------------------------------------------------------------|
| Código          | Compilação de cada versão antes de a carregar no Arduino                | Sem erros                                                                        |
| Serial Monitor  | Arranque do Arduino e comandos a, s e p                                 | Mensagens e comandos a funcionar                                                 |
| Pino 2          | Pino ligado ao GND e depois vazio, com o comando p                      | “parado” nos dois casos: o Arduino estava bem                                    |
| Sensor de toque | Comando p sem e com o dedo no sensor                                    | “livre” e “TOCADO”                                                               |
| LEDs            | Arranque do programa; fio do LED ligado diretamente ao 5V               | Não acendiam: faltava a ligação ao GND; depois de corrigido piscaram no arranque |
| Ecrã LCD        | V0 ligado diretamente ao GND                                            | Fila de quadrados: contraste bom, sem dados                                      |
| Ecrã LCD        | Programa de teste só para o ecrã (“TESTE”)                              | Funcionou depois de encaixar o ecrã na breadboard                                |
| Bluetooth       | Emparelhar o HC-05 e enviar comandos pela app Serial Bluetooth Terminal | Os comandos funcionam e o telemóvel recebe os outputs desses comandos            |
| Ciclo completo  | Comando "a" e toque a tempo; comando "a" sem toque durante 20 s         | “Dose tomada!” e “DOSE ESQUECIDA!” com o LED azul (ver fotos na secção 2.1)      |

## 7. Limitações e melhorias futuras

O protótipo prova a ideia, mas tem limites que uma versão final teria de resolver.

| Limitação                                                                                                          | Melhoria possível                                                                                                                                                                   |
|--------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| O telemóvel só envia comandos e suas respostas: as mensagens e os alertas só aparecem no Serial Monitor e no ecrã. | Rever o caminho pino 11 → divisor → RXD para o telemóvel receber os alertas e enviar SMS com um módulo GSM (SIM800L) ou notificações pela internet com um ESP32 / ESP8266 com Wi-Fi |
| O horário é um intervalo fixo desde que a caixa liga e perde-se se faltar a energia                                | Usar um relógio de tempo real (RTC) para tomas a horas certas, por exemplo às 9h00                                                                                                  |
| O toque indica que a pessoa foi à caixa, não que tirou o medicamento                                               | Usar um sensor de peso (célula de carga HX711) por compartimento                                                                                                                    |
| Os tempos estão fixos no código                                                                                    | Configurar o horário a partir da app do telemóvel                                                                                                                                   |

### 7.1 Escalabilidade

- **Vários compartimentos:** um compartimento por toma (manhã, tarde e noite, ou um por dia da semana), cada um com o seu sensor e LED. Para ter pinos suficientes: um Arduino Mega, expansores de pinos (MCP23017) ou um LCD com módulo I2C, que usa 2 pinos em vez de 6.

- **Vários utilizadores:** um cuidador ou um lar a acompanhar várias caixas num só painel.

- **Ligação à internet:** trocar o Arduino Uno por um ESP32, que já tem Wi-Fi e Bluetooth, para guardar dados na nuvem e ter uma app.

- **Energia:** bateria recarregável e modo de poupança de energia, para a caixa não depender de cabo.

- **Produto final:** caixa impressa em 3D e placa de circuito própria em vez da breadboard.

### 7.2 Novas funcionalidades

| Área             | Funcionalidade                                                                          |
|------------------|-----------------------------------------------------------------------------------------|
| Avisos           | Avisar também o cuidador ou um familiar quando a dose é esquecida                       |
| Avisos           | Bluetooth Low Energy (com um ESP32), para funcionar também com iPhone                   |
| Horário          | Várias tomas por dia, cada uma com o seu horário                                        |
| Confirmar a toma | Sensor na tampa (por exemplo um interruptor magnético) para saber se a caixa foi aberta |
| Registo          | Histórico das tomas num cartão SD ou na nuvem, com relatórios para o médico             |
| Registo          | Contagem dos comprimidos e aviso quando estiverem a acabar                              |
| Acessibilidade   | Mensagens de voz (módulo DFPlayer) e vibração                                           |
| Acessibilidade   | Cores e símbolos pensados para pessoas com daltonismo                                   |

Com dados de saúde guardados na nuvem, seria preciso proteger a privacidade dos utilizadores (RGPD).

## 8. Da proposta à versão implementada

A versão implementada cumpre o objetivo da proposta, avisar a pessoa e alertar quando a dose é esquecida, mas com outro equipamento. A proposta inicial previa um ESP8266 com Wi-Fi, um sensor de peso (célula de carga com HX711), um relógio RTC, um LED vermelho, um buzzer e o envio de uma notificação pela internet.

O protótipo foi construído com o material fornecido na aula, à volta de um Arduino Uno. O sensor de peso deu lugar a um sensor de toque. Sem RTC, o horário passou a ser um intervalo medido pelo Arduino, com tempos curtos para a demonstração. Sem Wi-Fi, a comunicação passou para um módulo Bluetooth HC-05: o telemóvel envia comandos à caixa, mas as mensagens e os alertas aparecem no ecrã e no Serial Monitor. Por outro lado, a versão final ganhou um ecrã LCD, um segundo LED para a hora da toma e comandos para testar a caixa.

| Função           | Proposta                                                  | Versão implementada                                                                |
|------------------|-----------------------------------------------------------|------------------------------------------------------------------------------------|
| Microcontrolador | ESP8266, com Wi-Fi integrado                              | Arduino Uno                                                                        |
| Deteção da toma  | Sensor de peso (célula de carga + HX711)                  | Sensor de toque TTP223                                                             |
| Horário          | Relógio RTC DS3231, toma às 9h00 com 10 min de tolerância | Intervalo de 60 s medido com millis(), 20 s de tolerância                          |
| Alerta visual    | LED vermelho                                              | LED amarelo (hora da toma) e LED azul (dose esquecida)                             |
| Alerta sonoro    | Buzzer (tom de 1000 Hz)                                   | Buzzer com um bip por segundo (2000 Hz)                                            |
| Ecrã             | Nenhum                                                    | Ecrã LCD 16x2 com o estado e o tempo que falta                                     |
| Comunicação      | Wi-Fi: notificação por HTTP (webhook, IFTTT ou Telegram)  | Bluetooth HC-05: o telemóvel envia comandos; mensagens no ecrã e no Serial Monitor |
| Controlo manual  | Nenhum                                                    | Comandos a, r, s e p                                                               |

As peças que ficaram de fora, o sensor de peso, o relógio RTC e a ligação à internet, são as mesmas que aparecem nas melhorias futuras (secção 7).

## 9. Conclusão

O Smart Pillbox cumpre o objetivo: avisa a pessoa à hora da toma e, se a dose for esquecida, dá alertas visuais e sonoros até alguém ir à caixa, com as mensagens no Serial Monitor e no ecrã. O projeto junta um sensor, vários atuadores e comunicação sem fios (o telemóvel controla a caixa por Bluetooth) num único Smart Object.

A montagem ensinou-nos a diagnosticar avarias por partes, testando cada componente isoladamente, e mostrou que ligações mal encaixadas são uma das causas mais comuns de falhas. Com as melhorias indicadas, sobretudo o relógio real e o envio de alertas pela rede móvel ou pela internet, a caixa ficaria pronta para uso no dia a dia.
