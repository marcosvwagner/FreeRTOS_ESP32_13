#include <Arduino.h>

// Pinos
#define ANALOG_INPUT_PIN 34
#define LED_PWM_PIN 5

// Variável global de PWM
int pwmValue = 0;
SemaphoreHandle_t xMutex;

void TaskReadAnalog(void *pvParameters) {
  while (true) {
    int analogVal = analogRead(ANALOG_INPUT_PIN);  // 0 a 4095
    int pwm = map(analogVal, 0, 4095, 0, 255);      // 0 a 255

    xSemaphoreTake(xMutex, portMAX_DELAY);
    pwmValue = pwm;
    xSemaphoreGive(xMutex);

    vTaskDelay(pdMS_TO_TICKS(100));  // Delay de leitura
  }
}

void TaskControlLED(void *pvParameters) {
  while (true) {
    int localPWM = 0;

    xSemaphoreTake(xMutex, portMAX_DELAY);
    localPWM = pwmValue;
    xSemaphoreGive(xMutex);

    analogWrite(LED_PWM_PIN, localPWM);  // Simples PWM
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void setup() {
  Serial.begin(115200);

  // Inicialização do pino
  pinMode(LED_PWM_PIN, OUTPUT);

  // Criação do mutex
  xMutex = xSemaphoreCreateMutex();

  // Tarefas FreeRTOS
  xTaskCreatePinnedToCore(TaskReadAnalog, "Leitura", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(TaskControlLED, "Controle", 2048, NULL, 1, NULL, 1);
}

void loop() {
  // Loop vazio, tudo nas tarefas
}