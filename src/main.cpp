#include <Arduino.h>

// Pinos
#define ANALOG_INPUT_PIN 34   // Pino de entrada analógica
#define DAC_OUTPUT_PIN 25     // Pino de saída DAC0
#define LED_PWM_PIN 19        // Pino de controle do LED via PWM

// Variáveis
int pwmValue = 0;
SemaphoreHandle_t xMutex;

void TaskReadAnalog(void *pvParameters) {
  while (true) {
    int analogVal = analogRead(ANALOG_INPUT_PIN);  // Leitura do pino analógico
    int dacValue = map(analogVal, 0, 4095, 0, 255);  // Mapeamento para o valor de 0 a 255

    // Atualiza o valor do PWM
    xSemaphoreTake(xMutex, portMAX_DELAY);
    pwmValue = dacValue;
    xSemaphoreGive(xMutex);

    // Envia o valor para o DAC
    dacWrite(DAC_OUTPUT_PIN, dacValue);

    // Imprime os valores na serial
    Serial.print("Valor Analógico: ");
    Serial.print(analogVal);
    Serial.print(" | Valor DAC: ");
    Serial.print(dacValue);
    Serial.print(" | Valor PWM: ");
    Serial.println(pwmValue);

    vTaskDelay(pdMS_TO_TICKS(100));  // Delay de leitura
  }
}

void TaskControlLED(void *pvParameters) {
  while (true) {
    int localPWM = 0;

    // Protege o valor de pwmValue
    xSemaphoreTake(xMutex, portMAX_DELAY);
    localPWM = pwmValue;
    xSemaphoreGive(xMutex);

    // Atualiza o valor do PWM no LED
    analogWrite(LED_PWM_PIN, localPWM);

    vTaskDelay(pdMS_TO_TICKS(50));  // Delay para o controle do LED
  }
}

void setup() {
  Serial.begin(115200);

  // Inicializa os pinos
  pinMode(LED_PWM_PIN, OUTPUT);
  pinMode(DAC_OUTPUT_PIN, OUTPUT);

  // Criação do mutex
  xMutex = xSemaphoreCreateMutex();

  // Criação das tarefas FreeRTOS
  xTaskCreatePinnedToCore(TaskReadAnalog, "Leitura ADC", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(TaskControlLED, "Controle LED", 2048, NULL, 1, NULL, 1);
}

void loop() {
  // O loop permanece vazio, pois a lógica é gerida pelas tarefas
}
