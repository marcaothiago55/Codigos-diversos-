#include <Wire.h> 
#include <Adafruit_GFX.h> 
#include <Adafruit_SSD1306.h> 
#include <Fonts/FreeSerif9pt7b.h> 

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); 

int joyX = A0; // Pino do eixo X do joystick
int joyY = A1; // Pino do eixo Y do joystick

int score = 0; 
int velocity, initialVelocity = 4, position = 110, obstacleHeight; 
int screens = 0; 
bool up = true; 
int record = 0; 
bool gameStarted = false;

void setup() {
  pinMode(5, INPUT_PULLUP); // Configura o pino do botão C como entrada com pull-up interno
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C); 
  if (random(300) > 150)
    obstacleHeight = 20;
  else
    obstacleHeight = 45;
  velocity = initialVelocity;
}

void loop() {
  if (screens == 1 && gameStarted)
    gameScreen();
  else if (screens == 2)
    gameOverScreen(); 
  else if (screens == 0)
    initialScreen();
}

void gameScreen() {
  if (analogRead(joyY) > 1000) { // Verifica se o joystick está para cima
    up = true;
    tone(2, 1000, 10);
  }
  else if (analogRead(joyY) < 200) { // Verifica se o joystick está para baixo
    up = false;
    tone(2, 1000, 10);
  }
  
  display.setFont(&FreeSerif9pt7b);
  display.clearDisplay();
  display.setTextSize(1);             
  display.setTextColor(WHITE);        
  display.setCursor(0, 13);             
  display.print("Pontuacao: ");
  display.println(score);
  
  if (up)
    display.fillRect(0, 20, 15, 20, 30);
  else
    display.fillRect(0, 45, 15, 20, 30);

  display.fillRect(position, obstacleHeight, 15, 20, 30);
  position = position - velocity;

  display.display();
  delay(20);  

  if ((up && position <= 17 && obstacleHeight == 20) || (!up && position <= 17 && obstacleHeight == 45)) {
    screens = 2;
    tone(2, 2000, 1000);
    delay(2000);  
  }

  if (position <= -1) {
    position = 110;
    score++;
    if (random(300) > 150)
      obstacleHeight = 20;
    else
      obstacleHeight = 45;
  }

  if (score == 1)
    velocity = 5;
  else if (score == 2)
    velocity = 6;
  else if (score == 3)
    velocity = 7;
  else if (score == 5)
    velocity = 7;
  else if (score == 8)
    velocity = 8;
  else if (score == 12)
    velocity = 9;
  else if (score == 15)
    velocity == 10;  
  else if (score == 21)
    velocity = 11;
  else if (score == 30)
    velocity = 12;
  else if (score == 35)
    velocity = 13;
  else if (score == 40)
    velocity = 14;
  else if (score == 45)
    velocity = 15;
  else if (score == 50)
    velocity = 16;
}

void gameOverScreen() {
  display.setFont(&FreeSerif9pt7b);
  display.clearDisplay();
  display.setTextSize(1);             
  display.setTextColor(WHITE);        
  display.setCursor(0, 13);             
  display.print("Pontuacao: ");
  display.println(score);
  display.setCursor(0, 34);  
  display.print("Morreste! ");
  display.display();
  delay(4000);
  if (score > record) {
    record = score; // Atualiza o recorde
    // Mostra o novo recorde na tela
    display.setCursor(0, 55);
    display.print("Novo Recorde!");
    display.display();
    delay(2000);
  }
  screens = 0;  
  position = 110;
  velocity = initialVelocity;
  score = 0;
  gameStarted = false; // Reinicia o estado do jogo
}

void initialScreen() {
  if (!gameStarted) {
    display.setFont(&FreeSerif9pt7b);
    display.clearDisplay();
    display.setTextSize(1);             
    display.setTextColor(WHITE);        
    display.setCursor(10, 20);             
    display.print("PROFESSOR");
    display.setCursor(10, 40);
    display.print("THIAGO");
    display.display();
    delay(5000); // Espera 5 segundos para a mensagem ser exibida
    gameStarted = true; // Marca o jogo como iniciado
  }

  display.clearDisplay();
  display.setCursor(0, 13);             
  display.print("Recorde: ");
  display.println(record);  
  display.setCursor(0, 34);  
  display.print("Teste de Reflexo");
  display.setCursor(0, 55);
  display.print(">Jogar");
  display.display();
  delay(20);

  // Alteração para verificar pressionamento do botão C
  if (digitalRead(5) == LOW) { // Botão C conectado ao pino 5
    screens = 1;
    tone(2, 400, 200);
    tone(2, 200, 200);
    tone(2, 100, 200);
    delay(700);
  }
}
