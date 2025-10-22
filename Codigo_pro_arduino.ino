#include <NeoSWSerial.h> 
#include <Servo.h>

NeoSWSerial espSerial(2, 3);

Servo meuServo;
int pinoServo = 6; 
int posicaoServo = 180; 

void setup() {
  Serial.begin(9600); 
  meuServo.attach(pinoServo);
  meuServo.write(posicaoServo);
  espSerial.begin(9600);
}

void loop() {
  if (espSerial.available() > 0) {
    char comando = espSerial.read();

    if (comando == 'M') {
      Serial.println("Comando 'M' recebido! Movendo o servo.");
      
      if (posicaoServo == 180) {
        posicaoServo = 90;
      } else {
        posicaoServo = 180;
      }
      meuServo.write(posicaoServo);
    }
  }
}