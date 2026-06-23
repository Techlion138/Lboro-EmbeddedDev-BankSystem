#include <Wire.h>
#include <Adafruit_RGBLCDShield.h>
#include <utility/Adafruit_MCP23017.h>
#include <MemoryFree.h>
Adafruit_RGBLCDShield lcd = Adafruit_RGBLCDShield();
bool displayStudentNumBool = false;
bool first1 = true;
bool change = true;
unsigned long timeBefore;
unsigned long timeAfter;
int index = 0;
int slidestart = -1;
bool slide = true;
int clock = 0;
String cmd = "";


struct customerStruct {
  int grade = 0;
  String pension = "null";
  float pay = 00000.00;
  unsigned long id = 0000000;
  String job = "null";
};

customerStruct customers[10];




byte customChar[8] = {
  0b00100,
  0b01110,
  0b10101,
  0b00100,
  0b00100,
  0b00100,
  0b00100,
  0b00100
};

byte customChar2[8] = {
  0b00100,
  0b00100,
  0b00100,
  0b00100,
  0b00100,
  0b10101,
  0b01110,
  0b00100
};

void displayArrows() {
  if (index != 0) {
    lcd.setCursor(0, 0);
    lcd.write((uint8_t)0);
  }
  if (customers[index + 1].id != 0) {
    lcd.setCursor(0, 1);
    lcd.write((uint8_t)1);
  }
}

void display() {
  lcd.clear();
  displayArrows();
  lcd.setCursor(1, 0);
  lcd.print(customers[index].grade);  //job grade
  lcd.setCursor(3, 0);
  lcd.print(customers[index].pension);  //pension
  if (customers[index].pension == "NPEN") {
    lcd.setBacklight(1);
  } else {
    lcd.setBacklight(2);
  }
  lcd.setCursor(8, 0);
  lcd.print(customers[index].pay);  //pay

  lcd.setCursor(1, 1);
  lcd.print(customers[index].id);  //ID
  lcd.setCursor(9, 1);
  if (slide){
    slidestart++;
  }
  else{
    slidestart--;
  }
  if (slidestart>customers[index].job.length()-8){
    slide = false;
  }
  if(slidestart<0){
    slide = true;
    slidestart = 1;
  }
  lcd.print(customers[index].job.substring(slidestart));  //tital
}
void displayStudentNum() {
  lcd.clear();
  lcd.setBacklight(5);
  lcd.setCursor(0, 0);
  lcd.print("F429978");
  lcd.setCursor(0, 1);
  lcd.print(freeMemory());
}

void setup() {
  bool sync = true;
  // put your setup code here, to run once:
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.createChar(0, customChar);
  lcd.createChar(1, customChar2);
  lcd.setBacklight(3);
  while (sync) {

    delay(2000);
    Serial.print("r");
    String str = Serial.readString();
    if (str == "BEGIN") {
      sync = false;
    }
  }

  customers[0].id = 7545675;
  customers[0].grade = 5;
  customers[0].pension = "PEN";
  customers[0].pay = 10000.00;
  customers[0].job = "software_eng";

  customers[1].id = 7986124;
  customers[1].grade = 5;
  customers[1].pension = "NPEN";
  customers[1].pay = 55000.00;
  customers[1].job = "chemical_eng";

  customers[2].id = 7986124;
  customers[2].grade = 5;
  customers[2].pension = "NPEN";
  customers[2].pay = 55000.00;
  customers[2].job = "chemical_eng";

  lcd.setBacklight(0);
}

void loop() {
  uint8_t buttons = lcd.readButtons();
  if (Serial.available()) {
    String cmd = Serial.readString();



    if (cmd.substring(0, 3) == "ADD") {
      int point = 0;
      bool found = false;
      while (point < 10 and not found) {
        if (cmd.substring(4, 11).toInt() == customers[point].id) {
          Serial.println("ERROR:Already in the system");
          found = true;
        } else {
          if (customers[point].id == 0) {
            customers[point].id = cmd.substring(4, 11).toInt();
          }
          point++;
        }
      }
    }
    if (cmd.substring(0, 3) == "PST") {
      int point = 0;
      bool found = false;
      while (point < 10 and not found) {
        Serial.println(cmd.substring(4, 11).toInt());
        if (cmd.substring(4, 11).toInt() == customers[point].id) {
          if (cmd.substring(12) == "PEN" or cmd.substring(12) == "NPEN") {
            customers[point].pension = cmd.substring(12);
          } else {
            Serial.println("ERROR: NOT PEN OR NPEN");
          }
          found = true;
        } else {
          point++;
        }
      }
    }
    if (cmd.substring(0, 3) == "GRD") {
      int point = 0;
      bool found = false;
      while (point < 10 and not found) {
        Serial.println(cmd.substring(4, 11).toInt());
        if (cmd.substring(4, 11).toInt() == customers[point].id) {
          if (0 <= cmd.substring(12).toInt() and cmd.substring(12).toInt() < 10) {
            customers[point].grade = cmd.substring(12).toInt();
          } else {
            Serial.println("ERROR:NOT IN RANGE");
          }
          found = true;
        } else {
          point++;
        }
      }
    }
    if (cmd.substring(0, 3) == "SAL") {
      int point = 0;
      bool found = false;
      while (point < 10 and not found) {
        Serial.println(cmd.substring(4, 11).toInt());
        if (cmd.substring(4, 11).toInt() == customers[point].id) {
          if (0 <= cmd.substring(12).toInt() and cmd.substring(12).toInt() < 100000) {
            customers[point].pay = cmd.substring(12).toFloat();
          } else {
            Serial.println("ERROR:AMOUNT NOT IN RANGE");
          }
          found = true;
        } else {
          point++;
        }
      }
    }
    if (cmd.substring(0, 3) == "CJT") {
      int point = 0;
      bool found = false;
      while (point < 10 and not found) {
        Serial.println(cmd.substring(4, 11).toInt());
        if (cmd.substring(4, 11).toInt() == customers[point].id) {
          if (2 < cmd.substring(12).length() and cmd.substring(12).length() < 18) {
            customers[point].job = cmd.substring(12);
          } else {
            Serial.println("ERROR:TOO LONG JOB TITAL");
          }
          found = true;
        } else {
          point++;
        }
      }
    }
    if (cmd.substring(0, 3) == "DEL") {
      int point = 0;
      bool found = false;
      while (point < 10 and not found) {
        Serial.println(cmd.substring(4).toInt());
        if (cmd.substring(4).toInt() == customers[point].id) {
          customers[point].id = 0;
          found = true;
        } else {
          point++;
        }
      }
      if (found) {
        while (customers[point + 1].id > 0) {
          customers[point].id = customers[point + 1].id;
          customers[point].grade = customers[point + 1].grade;
          customers[point].pension = customers[point + 1].pension;
          customers[point].pay = customers[point + 1].pay;
          customers[point].job = customers[point + 1].job;
          point++;
        }
        customers[point].id = 0;
      } else {
        Serial.println("ERROR:NOT FOUND");
      }
    }
    change = true;
  }

  if (buttons & BUTTON_SELECT) {

    timeAfter = millis();
    if (timeAfter - timeBefore > 1000) {
      change = true;
      displayStudentNumBool = true;
    }
  } else {
    timeBefore = millis();
  }
  if (buttons & BUTTON_DOWN) {
    if (customers[index + 1].id != 0) {
      change = true;
      index++;
      slidestart = -1;
    }
  }
  if (buttons & BUTTON_UP) {
    if (index != 0) {
      change = true;
      index--;
      slidestart = -1;
    }
  }
  if (displayStudentNumBool) {
    if (first1) {
      displayStudentNum();
      first1 = false;
    }

    if (buttons & BUTTON_SELECT) {
      timeAfter = millis();
      if (timeAfter - timeBefore < 1000) {
        change = true;
        displayStudentNumBool = false;
      }
    }

  } else {
    int a = millis() / 500;
    if(a != clock){
      change = true;
      clock = a;
    }
    if (change) {
      display();
      change = false;
    }
    first1 = true;
  }
}