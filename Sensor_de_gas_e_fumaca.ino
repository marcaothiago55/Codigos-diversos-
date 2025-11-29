#define BUZZER_PIN 11 // Define o pino do buzzer
#define SENSOR_DIGITAL_PIN 4 // Define o pino digital do sensor

#define LED_PIN_1 7 // Define o pino do LED 1
#define LED_PIN_2 2 // Define o pino do LED 2
#define LED_PIN_3 3 // Define o pino do LED 3
#define LED_PIN_5 5 // Define o pino do LED 5
#define LED_PIN_6 6 // Define o pino do LED 6

void setup() {
  pinMode(BUZZER_PIN, OUTPUT); // Configura o pino do buzzer como saída
  pinMode(SENSOR_DIGITAL_PIN, INPUT); // Configura o pino digital do sensor como entrada
  pinMode(LED_PIN_1, OUTPUT); // Configura o pino do LED 1 como saída
  pinMode(LED_PIN_2, OUTPUT); // Configura o pino do LED 2 como saída
  pinMode(LED_PIN_3, OUTPUT); // Configura o pino do LED 3 como saída
  pinMode(LED_PIN_5, OUTPUT); // Configura o pino do LED 5 como saída
  pinMode(LED_PIN_6, OUTPUT); // Configura o pino do LED 6 como saída
  Serial.begin(9600); // Inicializa a comunicação serial para debug
}

void loop() {
  // Lê o estado digital do sensor
  int sensorDigitalState = digitalRead(SENSOR_DIGITAL_PIN);
  
  // Verifica se o gás não é detectado
  if (sensorDigitalState == LOW) {
    Serial.println("Nenhum gás detectado");
    // Toca a campainha
    tone(BUZZER_PIN, 1000); // 1000 Hz
    // Desliga todos os LEDs
    digitalWrite(LED_PIN_1, LOW);
    digitalWrite(LED_PIN_2, LOW);
    digitalWrite(LED_PIN_3, LOW);
    digitalWrite(LED_PIN_5, LOW);
    digitalWrite(LED_PIN_6, LOW);
    // Acende LEDs em sequência, exceto o LED 1
    for (int i = 2; i <= 6; i++) {
      digitalWrite(i, HIGH);
      delay(250);
    }
    delay(1000); // Mantém a campainha tocando por 1 segundo
    // Pára o som
    noTone(BUZZER_PIN);
    // Apaga LEDs na sequência inversa
    for (int i = 6; i >= 2; i--) {
      digitalWrite(i, LOW);
      delay(250);
    }
    // Liga o LED 1 novamente
    digitalWrite(LED_PIN_1, HIGH);
  } else {
    Serial.println("Gás detectado!");
    // Pára o som se estiver tocando
    noTone(BUZZER_PIN);
  }
  
  delay(1000); // Espera 1 segundo antes de verificar novamente
}
