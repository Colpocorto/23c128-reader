void setup() {
  Serial.begin(9600);
  /*
    23C128  Arduino
    A0  ->  D0
    A1  ->  D1
    A2  ->  D2
    A3  ->  D3
    A4  ->  D4
    A5  ->  D5
    A6  ->  D6
    A7  ->  D7
    A8  ->  D8
    A9  ->  D9
    A10 ->  D10
    A11 ->  D11
    A12 ->  D12
    A13 ->  D13
    D0  ->  D14
    D1  ->  D15
    D2  ->  D16
    D3  ->  D17
    D4  ->  D18
    D5  ->  D19
    D6  ->  D20
    D7  ->  D21

    Pins 20, 22 and 27 on the 23C128 ROM must be connected to GND

    This pin map is for an Arduino Micro and a 23C128 IC.
    For other memories such as 23C256 or 23C512, additional digital pins
    shall be used in input mode on the Arduino.
    
  */
  pinMode(0, OUTPUT);
  pinMode(1, OUTPUT);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);

  pinMode(14, INPUT); //23c128 D0
  pinMode(15, INPUT);
  pinMode(16, INPUT);
  pinMode(17, INPUT);
  pinMode(18, INPUT);
  pinMode(19, INPUT);
  pinMode(20, INPUT);
  pinMode(21, INPUT); //23c128 D7

  delay(2000);
}


byte finished = 0;

void loop() {
  byte  checkSum = 0;

  if (finished == 0) {
    byte rowCount = 0;
    byte data = 0;
    for (int i = 0; i < 16384; i++) {
      if ( (i % 16) == 0) //if at beginning of a line
      {
        //16 bytes length
        Serial.print(":10");
        //memory offset
        printHex16(i);
        //00 record type = DATA
        Serial.print("00");
      }
      data = readData(i);
      checkSum += data;
      printHex8(data);

      if ( (++rowCount % 16) == 0) {
        //print line checkSum
        //checkSum += 16; //sum size byte
        checkSum += (i & 0x00ff); //sum LSB of offset
        checkSum += ((i & 0xff00) >> 8); //sum MSB of offset

        printHex8( (((byte)(checkSum)) ^ 0xff) );
        Serial.print("\n");
        checkSum = 0;

      }
    }
    finished = 1;
    Serial.print(":00000001FF");

  }

}
void printHex16(int n)
{
  Serial.print( (n & 0xf000) >> 12, HEX);
  Serial.print( (n & 0x0f00) >> 8, HEX);
  Serial.print( (n & 0x00f0) >> 4, HEX);
  Serial.print( (n & 0x000f) , HEX);
}
void printHex8(byte n)
{
  if (n < 0x10) {
    Serial.print("0");
  }
  Serial.print(n, HEX);
}

byte readData (int addr)
{
  byte r = 0;

  setAddress (addr);

  //pin numbers are 21 (MSB) to 14 (LSB)
  //reads the actual data
  for (int i = 21; i > 13; i--)
  {
    r += digitalRead(i);
    if (i > 14) r <<= 1;
  }
  return (r);

}

void setAddress (int addr)
{
  //A0 = LSB, A13 = MSB

  for (int i = 0; i < 14; i++)
  {
    digitalWrite(i, addr & 1);
    addr >>= 1;
  }

  //Wait for the ROM to be ready
  delayMicroseconds(1);

}
