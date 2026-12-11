const int pinoRele = 7; // Conectado ao resistor de 220kΩ -> Gate do IRF640N

void setup() {
  pinMode(pinoRele, OUTPUT);
  digitalWrite(pinoRele, LOW); // Garante que o relé comece desligado
  Serial.begin(9600);
  Serial.println("Teste do rele iniciado...");
}

void loop() {
  Serial.println("Rele LIGADO");
  digitalWrite(pinoRele, HIGH);
  delay(2000); // Espera 2 segundos

  Serial.println("Rele DESLIGADO");
  digitalWrite(pinoRele, LOW);
  delay(2000); // Espera 2 segundos
}
