#include <Arduino.h>

// Pinos
#define ANALOG_INPUT_PIN 34   // Pino de entrada analógica
#define DAC_OUTPUT_PIN 25     // Pino de saída DAC0

SemaphoreHandle_t xMutex;

void TaskReadAnalog(void *pvParameters) {
  while (true) {
    int analogVal = analogRead(ANALOG_INPUT_PIN);  // Leitura do pino analógico
    int dacValue = map(analogVal, 0, 4095, 0, 255);  // Mapeamento para o valor de 0 a 255

    xSemaphoreTake(xMutex, portMAX_DELAY);
    dacWrite(DAC_OUTPUT_PIN, dacValue);  // Envia o valor para o DAC
    xSemaphoreGive(xMutex);

    Serial.print("Valor Analógico: ");
    Serial.print(analogVal);
    Serial.print(" | Valor DAC: ");
    Serial.println(dacValue);

    vTaskDelay(pdMS_TO_TICKS(100));  // Delay de leitura
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(DAC_OUTPUT_PIN, OUTPUT);

  xMutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(TaskReadAnalog, "Leitura ADC", 2048, NULL, 1, NULL, 1);
}

void loop() {
}
