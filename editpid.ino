// Autor: Christian, GRIF-PEP


#include "BluetoothSerial.h"

// Configuração do Bluetooth da esp32
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED) 
#error Bluetooth is not enabled! Please run make menuconfig to and enable it 
#endif

BluetoothSerial SerialBT;

// Variáveis do PID
float Kp = 1.0;
float Ki = 0.0;
float Kd = 0.0;

String Entrada = ""; // String que e montada ao decorrer do codigo para auterar PID e dps de ela ser usada ela e limpada.

bool RoboLigado = false; // O robô ja começa parado

void setup() {
  Serial.begin(115200);
  SerialBT.begin("Nome do Robo");
  Serial.println("Bluetooth LIGADO!");
}

void loop() {
  EditPID(); // Função para editar PID de maneira resumida "facil"

  // --> Start / Stop
  if(RoboLigado == true){
    // Logica do segue linha!
  }
  if(RoboLigado == false){
    // travar motores ou mandar um vazio
    // tlvz de para colocar um while vazio que leia EditPID(), mas so dps para ver isso.
  }
}



// Essas Funções e para deixar a parte interna do código pequeno
// --> A esp32 faz a leitura que o app envia.
// --> Função para editar PID
void EditPID() {
  if (SerialBT.available()) {
    char c = SerialBT.read();

    if (c == '\n') {
      processMessage(Entrada); // Faz a leitura do Bluetooth 
      Entrada = "";
    } else {
      Entrada += c;
      }
    }
  // Esse bloco pega os bits do SerialBT.available() e monta uma string que definimos como Entrada.
}
void processMessage(String valor) { // valor e um parametro, no caso ela vai receber Entrada ja completa como string.

  Serial.print("Recebido: ");
  Serial.println(valor);

  // Start Stop
  if(valor == "S"){
    RoboLigado = true;
    Serial.println("Robo Ligado!!");
    return; // Volta ao Loop principal 
  }
  if(valor == "s"){
    RoboLigado = false;
    Serial.println("Robo Desligado!!");
    return; // Volta ao Loop principal
  }

  if (valor.startsWith("KP=")) {
    Kp = valor.substring(3).toFloat(); // aqui ele atribui o valor convertido em float na varival kp
    Serial.print("Novo Kp: ");
    Serial.println(Kp);
  }

  if (valor.startsWith("KI=")) {
    Ki = valor.substring(3).toFloat(); // aqui ele atribui o valor convertido em float na varival ki
    Serial.print("Novo Ki: ");
    Serial.println(Ki);
  }

  if (valor.startsWith("KD=")) {
    Kd = valor.substring(3).toFloat(); // aqui ele atribui o valor convertido em float na varival kd
    Serial.print("Novo Kd: ");
    Serial.println(Kd);
  }
}
