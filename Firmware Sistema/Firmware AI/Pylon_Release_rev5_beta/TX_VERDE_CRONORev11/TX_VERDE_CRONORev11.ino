// ===== TX_VERDE_CRONORev11 - pacchetti con array dei tempi scritti direttamente sulla seriale E22 (nessuna String): evita il blocco per RAM al giro 8-9 della Rev10 =====
/*
   LoRa E22
   Write on serial to transfer a message to other device
   https://www.mischianti.org

   E22        ----- Arduino UNO
   M0         ----- GND
   M1         ----- GND
   TX         ----- PIN 2 (PullUP)
   RX         ----- PIN 3 (PullUP & Voltage divider)
   AUX        ----- Not connected
   VCC        ----- 3.3v/5v
   GND        ----- GND

*/
#include "U8x8lib.h"
#include "Arduino.h"
#include "LoRa_E22.h"
#include "lcdcases.h"
#include "timestructure.h"

U8X8_SH1106_128X64_NONAME_HW_I2C u8x8(/* reset=*/U8X8_PIN_NONE);
int pulsante = 9;
int buzzer = 5;
int pinbatt = A0;
int bootup = 1;
int dcase = 0;

SoftwareSerial e22ss(2, 3);  // Rev10: seriale E22 esplicita, per scrivere i pacchetti lunghi senza String
LoRa_E22 e22ttl(&e22ss);             // Arduino RX --> e22 TX - Arduino TX --> e22 RX
unsigned long previousMillis = 0;  // will store last time voltage was updated
unsigned long currentMillis = 0;
unsigned long CurrentPress = 0;
unsigned long Lastpress = 0;
int changeState = 0;

// tempi
int lapcounter = -1;
unsigned long tempo_base;
unsigned long tempo_totale;
long tempo_parziale[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  // 0..10 giri, 11 = totale
long* poiparz = &tempo_parziale[0];
float tempo_flt[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  // 0..10 giri, 11 = totale
int ultimo_tempo;
int ultimo_inviato = 0;
float* poitem = &tempo_flt[0];



// Inizio configurazione Telecomando
String Race = "3000";
String Show = "2000";
String End = "5000";
String Stop = "6000";
String Startup = "1000";
String State = Startup;          //Startup state
unsigned long interval = 300000;  // constants won't change:
unsigned long Delaypress = 2000;
unsigned long DelayStop = 30000;
String PressShow = "2520";
String PressTime = "4524";
String StartRace = "3523";
String end10lap = "5524";
String DoubleCut = "4025";
String StopTime = "6524";
const unsigned long RITARDO_FINALE = 3500;
bool finalePendente = false;
unsigned long tFinalePendente = 0;
int Key = 0;
int Add = 0;
int Chan = 35;
//Fine configurazione Telecomando

// Rev10: i pacchetti con l'array dei tempi vengono scritti direttamente sulla seriale dell'E22, un pezzo alla volta.
// Nessuna String e nessun buffer: con la libreria (String + copie) la RAM del Nano finiva al giro 8-9.
void txVirgolaTempo(float v) {
  char bu[10];
  dtostrf(v, 4, 3, bu);
  e22ss.write(',');
  e22ss.print(bu);
}

void txInizio() {  // intestazione del messaggio fisso E22: indirizzo alto, basso, canale
  e22ss.write((uint8_t)Key);
  e22ss.write((uint8_t)Add);
  e22ss.write((uint8_t)Chan);
}

void txFine() {  // come la libreria: attesa che il modulo trasmetta, poi pulizia buffer
  unsigned long t = millis();
  while (millis() - t < 120) {}
  while (e22ss.available()) e22ss.read();
}

void inviaGiro(int n) {  // PressTime,n,t_n,t_1..t_(n-1)
  txInizio();
  e22ss.print(PressTime);
  e22ss.write(',');
  e22ss.print(n);
  txVirgolaTempo(tempo_flt[n]);
  for (int i = 1; i < n; i++) txVirgolaTempo(tempo_flt[i]);
  txFine();
}

void inviaChiusura(const String &codice, int quanti) {  // codice,11,totale,t_1..t_quanti
  txInizio();
  e22ss.print(codice);
  e22ss.print(",11");
  txVirgolaTempo(tempo_flt[11]);
  for (int i = 1; i <= quanti; i++) txVirgolaTempo(tempo_flt[i]);
  txFine();
}

void setup() {
  pinMode(pulsante, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  pinMode(pinbatt, INPUT);
  Serial.begin(9600);
  delay(500);
  e22ttl.begin();  // Startup all pins and UART
  u8x8.begin();
  u8x8.setPowerSave(0);
  Serial.println("start");  //debug
  Serial.println(State);    //debug
  tone(buzzer, 1000, 200);
}

void loop() {

  currentMillis = millis();

  while (bootup < 2) {
    //previousMillis = currentMillis;
    Serial.println("Bootup Case");  //debug
    draw(0, u8x8);
    bootup++;
  }

  while (bootup >= 2) {
    float voltage = readvoltage(pinbatt);
    if (voltage < 3.2) {
      digitalWrite(buzzer, HIGH);
    }
    currentMillis = millis();



    if (((currentMillis - previousMillis) >= interval)  && (State == Startup || State == end10lap || State == Stop || State == DoubleCut ||  State == StopTime )) {
      previousMillis = currentMillis;
      Serial.println("Case0");  //debug
      draw(0, u8x8);
      changeState = 0;
    }
    if (changeState == 1 && State == Show) {  // Casistica per display, se siamo in Show, metti la schermata 1
      previousMillis = currentMillis; //debug 23-12-2022
      Serial.println("Case1");  //debug
      draw(1, u8x8);
      tempo_base = 0;
      tempo_totale = 0;
      memset(tempo_parziale, 0, sizeof(tempo_parziale));
      memset(tempo_flt, 0, sizeof(tempo_flt));
      tone(buzzer, 2000, 200);
      ultimo_tempo = 0;
      ultimo_inviato = 0;
      lapcounter = -1;
      changeState = 0;
    }
    if (changeState == 1 && State == StartRace ) {  // Casistica per display, se siamo in StartRace
      previousMillis = currentMillis; //debug 23-12-2022
      Serial.println("Case2.1");  //debug
      tempo_base = millis();
      lapcounter = lapcounter + 1;
      Catturatempo(poitem, poiparz, lapcounter, tempo_base);  //balza l'indice a 1Lastpress = millis()
      inviaGiro(lapcounter);
      tone(buzzer, 2000, 200);
      draw(3, u8x8);
      changeState = 0;
      tone(buzzer, 2000, 200);
      Lastpress = millis();
      Serial.println("Dentro lo Start RAce");
      Serial.println(Lastpress);
    }
    // NON SPOSTARE ASSOLUTAMENTE QUESTA PARTE ALTRIMENTI NON FUNZIONA NON SI SA PERCHé
    CurrentPress = millis();
    if ((CurrentPress - Lastpress) >= DelayStop && State == StartRace && lapcounter < 10 ) { //se sono passati DelayStop secondi è non ho avuto pressioni
      Serial.println("Differenza millis");  //debug
      Serial.println((CurrentPress - Lastpress));  //debug
      Lastpress = millis();
      previousMillis = currentMillis;
      float tot = CalcoloTempo(tempo_flt);
      tempo_flt[11] = tot;
      tempo_parziale[11] = (int)(tot * 100);  // per inserire il totale sulla stringa con virgole
      inviaChiusura(StopTime, lapcounter);
      draw(8, u8x8);
      tempo_base = 0;
      tempo_totale = 0;
      memset(tempo_parziale, 0, sizeof(tempo_parziale));
      memset(tempo_flt, 0, sizeof(tempo_flt));
      ultimo_tempo = 0;
      ultimo_inviato = 0;
      lapcounter = -1;
      changeState = 0;
      tone(buzzer, 2000, 200);
      lapcounter = -1;
      State = StopTime;

      Serial.println("fuori tempo max");  //debug

    }
    // FINE PARTE DA NON SPOSTARE
    if (changeState == 1 && State == Race) {  // Casistica per display, se siamo in Race, metti la schermata 2
      previousMillis = currentMillis; //debug 23-12-2022
      Serial.println("Case2");  //debug
      draw(2, u8x8);
      tempo_base = 0;
      tempo_totale = 0;
      memset(tempo_parziale, 0, sizeof(tempo_parziale));
      memset(tempo_flt, 0, sizeof(tempo_flt));
      tone(buzzer, 2000, 200);
      ultimo_tempo = 0;
      ultimo_inviato = 0;
      lapcounter = -1;
      changeState = 0;
    }


    if (changeState == 1 && State == Stop) {  // Casistica per display, se siamo in STOP
      previousMillis = currentMillis;
      draw(5, u8x8);
      tempo_base = 0;
      tempo_totale = 0;
      memset(tempo_parziale, 0, sizeof(tempo_parziale));
      memset(tempo_flt, 0, sizeof(tempo_flt));
      tone(buzzer, 2000, 200);
      ultimo_tempo = 0;
      ultimo_inviato = 0;
      lapcounter = -1;
      Serial.println("Case5");  //debug
      changeState = 0;
    }
    if (changeState == 1 && State == DoubleCut) {  // Casistica per display, se siamo in DOPPIO TAGLIO
      previousMillis = currentMillis;
      draw(7, u8x8);
      tone(buzzer, 2000, 200);
      lapcounter = -1;
      Serial.println("Case7");  //debug
      changeState = 0;
    }

    if (e22ttl.available() > 1) {                      //se il lora riceve qualcosa
      Serial.println("ricevo qualcosa");               //debug
      ResponseContainer rc = e22ttl.receiveMessage();  // Receive message
      finalePendente = false;
      State = rc.data;                                 //Assign incoming data on TxData variable
      Serial.println("Nuovo stato");                   //debug
      Serial.println(State);                           //debug
      changeState = 1;                                 //attivo il flag di cambiostato per i display
      Serial.println("flag");       //debug
      Serial.println(changeState);  //debug
    }
    CurrentPress = millis();
    if (digitalRead(pulsante) == LOW && (CurrentPress - Lastpress) >= Delaypress && State == Show) {  //se il pulsante è premuto, sono in show e la sicurezza sulle pressioni ripetute è passata
      Lastpress = millis();                                                                           //memorizzo l'ultima pressione
      Serial.println("ricevopressione");
      ResponseStatus rs = e22ttl.sendFixedMessage(Key, Add, Chan, PressShow);  // invio il codice di show
      tone(buzzer, 2000, 200);
    }
    CurrentPress = millis();
    if (digitalRead(pulsante) == LOW && (CurrentPress - Lastpress) >= Delaypress && State == StartRace && lapcounter < 10) {  //se il pulsante del semaforo è premuto, sono in race e la sicurezza sulle pressioni ripetute è passata
      Lastpress = millis();
      lapcounter = lapcounter + 1;
      Catturatempo(poitem, poiparz, lapcounter, tempo_base);  //balza l'indice a 1Lastpress = millis()
      Lastpress = millis();
      draw(3, u8x8);
      inviaGiro(lapcounter);
      tone(buzzer, 2000, 200);
      Serial.println("invio");  //debug
    }
    CurrentPress = millis();

    if (lapcounter == 10) {  //se il pulsante del semaforo è premuto, sono in race e la sicurezza sulle pressioni ripetute è passata
      float tot = CalcoloTempo(tempo_flt);
      tempo_flt[11] = tot;
      tempo_parziale[11] = (int)(tot * 100);  // per inserire il totale sulla stringa con virgole
      finalePendente = true;
      tFinalePendente = millis();
      State = end10lap;
      draw(4, u8x8);
      lapcounter = -1;
      previousMillis = millis();
    }
    if (finalePendente && millis() - tFinalePendente >= RITARDO_FINALE) {
      finalePendente = false;
      inviaChiusura(end10lap, 10);
    }
  }
}
