const int sensorPin = A0;   // laser receiver / LDR divider
const int threshold = 100;  // calibrate with the beam aligned
const int charBits = 8;
const int timeUnit = 100;
const int precision = 4;

enum State {WAITING, STARTING, RECEIVING};
State currentState = WAITING;
int counter = 0;
int letter = 0;
String msg = "";

int readAvg() {
    int total = 0;
    for (int i = 0; i < precision; i++) {
        if (analogRead(sensorPin) < threshold)
            total += 1;
//        total += analogRead(sensorPin);
        delay(timeUnit/precision);
    }
    if ((total / precision) == 1) {
//    if ((total / precision) < threshold) {
//        Serial.print("1");
        return 1;
    }
//    Serial.print("0");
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
            Serial.println("Message incoming");
        }
    }
    else
        delay(timeUnit/precision);
}

void startState() {
    if (analogRead(sensorPin) > threshold) {
        counter = 1;
        while (!readAvg()) {
            counter++;
            if (counter == charBits)
              break;
        }
        if (counter == charBits) {
            currentState = RECEIVING;
            counter = 0;
//            Serial.println("Changing state to RECEIVING");
        }
    }
    else {
        currentState = WAITING;
        Serial.println("Changing state to WAITING");
    }
}

void receiveState() {
    int newBit = readAvg();
    letter = (letter * 2) + newBit;
//    Serial.print(newBit);
    counter++;
    if (counter == charBits) {
        counter = 0;
        msg += char(letter);
//        Serial.println(" " + char(letter));
        if (letter == 0) {
            Serial.println(msg);
            msg = "";
            currentState = WAITING;
            Serial.println("Changing state to WAITING");
        }
        letter = 0;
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
