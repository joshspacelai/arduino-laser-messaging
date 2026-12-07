const int sensorPin = A0;   // laser receiver / LDR divider
const int threshold = 100;  // calibrate with the beam aligned
const int charBits = 8;
const int timeUnit = 50;
const int precision = 5;

enum State {WAITING, STARTING, RECEIVING};
State currentState = WAITING;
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

void waitState() {
    if (analogRead(sensorPin) < threshold) {
        counter = 0;
        while (readAvg()) {
            counter++;
        }
        if (counter == charBits) {
            currentState = STARTING;
            Serial.println("Changing state to STARTING");
        }
    }
    else
        delay(timeUnit/precision);
}

void startState() {
    if (analogRead(sensorPin) > threshold) {
        counter = 0;
        while (!readAvg()) {
            counter++;
        }
        if (counter == charBits) {
            currentState = RECEIVING;
            counter = 0;
            Serial.println("Changing state to RECEIVING");
        }
    }
    else {
        currentState = WAITING;
        Serial.println("Changing state to WAITING");
    }
}

void receiveState() {
    letter = (letter * 2) + readAvg();
    counter++;
    if (counter == charBits) {
        counter = 0;
        msg += String(letter);
        if (letter == 0) {
            Serial.println(msg);
            msg = "";
            currentState = WAITING;
            Serial.println("Changing state to WAITING");
        }
    }
}

void setup() {
    Serial.begin(9600);
    Serial.println("Waiting for message...");
}

void loop() {
    if (currentState == WAITING) {
        waitState();
    }
    else if (currentState == STARTING) {
        startState();
    }
    else if (currentState == RECEIVING) {
        receiveState();
    }
}