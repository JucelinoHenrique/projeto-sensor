const int TRIG = 9, ECHO = 10;
const int VERDE = 2, AMARELO = 3, VERMELHO = 4;
const int BUZZER = 8;

const int LIMITE_PERTO = 50;
const int LIMITE_MEDIO = 100;

const int DURACAO_BIPE = 50;
const int INTERVALO_LENTO = 700;
const int INTERVALO_RAPIDO = 120;
const int FREQ_GRAVE = 1000;
const int FREQ_AGUDA = 1800;
const int FREQ_CONTINUO = 2200;

unsigned long ultimoBipe = 0;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(VERDE, OUTPUT);
  pinMode(AMARELO, OUTPUT);
  pinMode(VERMELHO, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}

long medirDistancia() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duracao = pulseIn(ECHO, HIGH, 30000);
  return duracao * 0.034 / 2;
}

void atualizarLeds(long d) {
  digitalWrite(VERDE,    d > LIMITE_MEDIO || d == 0);
  digitalWrite(AMARELO,  d > LIMITE_PERTO && d <= LIMITE_MEDIO);
  digitalWrite(VERMELHO, d > 0 && d <= LIMITE_PERTO);
}

void atualizarBuzzer(long d) {
  if (d == 0 || d > LIMITE_MEDIO) { noTone(BUZZER); return; }
  if (d <= LIMITE_PERTO) { tone(BUZZER, FREQ_CONTINUO); return; }

  int intervalo  = map(d, LIMITE_PERTO, LIMITE_MEDIO, INTERVALO_RAPIDO, INTERVALO_LENTO);
  int frequencia = map(d, LIMITE_PERTO, LIMITE_MEDIO, FREQ_AGUDA, FREQ_GRAVE);

  unsigned long agora = millis();
  if (agora - ultimoBipe >= (unsigned long)intervalo) {
    tone(BUZZER, frequencia, DURACAO_BIPE);
    ultimoBipe = agora;
  }
}

void enviarEstado(long d) {
  if (d == 0 || d > LIMITE_MEDIO) Serial.print("SEGURO");
  else if (d > LIMITE_PERTO)      Serial.print("ALERTA");
  else                            Serial.print("CUIDADO");
  Serial.print(';');
  Serial.println(d);
}

void loop() {
  long d = medirDistancia();
  enviarEstado(d);
  atualizarLeds(d);
  atualizarBuzzer(d);
  delay(30);
}