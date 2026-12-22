const int BAT_PIN = A0;

// Коэффициент для резистора 100 кОм (встроенный делитель 220к/100к + внешний 100к = 4.2)
// Если поставишь резистор 120 кОм — поменяй 4.20 на 4.40
const float CALIBRATION_FACTOR = 4.20;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n--- Тест заряда батареи 1S2P ---");
}

void loop() {
  // Делаем 10 замеров подряд и берем среднее, чтобы убрать скачки от Wi-Fi
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(BAT_PIN);
    delay(5);
  }
  float raw = sum / 10.0;

  // Переводим в реальные вольты
  float voltage = raw * (1.0 / 1023.0) * CALIBRATION_FACTOR;

  // Переводим вольты в проценты для Li-Ion (от 3.2 В до 4.2 В)
  int percent = map(voltage * 100, 320, 420, 0, 100);
  percent = constrain(percent, 0, 100); // обрезаем значения ниже 0% и выше 100%

  Serial.print("АЦП: ");
  Serial.print(raw, 0);
  Serial.print(" | Напряжение: ");
  Serial.print(voltage, 2);
  Serial.print(" В | Заряд: ");
  Serial.print(percent);
  Serial.println("%");

  delay(2000);
}
