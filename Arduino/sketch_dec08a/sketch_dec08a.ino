#define PIN_SENSOR A0
#define PIN_BOMBA  8  // Conforme o seu esquema ligado ao MOSFET/Transistor

float umidadeMinima = 30.0; // Valor inicial padrão (será atualizado pelo Qt se configurado)

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BOMBA, OUTPUT);
  digitalWrite(PIN_BOMBA, LOW); // Garante a bomba desligada ao iniciar
}

void loop() {
  // 1. Leitura do Sensor de Umidade do Solo na porta A0
  int valorLeitura = analogRead(PIN_SENSOR);
  
  // Mapeia o valor analógico para uma porcentagem de 0 a 100% (ajuste conforme a calibração do seu sensor)
  float umidadeAtual = map(valorLeitura, 1023, 0, 0, 100); 

  // 2. Verifica se há comandos chegando do Qt via Serial
  if (Serial.available() > 0) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();

    // Se o Qt enviou o novo valor mínimo (Ex: "MIN:45.0")
    if (comando.startsWith("MIN:")) {
      umidadeMinima = comando.substring(4).toFloat();
    }
    // Se o usuário clicou para irrigar manualmente na interface do Qt
    else if (comando == "IRRIGAR_AGORA") {
      acionarIrrigacao();
    }
  }

  // 3. Automação baseada na umidade mínima definida pelo minUmid no Qt
  if (umidadeAtual < umidadeMinima) {
    acionarIrrigacao();
  }

  // 4. Envia os dados continuamente para o Qt no formato esperado pelo IrrigacaoMenager (Ex: "42.5,12/10/2026 21:30:00")
  Serial.print(umidadeAtual);
  Serial.print(",");
  Serial.println("12/10/2026 21:30:00"); // Substitua ou envie o carimbo de data/hora adequado

  delay(2000); // Envia a cada 2 segundos
}

void acionarIrrigacao() {
  digitalWrite(PIN_BOMBA, HIGH); // Aciona o Pin 8 (liga o MOSFET e a bomba)
  delay(5000);                   // Mantém ligada por 5 segundos (ajuste o tempo se necessário)
  digitalWrite(PIN_BOMBA, LOW);  // Desliga a bomba
}
