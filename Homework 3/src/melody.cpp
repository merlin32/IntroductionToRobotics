#include "melody.h"
#include "pitches.h"

int melody[] = {
    NOTE_C5, NOTE_D5, NOTE_E6, NOTE_D5, NOTE_C5
};
const int noteCount = sizeof(melody) / sizeof(melody[0]);

const int noteDurations[] = {
    2, 2, 2, 2, 1
};

// Non-blocking state for the melody
bool isPlayingMelody = false;
int currentNote = 0;
unsigned long lastNoteTime = 0;
unsigned long currentStepInterval = 0;

// Calling this once to start the melody
void triggerMelody() {
  isPlayingMelody = true;
  currentNote = 0;
  lastNoteTime = 0; // Forces the first note to play instantly
  currentStepInterval = 0;
}

// Calling this continuously inside loop()
void updateMelody() {
  if (!isPlayingMelody) return;

  unsigned long currentMillis = millis();

  // Check if it's time for the next note
  if (currentMillis - lastNoteTime >= currentStepInterval) {
    if (currentNote < noteCount) {
      // Calculate duration in milliseconds based on noteDurations array
      int noteDuration = 1000 / noteDurations[currentNote];
      tone(buzzerPin, melody[currentNote], noteDuration);

      // Set the interval for the current note plus a 10% pause
      currentStepInterval = static_cast<unsigned long>(noteDuration * 1.1f);
      lastNoteTime = currentMillis;
      currentNote++;
    } else {
      noTone(buzzerPin);
      isPlayingMelody = false; // Finished playing
    }
  }
}