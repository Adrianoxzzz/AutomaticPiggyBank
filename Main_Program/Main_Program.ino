//Libraries
#include <LiquidCrystal.h>
#include <EEPROM.h>
#include <Servo.h>
#include <IRremote.hpp>

//Definitions

#define IR_RECEIVE_PIN 7
#define POWER 69
#define PLAY 64
#define VolUp 70
#define VolDown 21
#define Stop 71
#define DER 68
#define IZQ 67
#define UP 9
#define DOWN 7
#define EQ 25
#define REPT 13
#define Num0 22
#define Num1 12
#define Num2 24
#define Num3 94
#define Num4 8
#define Num5 28
#define Num6 90
#define Num7 66
#define Num8 82
#define Num9 74


struct Ahorro {
  int actualAhorro;
  char actualfecha[6];
};
// Inicializar el arreglo de frases
const char* frases[] = {
  "Sigue adelante.", "Cree en ti.", "Tu puedes.", "Se valiente.",
  "Nunca te rindas.", "Vive el hoy.", "Se positivo.", "La vida es bella.",
  "El cielo es el limite.", "Sonrie siempre.", "Ama la vida.", "Se tu mismo.",
  "La fe mueve montanas.", "Se feliz.", "Los suenos se cumplen.", "Hazlo ahora.",
  "Eres fuerte.", "La vida es corta.", "Todo es posible.", "Cree y lograras.",
  "Persigue tus suenos.", "Se amable.", "La vida es un regalo.", "Tienes el poder.",
  "Atrevete a sonar.", "Eres especial.", "Confia en el proceso.", "La vida es cambio.",
  "Vive con pasion.", "Cree en tu magia.", "La actitud es todo.", "Vive tu mejor vida.",
  "Eres increible.", "La vida es una aventura.", "Haz que cuente.", "La vida es una fiesta.",
  "Eres un campeon.", "La vida es maravillosa.", "Cree en lo imposible.", "Vence tus miedos.",
  "La vida es un viaje.", "Vive con proposito.", "Eres unico.", "La vida es un milagro.",
  "Cree en el amor.", "Hazlo con amor.", "Eres capaz.", "La vida es una oportunidad.",
  "Se resiliente.", "Vive con gratitud.", "Eres un guerrero.", "La vida es hermosa.",
  "Cree en el destino.", "Hazlo con alegria.", "Eres brillante.", "La vida es un desafio.",
  "Vive sin miedo.", "Cree en la suerte.", "Hazlo con fe.", "Eres grandioso.",
  "La vida es corta, sonrie.", "Se agradecido.", "La vida es una leccion.", "Cree en ti mismo.",
  "Hazlo con pasion.", "Eres digno.", "La vida es un misterio.", "Vive con esperanza.",
  "Eres valioso.", "La vida es un regalo.", "Cree en tu potencial.", "Hazlo con determinacion.",
  "Eres asombroso.", "La vida es increible.", "Vive con amor.", "Eres imparable.",
  "La vida es un tesoro.", "Cree en tus habilidades.", "Hazlo con confianza.", "Eres fabuloso.",
  "La vida es para disfrutar.", "Vive con intensidad.", "Eres maravilloso.", "La vida es impresionante.",
  "Cree en las oportunidades.", "Hazlo con entusiasmo.", "Eres un ganador.", "La vida es inspiradora.",
  "Vive con libertad.", "Eres extraordinario.", "La vida es un sueno.", "Cree en el cambio.",
  "Hazlo con energia.", "Eres formidable.", "La vida es una cancion.", "Vive con pasion.",
  "Eres un heroe.", "La vida es magica.", "Cree en el futuro.", "Hazlo con valentia."
};
int Ahorros[] = {
    110, 110, 100, 100, 100, 100, 100, 100, 90, 90,
    90, 90, 90, 90, 80, 80, 80, 80, 80, 80,
    80, 80, 70, 70, 70, 70, 70, 70, 70, 70,
    70, 70, 70, 70, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 70, 70, 70, 70,
    70, 70, 70, 70, 70, 70, 70, 70, 80, 80,
    80, 80, 80, 80, 80, 80, 90, 90, 90, 90,
    90, 90, 100, 100, 100, 100, 100, 100, 110, 110,
    110, 110, 110, 120, 120, 120, 120, 120, 130, 130,
    130, 130, 140, 140, 140, 140, 150, 150, 150, 160,
    160, 160, 160, 170, 170, 170, 180, 180, 180, 180,
    190, 190, 190, 200, 200, 200, 210, 210, 210, 220,
    220, 230, 230, 230, 240, 240, 240, 250, 250, 260,
    260, 260, 270, 270, 280, 280, 280, 290, 290, 300,
    300, 310, 310, 320, 320, 320, 330, 330, 340, 340,
    350, 350, 360, 360, 370, 370, 380, 380, 390, 390,
    400, 400, 410, 410, 420, 420, 430, 440, 440, 450,
    450, 460, 460, 470, 470, 480, 490, 490, 500, 500,
    510, 520, 520, 530, 530, 540, 550, 550, 560, 570,
    570, 580, 580, 590, 600, 600, 610, 620, 620, 630,
    640, 640, 650, 660, 670, 670, 680, 690, 690, 700,
    710, 720, 720, 730, 740, 740, 750, 760, 770, 770,
    780, 790, 800, 800, 810, 820, 830, 840, 840, 850,
    860, 870, 880, 880, 890, 900, 910, 920, 930, 930,
    940, 950, 960, 970, 980, 980, 990, 1000, 1010, 1020,
    1030, 1040, 1050, 1050, 1060, 1070, 1080, 1090, 1100, 1110,
    1120, 1130, 1140, 1150, 1160, 1160, 1170, 1180, 1190, 1200,
    1210, 1220, 1230, 1240, 1250, 1260, 1270, 1280, 1290, 1300,
    1310, 1320, 1330, 1340, 1350, 1360, 1370, 1380, 1390, 1400,
    1410, 1420, 1430, 1440, 1450, 1460, 1480, 1490, 1500, 1510,
    1520, 1530, 1540, 1550, 1560, 1570, 1580, 1590, 1610, 1620,
    1630, 1640, 1650, 1660, 1670, 1680, 1700, 1710, 1720, 1730,
    1740, 1750, 1770, 1780, 1790, 1800, 1810, 1820, 1840, 1850,
    1860, 1870, 1880, 1900, 1910, 1920, 1930, 1940, 1960, 1970,
    1980, 1990, 2010, 2020, 2030, 2040
};

char fechas[][6] = {
  "01/01", "02/01", "03/01", "04/01", "05/01", "06/01", "07/01", "08/01", "09/01", "10/01",
  "11/01", "12/01", "13/01", "14/01", "15/01", "16/01", "17/01", "18/01", "19/01", "20/01",
  "21/01", "22/01", "23/01", "24/01", "25/01", "26/01", "27/01", "28/01", "29/01", "30/01", "31/01",
  "01/02", "02/02", "03/02", "04/02", "05/02", "06/02", "07/02", "08/02", "09/02", "10/02",
  "11/02", "12/02", "13/02", "14/02", "15/02", "16/02", "17/02", "18/02", "19/02", "20/02",
  "21/02", "22/02", "23/02", "24/02", "25/02", "26/02", "27/02", "28/02",
  "01/03", "02/03", "03/03", "04/03", "05/03", "06/03", "07/03", "08/03", "09/03", "10/03",
  "11/03", "12/03", "13/03", "14/03", "15/03", "16/03", "17/03", "18/03", "19/03", "20/03",
  "21/03", "22/03", "23/03", "24/03", "25/03", "26/03", "27/03", "28/03", "29/03", "30/03", "31/03",
  "01/04", "02/04", "03/04", "04/04", "05/04", "06/04", "07/04", "08/04", "09/04", "10/04",
  "11/04", "12/04", "13/04", "14/04", "15/04", "16/04", "17/04", "18/04", "19/04", "20/04",
  "21/04", "22/04", "23/04", "24/04", "25/04", "26/04", "27/04", "28/04", "29/04", "30/04",
  "01/05", "02/05", "03/05", "04/05", "05/05", "06/05", "07/05", "08/05", "09/05", "10/05",
  "11/05", "12/05", "13/05", "14/05", "15/05", "16/05", "17/05", "18/05", "19/05", "20/05",
  "21/05", "22/05", "23/05", "24/05", "25/05", "26/05", "27/05", "28/05", "29/05", "30/05", "31/05",
  "01/06", "02/06", "03/06", "04/06", "05/06", "06/06", "07/06", "08/06", "09/06", "10/06",
  "11/06", "12/06", "13/06", "14/06", "15/06", "16/06", "17/06", "18/06", "19/06", "20/06",
  "21/06", "22/06", "23/06", "24/06", "25/06", "26/06", "27/06", "28/06", "29/06", "30/06",
  "01/07", "02/07", "03/07", "04/07", "05/07", "06/07", "07/07", "08/07", "09/07", "10/07",
  "11/07", "12/07", "13/07", "14/07", "15/07", "16/07", "17/07", "18/07", "19/07", "20/07",
  "21/07", "22/07", "23/07", "24/07", "25/07", "26/07", "27/07", "28/07", "29/07", "30/07", "31/07",
  "01/08", "02/08", "03/08", "04/08", "05/08", "06/08", "07/08", "08/08", "09/08", "10/08",
  "11/08", "12/08", "13/08", "14/08", "15/08", "16/08", "17/08", "18/08", "19/08", "20/08",
  "21/08", "22/08", "23/08", "24/08", "25/08", "26/08", "27/08", "28/08", "29/08", "30/08", "31/08",
  "01/09", "02/09", "03/09", "04/09", "05/09", "06/09", "07/09", "08/09", "09/09", "10/09",
  "11/09", "12/09", "13/09", "14/09", "15/09", "16/09", "17/09", "18/09", "19/09", "20/09",
  "21/09", "22/09", "23/09", "24/09", "25/09", "26/09", "27/09", "28/09", "29/09", "30/09",
  "01/10", "02/10", "03/10", "04/10", "05/10", "06/10", "07/10", "08/10", "09/10", "10/10",
  "11/10", "12/10", "13/10", "14/10", "15/10", "16/10", "17/10", "18/10", "19/10", "20/10",
  "21/10", "22/10", "23/10", "24/10", "25/10", "26/10", "27/10", "28/10", "29/10", "30/10", "31/10",
  "01/11", "02/11", "03/11", "04/11", "05/11", "06/11", "07/11", "08/11", "09/11", "10/11",
  "11/11", "12/11", "13/11", "14/11", "15/11", "16/11", "17/11", "18/11", "19/11", "20/11",
  "21/11", "22/11", "23/11", "24/11", "25/11", "26/11", "27/11", "28/11", "29/11", "30/11",
  "01/12", "02/12", "03/12", "04/12", "05/12", "06/12", "07/12", "08/12", "09/12", "10/12",
  "11/12", "12/12", "13/12", "14/12", "15/12", "16/12", "17/12", "18/12", "19/12", "20/12",
  "21/12", "22/12", "23/12", "24/12", "25/12", "26/12", "27/12", "28/12", "29/12", "30/12", "31/12"
};

//Global Variables


Ahorro actual;
bool Init;
int randomIndex;
long actualsum;
long Objective = 231970;
int indiceAleatorio;
int valor;
int index;
char FechaAhora[6];
bool UpdatedDate = false;
bool PuttFlag;
int DineroAhora;

// Inicializar la biblioteca LiquidCrystal
const int rs = 12, en = 11, d4 = 2, d5 = 3, d6 = 4, d7 = 5;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

//Servo Initialization
Servo servo;

//Function Declaration
void setup();
void loop();
void ShowFrase(String frase);
void ProgressBar(long actualsum, long Objective);
void borrarEEPROM();
char* UpdateDate();
int UpdateValue();
void MainMenu(char date[6], int val, long Obj, long sum);
void AR();

void setup() {

  if (EEPROM.read(365 * sizeof(actual.actualfecha) + (365 * sizeof(actual.actualAhorro)) + 1 + 2*sizeof(actualsum)) != 0xFF) {
    long Objective = 231970;
    EEPROM.get(365 * sizeof(actual.actualfecha) + (365 * sizeof(actual.actualAhorro)) + 1 + 2*sizeof(actualsum), actualsum);
  } else {
    long actualsum = 0;
    long Objective = 231970;
  }

  Serial.begin(9600);
  lcd.begin(16, 2);
  pinMode(8, OUTPUT);
  digitalWrite(8, HIGH);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
  servo.attach(9);
  servo.write(58);

//Save values to EEPROM
  if (EEPROM.read(0) != 0xAA) {
    Serial.println("Inicializando valores de ahorro en la EEPROM...");
    for (int i = 0; i < 365; i++) {
      strcpy(actual.actualfecha, fechas[i][6]);
      snprintf(actual.actualfecha, sizeof(actual.actualfecha), "%02d/%02d", (i % 31) + 1, (i / 31) + 1);
      EEPROM.put(i * sizeof(actual.actualfecha) + 1, actual.actualfecha);
    }

    for (int i = 0; i < 365; i++) {
      actual.actualAhorro = Ahorros[i];
      EEPROM.put(365 * sizeof(actual.actualfecha) + (i * sizeof(actual.actualAhorro)) + 1, actual.actualAhorro);
    }

//Print Values From EEPROM
    EEPROM.write(0, 0xAA);
    EEPROM.put(365 * sizeof(actual.actualfecha) + (365 * sizeof(actual.actualAhorro)) + 1 + 2*sizeof(actualsum), actualsum);
    lcd.print("Valores Init");
  } else {
    lcd.print("Valores ya Init");
  }

  delay(2000);
  EEPROM.get(365 * sizeof(actual.actualfecha) + (365 * sizeof(actual.actualAhorro)) + 1 + 2*sizeof(actualsum), actualsum);

  if (EEPROM.read(0) == 0xAA) {
    Serial.println("Leyendo valores de la EEPROM...");
    for (int i = 0; i < 365; i++) {
      char fecha[6];
      EEPROM.get(i * sizeof(actual.actualfecha) + 1, fecha);
      Serial.print("Fecha: ");
      Serial.println(fecha);

    }
      for (int i = 0; i < 365; i++) {
        char fecha[6];
        EEPROM.get(365 * sizeof(actual.actualfecha) + (i * sizeof(actual.actualAhorro)) + 1, valor);
        Serial.print(", Monto: ");
        Serial.print(valor);
        Serial.println(" pesos");
      }
  } else {
    Serial.println("No se encontraron valores inicializados en la EEPROM.");
  }
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Bienvenido");
  delay(5000);
  Serial.println(actualsum);
  lcd.clear();

}
void loop() {
  int index = 0;
  int indexFrase = random(0, 100);
  String Frase = String(frases[indexFrase]);

  if (IrReceiver.decode()) {
    uint16_t command = IrReceiver.decodedIRData.command;
    switch (command) {
      case DOWN:  //Introducir Dinero
        servo.write(0);
        break;
      case EQ:  // Show Porcentaje
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Porcentaje:");
        lcd.print((actualsum / Objective) * 100);
        lcd.print("%");
        lcd.setCursor(0, 1);
        ProgressBar(actualsum, 500470);
        MainMenu(FechaAhora, valor, Objective, actualsum);
        break;
      case Stop:  //Actual - Restante
        AR();
        MainMenu(FechaAhora, valor, Objective, actualsum);
        break;
      case UP:  //Cerrar Caja
        servo.write(58);
        ShowFrase(Frase);
        AR();
        ProgressBar(actualsum, 500470);
        strcpy(FechaAhora,UpdateDate());
        valor = UpdateValue();
        MainMenu(FechaAhora, valor, Objective, actualsum);
        Serial.println(FechaAhora);
        Serial.println(valor);
        Serial.println(Objective);
        Serial.println(actualsum);
        EEPROM.put(365 * sizeof(actual.actualfecha) + (365 * sizeof(actual.actualAhorro)) + 1 + 2*sizeof(actualsum), actualsum);
        break;
      case REPT:  //Frase Motivadora
        ShowFrase(Frase);
        MainMenu(FechaAhora, valor, Objective, actualsum);
        break;
      case POWER:  //MainMenu
        MainMenu(FechaAhora, valor, Objective, actualsum);
        break;
      case Num9:
        strcpy(FechaAhora,UpdateDate());
        valor = UpdateValue();
        MainMenu(FechaAhora,valor,Objective,actualsum);
        break;
    }

    delay(100);
    IrReceiver.resume();
  }
}
//Mostrar Frase Motivadora En LCD
void ShowFrase(String frase) {
  lcd.clear();
  // Si la frase tiene más de 16 caracteres, dividirla en dos filas
  if (frase.length() > 16) {
    String linea1 = frase.substring(0, 16);
    String linea2 = frase.substring(16);

    // Mostrar las dos líneas en la LCD
    lcd.setCursor(0, 0);
    lcd.print(linea1);
    lcd.setCursor(0, 1);
    lcd.print(linea2);
  } else {
    // Mostrar la frase en una sola fila
    lcd.setCursor(0, 0);
    lcd.print(frase);
  }

  // Esperar antes de actualizar la frase
  delay(7000);
}
//Mostrar Porcentaje en LCD
void ProgressBar(long actualsum, long Objective) {
  long percentaje = (actualsum / Objective) * 100;
  if (percentaje < 6) {
    lcd.print("[              ]");
  } else if (6 <= percentaje < 12) {
    lcd.print("[=             ]");
  } else if (12 <= percentaje < 18) {
    lcd.print("[==            ]");
  } else if (18 <= percentaje < 24) {
    lcd.print("[===           ]");
  } else if (24 <= percentaje < 30) {
    lcd.print("[====          ]");
  } else if (36 <= percentaje < 42) {
    lcd.print("[=====         ]");
  } else if (42 <= percentaje < 48) {
    lcd.print("[======        ]");
  } else if (48 <= percentaje < 54) {
    lcd.print("[=======       ]");
  } else if (54 <= percentaje < 60) {
    lcd.print("[========      ]");
  } else if (60 <= percentaje < 66) {
    lcd.print("[=========     ]");
  } else if (66 <= percentaje < 72) {
    lcd.print("[==========    ]");
  } else if (72 <= percentaje < 78) {
    lcd.print("[===========   ]");
  } else if (78 <= percentaje < 84) {
    lcd.print("[============  ]");
  } else if (84 <= percentaje < 90) {
    lcd.print("[============= ]");
  } else if (percentaje > 90) {
    lcd.print("[==============]");
  }
  delay(7000);
  return;
}
void borrarEEPROM() {
  const int eepromSize = EEPROM.length();
  for (int i = 0; i < eepromSize; i++) {
    EEPROM.write(i, 0xFF);
  }
  Serial.println("EEPROM borrada");
}

char* UpdateDate() {
  do {
    EEPROM.get(index * sizeof(actual.actualfecha) + 1, FechaAhora);
    index++;
  } while (strcmp(FechaAhora, "\xFF\xFF\xFF\xFF\xFF\xFF") == 0);
  EEPROM.put(index * sizeof(actual.actualfecha) + 1, "\xFF\xFF\xFF\xFF\xFF\xFF");
  return FechaAhora;
}
int UpdateValue() {
  do {
    randomIndex = random(0, 365);
    EEPROM.get(365 * sizeof(actual.actualfecha) + (randomIndex * sizeof(actual.actualAhorro)) + 1, valor);
  } while (valor == -1);
  EEPROM.put(365 * sizeof(actual.actualfecha) + (randomIndex * sizeof(actual.actualAhorro)) + 1, -1);
  actualsum += valor;
  return valor;
}
  void MainMenu(char date[6], int val, long Obj, long sum) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(date);
    lcd.print("--");
    lcd.print(val);
    lcd.print("$");
    lcd.setCursor(0, 1);
    lcd.print(Objective - actualsum);
    lcd.print("$ to go");
    return;
  }
  void AR() {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Actual: ");
    lcd.print(actualsum);
    lcd.setCursor(0, 1);
    lcd.print("Objetivo: ");
    lcd.print(Objective);
    delay(7000);
    return;
  }