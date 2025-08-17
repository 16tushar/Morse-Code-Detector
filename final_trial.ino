

#include <Wire.h>                // Include the I2C library
#include <LiquidCrystal_I2C.h>    // Include the LCD library for I2C

#define BUZZER_PIN 9
#define BUTTON_PIN 7

unsigned long buttonPressStart = 0;  // Record when the button is pressed
unsigned long buttonPressDuration = 0; // Calculate how long the button is pressed
unsigned long lastButtonRelease = 0; // Time since the button was last released

String morseCode = "";  // Store the current Morse code for a letter
String decodedMessage = ""; // Store the decoded message

// Initialize the LCD with the I2C address (usually 0x27 or 0x3F, but it can vary)
LiquidCrystal_I2C lcd(0x3F, 16, 2);  // 0x27 is the common I2C address for 16x2 LCD

// Morse Code Dictionary
char decodeMorse(String morse) {
  if (morse == ".-") return 'A';
  if (morse == "-...") return 'B';
  if (morse == "-.-.") return 'C';
  if (morse == "-..") return 'D';
  if (morse == ".") return 'E';
  if (morse == "..-.") return 'F';
  if (morse == "--.") return 'G';
  if (morse == "....") return 'H';
  if (morse == "..") return 'I';
  if (morse == ".---") return 'J';
  if (morse == "-.-") return 'K';
  if (morse == ".-..") return 'L';
  if (morse == "--") return 'M';
  if (morse == "-.") return 'N';
  if (morse == "---") return 'O';
  if (morse == ".--.") return 'P';
  if (morse == "--.-") return 'Q';
  if (morse == ".-.") return 'R';
  if (morse == "...") return 'S';
  if (morse == "-") return 'T';
  if (morse == "..-") return 'U';
  if (morse == "...-") return 'V';
  if (morse == ".--") return 'W';
  if (morse == "-..-") return 'X';
  if (morse == "-.--") return 'Y';
  if (morse == "--..") return 'Z';
  return '?'; // Unknown Morse code
}

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);      // Buzzer pin as output
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Button pin with pull-up
  Serial.begin(9600);               // Start Serial Monitor

  // Initialize the LCD
  lcd.begin(16, 2);                 // Set up the LCD's number of columns and rows
  lcd.print("Morse Decoder");       // Display a startup message
  delay(2000);                      // Pause for 2 seconds
  lcd.clear();                      // Clear the display
  lcd.print("Ready!");
  Serial.println("Morse Code Decoder with LCD Ready!");
}

void loop() {
  bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);

  if (buttonPressed) {
    if (buttonPressStart == 0) {
      buttonPressStart = millis();  // Record the time the button is pressed
    }
  } else {
    if (buttonPressStart > 0) {  // Button was pressed and is now released
      buttonPressDuration = millis() - buttonPressStart; // How long button was pressed
      buttonPressStart = 0; // Reset press start time

      // Determine if it's a dot or dash
      if (buttonPressDuration < 300) { 
        tone(BUZZER_PIN, 1000, 200); // Beep for dot (short duration)
        morseCode += ".";            // Append dot to Morse code
        Serial.println("Dot detected (.)");
      } else if (buttonPressDuration >= 300) { 
        tone(BUZZER_PIN, 1000, 600); // Beep for dash (long duration)
        morseCode += "-";            // Append dash to Morse code
        Serial.println("Dash detected (-)");
      }

      lastButtonRelease = millis(); // Record the time the button was released
    }
  }

  // Check for pauses to determine letter or word boundaries
  if (morseCode.length() > 0 && (millis() - lastButtonRelease > 800)) {
    // Decode the Morse code for the current letter
    char decodedChar = decodeMorse(morseCode);
    decodedMessage += decodedChar;
    Serial.print("Decoded Letter: ");
    Serial.println(decodedChar);

    // Display the letter on the LCD
    lcd.setCursor(0, 1); // Move cursor to the second row
    lcd.print(decodedChar);


    morseCode = ""; // Reset for the next letter
  }

  // Check for a long pause to determine the end of a word
  if (decodedMessage.length() > 0 && (millis() - lastButtonRelease > 1500)) {
    Serial.print("Decoded Message: ");
    Serial.println(decodedMessage);

    // Display the full message on the LCD
    lcd.clear();
    lcd.print(decodedMessage);

    decodedMessage = ""; // Reset for the next word
    delay(2000);         // Pause for 2 seconds
    lcd.clear();         // Clear the LCD for the next input
  }
}
