#define BOTAO 12
#define LED_AZUL 4
bool ledLigado = false;
int estadoAnteriorBotao = LOW;

void setup() {
  Serial.begin(115200);
  pinMode(BOTAO, INPUT);
  pinMode(LED_AZUL, OUTPUT);
  digitalWrite(LED_AZUL, LOW);

}

void loop() {
  int estadoBotao = digitalRead(BOTAO);

  if (estadoAnteriorBotao == LOW && estadoBotao == HIGH){
  ledLigado = !ledLigado;
  digitalWrite(LED_AZUL, ledLigado);
  Serial.println(ledLigado ? "LIGADO" : "DESLIGADO");
  
  }
  estadoAnteriorBotao = estadoBotao;
  delay(10);
}
