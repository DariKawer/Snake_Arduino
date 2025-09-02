#include "LedControl.h"

LedControl lc = LedControl(12, 11, 10, 4);

const int BTN_pin = 8;

int X_pin = A0; 
int Y_pin = A1; 

int x = 0;
int y = 0;

int BUZZER_pin = 13;

String direction;

int snakeX[36];
int snakeY[36];

int speed = 100

int snakeSize;

int foodX;
int foodY;

boolean inGame = false;

void setup() {
  lc.shutdown(0, false);
  lc.setIntensity(0, 8);
  lc.clearDisplay(0);
  Serial.begin(9600);

  pinMode(BTN_pin, INPUT);
  digitalWrite(BTN_pin, HIGH);

  newGame();
}


void loop() {
  if (inGame) {
    lc.clearDisplay(0);

    x = analogRead(X_pin);
    y = analogRead(Y_pin);

    if (y > 900 && direction != "down") {
      direction = "up";
    }
    if (y < 500 && direction != "up") {
      direction = "down";
    }
    if (x > 900 && direction != "left") {
      direction = "right";
    }
    if (x < 500 && direction != "right") {
      direction = "left";
    }

    move(direction);

    checkFood();
    checkCollision();

    drawSnake();
    drawFood();

    delay(speed);
  }
}


void move(String dir) {
  for (int i = snakeSize - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  if (dir == "up") {
    if (snakeY[0] == 0) {
      snakeY[0] = 7;
    } else {
      snakeY[0]--;
    }
  } else if (dir == "down") {
    if (snakeY[0] == 7) {
      snakeY[0] = 0;
    } else {
      snakeY[0]++;
    }
  } else if (dir == "left") {
    if (snakeX[0] == 0) {
      snakeX[0] = 7;
    } else {
      snakeX[0]--;
    }
  } else if (dir == "right") {
    if (snakeX[0] == 7) {
      snakeX[0] = 0;
    } else {
      snakeX[0]++;
    }
  }
}

void drawSnake() {
  for (int i = 0; i < snakeSize; i++) {
    lc.setLed(0, snakeY[i], snakeX[i], true);
  }
}

void drawFood() {
  lc.setLed(0, foodY, foodX, true);
  delay(50);
  lc.setLed(0, foodY, foodX, false);
}

void newFood() {
  int newFoodX = random(0, 8);
  int newFoodY = random(0, 8);
  while (isSnake(newFoodX, newFoodY)) {
    newFoodX = random(0, 8);
    newFoodY = random(0, 8);
  }
  foodX = newFoodX;
  foodY = newFoodY;
}

void checkFood() {
  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    snakeSize++;
    newFood();
    tone(BUZZER_pin, 1000, 100);
  }
}

void checkCollision() {
  for (int i = 1; i < snakeSize - 1; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
      gameOver();
    }
  }
}

boolean isSnake(int x, int y) {
  for (int i = 0; i < snakeSize - 1; i++) {
    if ((x == snakeX[i]) && (y == snakeY[i])) {
      return true;
    }
  }
  return false;
}

void newGame() {
  for (int i = 0; i < 36; i++) {
    snakeX[i] = -1;
    snakeY[i] = -1;
  }

  snakeX[0] = 4;
  snakeY[0] = 8;
  direction = "up";
  snakeSize = 1;
  newFood();
  inGame = true;
}

void gameOver() {
  inGame = false;
  for (int x = 0; x < 8; x++) {
    for (int y = 0; y < 8; y++) {
      lc.setLed(0, y, x, true);
      delay(20);
      lc.setLed(0, y, x, false);
    }
  }
  bool switchButton = true;
  while(switchButton)
  {
    if(digitalRead(BTN_pin)==0)
    {
      switchButton = false;
    }
  }
  newGame();
}