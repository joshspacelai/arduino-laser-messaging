const int laserPin = 13;
const int timeUnit = 100;

void startMsg() {
    for (int i = 0; i < 8; i++) {
        digitalWrite(laserPin, HIGH); // Turn on the laser
        Serial.print("1");
        delay(timeUnit);
    }
    for (int i = 0; i < 8; i++) {
        digitalWrite(laserPin, LOW); // Turn off the laser
        Serial.print("0");
        delay(timeUnit);
    }
    Serial.println();
}

void endMsg() {
    for (int i = 0; i < 8; i++) {
        digitalWrite(laserPin, LOW); // Turn off the laser
        Serial.print("0");
        delay(timeUnit);
    }
    Serial.println();
}

void sendMsg(String msg) {
    startMsg();
    int msgLen = msg.length();
    Serial.println("Message length: " + msgLen);
    for (int i = 0; i < msgLen; i++) {
        unsigned char c = msg[i];
        Serial.println(char(c));
        for (int j = 7; j >= 0; j--) {
            int val = (c >> j) & 1;
            Serial.print(val);
            digitalWrite(laserPin, val);
            delay(timeUnit);
        }
        Serial.println();
    }
    endMsg();
}

void setup() {                
	pinMode(laserPin, OUTPUT);  // Define the digital output interface pin 13 
    Serial.begin(9600);
    digitalWrite(laserPin, HIGH); // Turn on the
    delay(5000);
    digitalWrite(laserPin, LOW); // Turn on the
    delay(1000); 
}

void loop() {
    Serial.println("Enter a message to send:");
    while (Serial.available() == 0) {
    }
    String  msg = Serial.readString();
    Serial.println("Sending message: " + msg);
    sendMsg(msg);
    Serial.println("Message sent!");
}
