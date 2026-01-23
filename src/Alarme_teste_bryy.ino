#define BOTAO 12
#define LED_AZUL 4
#define LED_VERMELHO 0
#define LED_VERDE 2
#define BOTAOD 14
#define PIR 13
#define BUZZER 16

bool alarmeDisparado = false;
bool desativado = false;

int botaoest = LOW;

void setup() {
  Serial.begin(115200);

  pinMode(BOTAO, INPUT);
  pinMode(BOTAOD, INPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  digitalWrite(LED_AZUL, LOW); // COMEÇA DESLIGADO
  digitalWrite(LED_VERMELHO, LOW); // COMEÇA DESLIGADO
  digitalWrite(LED_VERDE, LOW); // COMEÇA DESLIGADO
  pinMode(PIR, INPUT);
  pinMode(BUZZER, INPUT);
  digitalWrite(BUZZER, LOW); // COMEÇA DESLIGADO


  Serial.println("Sistema de Alarme com Reset por Botao - Iniciado");
  Serial.println("Aguarde a estabilização do sensor PIR...");
  delay(5000);
  Serial.println("Sistema Pronto para Uso.");
  delay(500);
  ledVerde();
  Serial.println("ALARME: DESLIGADO");
}

void loop() {

 int estadoBotaod = digitalRead(BOTAOD);

  if (botaoest == LOW && estadoBotaod == HIGH){
  desativado = !desativado;
  digitalWrite(desativado, HIGH);
  Serial.println(desativado ? "ALARME: LIGADO" : "ALARME: DESLIGADO");
    if (desativado == HIGH){
    ledVermelho();
    }
     else {
    ledVerde();
    }
  
  }
  botaoest = estadoBotaod;
  delay(10);

  // Se o alarme não estiver disparado, verifica se há movimento
  if(!alarmeDisparado && desativado == HIGH) {
    int estadoPir = digitalRead(PIR);
    if(estadoPir == HIGH) { // tendo movimento
      Serial.println("ALERTA: Movimento Detectado!");
      alarmeDisparado = true;
    }
  }

  // Se o alarme estiver disparado, fica piscando e verifica botão de reset
  if(alarmeDisparado && desativado == HIGH) {
    // 1. Ação do alarme: Piscar o LED
    piscaLed();
    digitalWrite(BUZZER, HIGH);

    // 2. Verifica o botão 
    int estadoBotao = digitalRead(BOTAO);
    if(estadoBotao == HIGH) {
      Serial.println("Alarme interrompido pelo usuário");
      alarmeDisparado = false;
      digitalWrite(LED_AZUL, LOW);
      delay(1000);
    }
  }

  delay(10); 
}

void piscaLed() {
  digitalWrite(LED_AZUL, HIGH);
  delay(150);
  digitalWrite(LED_AZUL, LOW);
  delay(150);
}

void ledVerde() {
    digitalWrite(LED_VERMELHO, LOW);

    digitalWrite(LED_VERDE, HIGH);
    delay(300);
    digitalWrite(LED_VERDE, LOW);
    delay(200);
    digitalWrite(LED_VERDE, HIGH);
    delay(300);
    digitalWrite(LED_VERDE, LOW);
    delay(200);
    digitalWrite(LED_VERDE, HIGH);
    delay(300);
    digitalWrite(LED_VERDE, LOW);
    delay(200);
    digitalWrite(LED_VERDE, HIGH);
      
    delay(500);
}

void ledVermelho() {
    digitalWrite(LED_VERDE, LOW);

    digitalWrite(LED_VERMELHO, HIGH);
    delay(300);
    digitalWrite(LED_VERMELHO, LOW);
    delay(200);
    digitalWrite(LED_VERMELHO, HIGH);
    delay(300);
    digitalWrite(LED_VERMELHO, LOW);
    delay(200);
    digitalWrite(LED_VERMELHO, HIGH);
    delay(300);
    digitalWrite(LED_VERMELHO, LOW);
    delay(200);
    digitalWrite(LED_VERMELHO, HIGH);
     
    delay(500);
}
