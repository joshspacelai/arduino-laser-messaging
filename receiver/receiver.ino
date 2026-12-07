const int sensorPin = A0;   // laser receiver / LDR divider
const int threshold = 100;  // calibrate with the beam aligned
const int charBits = 8;
const int timeUnit = 50;
const int precision = 5;

enum State {Waiting, MsgStart, Receiving};
State currentState = Waiting;
int counter = 0;
int letter = 0;
String msg = "";

int readAvg() {
    int total = 0;
    for (int i = 0; i < precision; i++) {
        total += analogRead(sensorPin);
        delay(timeUnit/precision);
    }
    if ((total / precision) < threshold)
        return 1;
    return 0;
}

void setup() {
    Serial.begin(9600);
    Serial.println("Waiting for message...");
}

void loop() {
    if (currentState == Waiting) {
        if (analogRead(sensorPin) < threshold) {
            counter = 0;
            while (readAvg()) {
                counter++;
            }
            if (counter == charBits) {
                currentState = MsgStart;
                Serial.println("Changing state to MsgStart");
            }
        }
        else
            delay(timeUnit/precision);
    }
    else if (currentState == MsgStart) {
        if (analogRead(sensorPin) > threshold) {
            counter = 0;
            while (!readAvg()) {
                counter++;
            }
            if (counter == charBits) {
                currentState = Receiving;
                counter = 0;
                Serial.println("Changing state to Receiving");
            }
        }
        else {
            currentState = Waiting;
            Serial.println("Changing state to Waiting");
        }
    }
    else if (currentState == Receiving) {
        letter = (letter * 2) + readAvg();
        counter++;
        if (counter == charBits) {
            counter = 0;
            msg += String(letter);
            if (letter == 0) {
                Serial.println(msg);
                currentState = Waiting;
                Serial.println("Changing state to Waiting");
            }
        }
    }
}