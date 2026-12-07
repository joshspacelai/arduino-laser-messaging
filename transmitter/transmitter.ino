const int laserPin = 13;
const int timeUnit = 50;

void startMsg() {
    for (int i = 0; i < 8; i++) {
        //digitalWrite(laserPin, HIGH); // Turn on the laser
        Serial.print("1");
        delay(timeUnit);
    }
    for (int i = 0; i < 8; i++) {
        //digitalWrite(laserPin, LOW); // Turn off the laser
        Serial.print("0");
        delay(timeUnit);
    }
}

void endMsg() {
    for (int i = 0; i < 8; i++) {
        //digitalWrite(laserPin, LOW); // Turn off the laser
        Serial.print("0");
        delay(timeUnit);
    }
}

void sendMsg(String msg) {
    startMsg();
    int msgLen = strlen(msg);
    for (int i = 0; i < strlen(msg); i++) {
        unsigned char c = msg[i];
        Serial.println(c);
        for (int j = 7; i >= 0; i--) {
            int val = (c << j) & 1;
            Serial.print(val);
            //digitalWrite(laserPin, val);
            delay(timeUnit);
        }
        Serial.println();
    }
    endMsg();
}

void setup() {                
	pinMode(laserPin, OUTPUT);  // Define the digital output interface pin 13 
    Serial.begin(9600);
}

void loop() {
    Serial.println("Enter a message to send:");
    while (Serial.available() == 0) {
    }
    String  msg = Serial.readString();
    sendMsg(msg);
}