# Sensor de Estacionamento com Arduino

Projeto que imita o sensor de ré de um carro. Um sensor ultrassônico mede a distância até um objeto e o sistema avisa o quão perto ele está de três formas:

- **LEDs:** verde, amarelo ou vermelho
- **Buzzer:** silêncio, bipes que aceleram, ou som contínuo
- **Painel web:** a tela inteira muda de cor (SEGURO, ALERTA, CUIDADO)

| Distância | Estado | LED | Buzzer | Painel |
|---|---|---|---|---|
| Acima de 100 cm (ou nada detectado) | SEGURO | Verde | Silêncio | Tela verde |
| 51 a 100 cm | ALERTA | Amarelo | Bipes, mais rápidos e agudos ao se aproximar | Tela amarela |
| Até 50 cm | CUIDADO | Vermelho | Som contínuo | Tela vermelha |

## Componentes

- Arduino Uno
- Sensor ultrassônico HC-SR04
- 3 LEDs (vermelho, amarelo, verde)
- 3 resistores de 220 Ω
- Buzzer piezo **passivo**
- Protoboard e jumpers

## Ligações

| Componente | Pino do componente | Arduino |
|---|---|---|
| HC-SR04 | VCC | 5V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | 9 |
| HC-SR04 | ECHO | 10 |
| LED vermelho | Anodo (+) | 4 |
| LED amarelo | Anodo (+) | 3 |
| LED verde | Anodo (+) | 2 |
| Cada LED | Catodo (−) | Resistor 220 Ω → GND |
| Buzzer | + | 8 |
| Buzzer | − | GND |

## Estrutura do projeto

```
projeto-sensor/
├── sensor_estacionamento/
│   └── sensor_estacionamento.ino   # código do Arduino
├── diagram.json                    # circuito para o simulador Wokwi
├── wokwi.toml                      # configuração do Wokwi
├── ponte.py                        # repassa a serial do Wokwi para o painel
└── painel-sensor.html              # painel web
```

## Como funciona

1. O Arduino dispara um pulso de 10 µs no pino TRIG.
2. O sensor emite ultrassom e mantém o pino ECHO em nível alto até o eco voltar.
3. O Arduino mede esse tempo com `pulseIn()` e calcula a distância:
   `distância (cm) = tempo (µs) × 0,034 ÷ 2`
4. Com a distância, ele acende o LED, controla o buzzer e envia pela serial uma linha no formato `ESTADO;distância` (ex.: `ALERTA;75`).
5. O painel web lê essas linhas e pinta a tela.

Os limites ficam no topo do código e podem ser ajustados:

```cpp
const int LIMITE_PERTO = 50;   // abaixo: CUIDADO
const int LIMITE_MEDIO = 100;  // abaixo: ALERTA | acima: SEGURO
```

## Requisitos

- [Arduino CLI](https://arduino.github.io/arduino-cli/) com o core `arduino:avr`
- Python 3 com `pyserial` e `websockets`
- Google Chrome ou Microsoft Edge (para o painel)
- Para simular: VS Code com a extensão **Wokwi Simulator** e uma licença do Wokwi

```
arduino-cli core update-index
arduino-cli core install arduino:avr
python -m pip install pyserial websockets
```

## Compilar

Na pasta `projeto-sensor`:

```
arduino-cli compile --fqbn arduino:avr:uno --output-dir build sensor_estacionamento
```

Gera `build/sensor_estacionamento.ino.hex`, que é usado pelo Wokwi. Recompile sempre que alterar o `.ino`.

## Rodar no simulador (Wokwi)

1. Compile o projeto.
2. No VS Code: `F1` → **Wokwi: Start Simulator**. Mantenha a aba do simulador visível, senão a simulação pausa.
3. Em outro terminal: `python ponte.py`
4. Abra `painel-sensor.html` no Chrome e clique em **Conectar simulador (Wokwi)**.
5. Clique no sensor HC-SR04 no simulador e arraste o controle de distância.

```
Wokwi ──RFC2217 (porta 4000)──▶ ponte.py ──WebSocket (porta 8765)──▶ painel
```

## Rodar com o Arduino físico

1. Monte o circuito conforme a tabela de ligações.
2. Grave o código no Arduino (pela IDE ou com `arduino-cli upload`).
3. **Feche o Monitor Serial** da IDE, porque a porta só pode ser usada por um programa por vez.
4. Abra `painel-sensor.html` no Chrome ou Edge e clique em **Conectar Arduino**.

O painel também tem um **modo demonstração**, que simula a distância com um controle deslizante, sem precisar de Arduino.

## Problemas comuns

| Sintoma | Causa provável |
|---|---|
| Distância sempre 0 | TRIG e ECHO trocados ou sensor sem alimentação |
| Um LED nunca acende | LED invertido (a perna longa é o +) |
| Painel não conecta ao Arduino | Monitor Serial da IDE aberto ou navegador sem Web Serial |
| Ponte fica "aguardando o simulador" | Simulador parado ou falta `rfc2217ServerPort = 4000` no `wokwi.toml` |
| Buzzer não muda de tom | Buzzer ativo em vez de passivo |

## Limitações

- O HC-SR04 é confiável até cerca de 2 m. Superfícies macias ou inclinadas podem não refletir o som.
- O simulador sempre mede certo, então ele valida a lógica mas não o comportamento do sensor real.
- O Tinkercad não permite conectar o painel web, porque a serial dele não sai do site.