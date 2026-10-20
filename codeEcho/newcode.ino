// --- PINOS DOS SENSORES ULTRASSÔNICOS (Fileira Esquerda) ---
// Pinos de Entrada (ECHO): Usamos os pinos Input-Only do ESP32 (34, 35 e VP/36)
// Pinos de Saída (TRIG): Usamos os GPIOs 32, 33 e 25
const int trigPinEsq = 32;
const int echoPinEsq = 34;

const int trigPinFrente = 33;
const int echoPinFrente = 35;

const int trigPinDir = 25;
const int echoPinDir = 36; // Serigrafia "VP" na placa equivale ao GPIO 36

// --- PINOS DOS MOTORES (Fileira Esquerda) ---
const int motorEsqPin = 26;
const int motorDirPin = 27;

// --- CONFIGURAÇÕES GERAIS ---
const int distanciaMaxima = 30; // Distância (cm) onde começa a reagir
const int distanciaMinima = 5;  // Distância (cm) de reação máxima

void setup() {
  // Mantido em 9600 para compatibilidade com o seu código atual no Next.js
  // (No ESP32, 115200 também é muito comum caso queira mais velocidade)
  Serial.begin(9600);
  
  pinMode(trigPinEsq, OUTPUT);
  pinMode(echoPinEsq, INPUT);
  
  pinMode(trigPinFrente, OUTPUT);
  pinMode(echoPinFrente, INPUT);
  
  pinMode(trigPinDir, OUTPUT);
  pinMode(echoPinDir, INPUT);
  
  pinMode(motorEsqPin, OUTPUT);
  pinMode(motorDirPin, OUTPUT);
  
  // Inicializa os motores desligados (lógica invertida original: 255 = desligado, 0 = força máxima)
  // OBS: Se o seu driver no ESP32 acionar com sinal ALTO, troque 255 por 0 aqui e no loop.
  analogWrite(motorEsqPin, 255); 
  analogWrite(motorDirPin, 255); 
}

void loop() {
  // 1. Lê a distância dos três sensores
  int distEsq = medirDistancia(trigPinEsq, echoPinEsq);
  int distFrente = medirDistancia(trigPinFrente, echoPinFrente);
  int distDir = medirDistancia(trigPinDir, echoPinDir);
  
  if (distEsq == 0) distEsq = 999;
  if (distFrente == 0) distFrente = 999;
  if (distDir == 0) distDir = 999;

  // --- IMPRIMINDO DADOS NO FORMATO JSON PARA O NEXT.JS ---
  // Exemplo de saída: {"E":15,"F":30,"D":8}
  Serial.print("{\"E\":");
  Serial.print(distEsq == 999 ? 30 : distEsq);
  Serial.print(",\"F\":");
  Serial.print(distFrente == 999 ? 30 : distFrente);
  Serial.print(",\"D\":");
  Serial.print(distDir == 999 ? 30 : distDir);
  Serial.println("}");

  // 2. Calcula a distância efetiva:
  // O sensor da esquerda atua no motor esquerdo;
  // O sensor da direita atua no motor direito;
  // O sensor da frente atua em AMBOS os motores ao mesmo tempo.
  int distEfetivaEsq = min(distEsq, distFrente);
  int distEfetivaDir = min(distDir, distFrente);

  // 3. CONTROLE DO MOTOR ESQUERDO
  if (distEfetivaEsq <= distanciaMaxima) {
    int pwmMotorEsq = map(distEfetivaEsq, distanciaMinima, distanciaMaxima, 0, 255);
    analogWrite(motorEsqPin, constrain(pwmMotorEsq, 0, 255));
  } else {
    analogWrite(motorEsqPin, 255); // Desliga o motor esquerdo
  }

  // 4. CONTROLE DO MOTOR DIREITO
  if (distEfetivaDir <= distanciaMaxima) {
    int pwmMotorDir = map(distEfetivaDir, distanciaMinima, distanciaMaxima, 0, 255);
    analogWrite(motorDirPin, constrain(pwmMotorDir, 0, 255));
  } else {
    analogWrite(motorDirPin, 255); // Desliga o motor direito
  }

  delay(30); 
}

// --- FUNÇÃO PARA MEDIR A DISTÂNCIA ---
int medirDistancia(int pinoTrig, int pinoEcho) {
  digitalWrite(pinoTrig, LOW);
  delayMicroseconds(2);
  
  digitalWrite(pinoTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinoTrig, LOW);
  
  long duracao = pulseIn(pinoEcho, HIGH, 20000); 
  
  if (duracao == 0) return 0; 
  
  int distanciaCalculada = duracao * 0.034 / 2;
  return distanciaCalculada;
}
