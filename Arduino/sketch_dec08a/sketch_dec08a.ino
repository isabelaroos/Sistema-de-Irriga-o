#define PIN_SENSOR A0
#define PIN_BOMBA  8  // Conforme o seu esquema ligado ao MOSFET/Transistor

float umidadeMinima = 30.0; // Valor inicial padrão (será atualizado pelo Qt se configurado)

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BOMBA, OUTPUT);
  digitalWrite(PIN_BOMBA, LOW); // Garante a bomba desligada ao iniciar
}

void loop() {

  int valorLeitura = analogRead(PIN_SENSOR);
  
  float umidadeAtual = map(valorLeitura, 1023, 0, 0, 100); 

  if (Serial.available() > 0) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();

    if (comando.startsWith("MIN:")) {
      umidadeMinima = comando.substring(4).toFloat();
    }
    else if (comando == "IRRIGAR_AGORA") {
      acionarIrrigacao();
    }
  }

  if (umidadeAtual < umidadeMinima) {
    acionarIrrigacao();
  }

  Serial.print(umidadeAtual);
  Serial.print(",");
  Serial.println("12/10/2026 21:30:00"); // Substitua ou envie o carimbo de data/hora adequado

  delay(2000); // Envia a cada 2 segundos
}

void acionarIrrigacao() {
  digitalWrite(PIN_BOMBA, HIGH); // Aciona o Pin 8 (liga o MOSFET e a bomba)
  delay(5000);                   
  digitalWrite(PIN_BOMBA, LOW);  // Desliga a bomba
}
