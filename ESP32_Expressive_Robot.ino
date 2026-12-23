#include <ESP32Servo.h>

//==================================================
// SERVO OBJECTS
//==================================================
Servo mouthServo;
Servo eyeVerServo;
Servo eyeHorServo;
Servo neckServo;

//==================================================
// PINS
//==================================================
#define MOUTH 12  
#define EYEV 27
#define EYEH 14
#define NECK 25

#define TOUCH_PIN 33

//==================================================
// MOUTH POSITIONS
//==================================================
const int mouthClose = 40;
const int mouthOpen  = 110;

//==================================================
// EYE HORIZONTAL POSITIONS
//==================================================
const int eyeLeft   = 65;
const int eyeCenter = 90;
const int eyeRight  = 140;

//==================================================
// EYE VERTICAL POSITIONS
//==================================================
const int eyeUp     = 62;
const int eyeMiddle = 90;
const int eyeDown   = 109;

//==================================================
// NECK
//==================================================
const int neckCenter = 75;

//==================================================
// FUNCTIONS
//==================================================

void smoothHorizontal(int from, int to)
{
  if (from < to)
  {
    for (int i = from; i <= to; i++)
    {
      eyeHorServo.write(i);
      delay(12);
    }
  }
  else
  {
    for (int i = from; i >= to; i--)
    {
      eyeHorServo.write(i);
      delay(12);
    }
  }
}


void smoothVertical(int from, int to)
{
  if (from < to)
  {
    for (int i = from; i <= to; i++)
    {
      eyeVerServo.write(i);
      delay(12);
    }
  }
  else
  {
    for (int i = from; i >= to; i--)
    {
      eyeVerServo.write(i);
      delay(12);
    }
  }
}


//==================================================
// RANDOM MOUTH MOVEMENT
//==================================================

void randomMouth()
{
  int movements = random(2, 6);

  for (int i = 0; i < movements; i++)
  {
    mouthServo.write(mouthOpen);
    delay(random(120, 280));

    mouthServo.write(mouthClose);
    delay(random(100, 250));
  }
}


//==================================================
// RANDOM EYE MOVEMENT
//==================================================

void randomEyes()
{
  int movement = random(0, 6);

  switch (movement)
  {
    // LEFT
    case 0:

      smoothHorizontal(eyeCenter, eyeLeft);
      delay(random(300, 800));

      smoothHorizontal(eyeLeft, eyeCenter);

      break;


    // RIGHT
    case 1:

      smoothHorizontal(eyeCenter, eyeRight);
      delay(random(300, 800));

      smoothHorizontal(eyeRight, eyeCenter);

      break;


    // UP
    case 2:

      smoothVertical(eyeMiddle, eyeUp);
      delay(random(300, 800));

      smoothVertical(eyeUp, eyeMiddle);

      break;


    // DOWN
    case 3:

      smoothVertical(eyeMiddle, eyeDown);
      delay(random(300, 800));

      smoothVertical(eyeDown, eyeMiddle);

      break;


    // LEFT + RIGHT
    case 4:

      smoothHorizontal(eyeCenter, eyeLeft);
      delay(300);

      smoothHorizontal(eyeLeft, eyeRight);
      delay(400);

      smoothHorizontal(eyeRight, eyeCenter);

      break;


    // UP + DOWN
    case 5:

      smoothVertical(eyeMiddle, eyeUp);
      delay(300);

      smoothVertical(eyeUp, eyeDown);
      delay(400);

      smoothVertical(eyeDown, eyeMiddle);

      break;
  }
}


//==================================================
// SHY REACTION
//==================================================

void shyReaction()
{
  Serial.println("Someone touched me!");

  // Random number of reactions
  int reactions = random(4, 9);

  for (int i = 0; i < reactions; i++)
  {
    // Randomly choose eye or mouth movement

    int action = random(0, 3);

    if (action == 0)
    {
      // Eyes
      randomEyes();
    }

    else if (action == 1)
    {
      // Mouth
      randomMouth();
    }

    else
    {
      // Eyes + mouth together

      int eyeAction = random(0, 4);

      if (eyeAction == 0)
      {
        smoothHorizontal(eyeCenter, eyeLeft);
      }

      else if (eyeAction == 1)
      {
        smoothHorizontal(eyeCenter, eyeRight);
      }

      else if (eyeAction == 2)
      {
        smoothVertical(eyeMiddle, eyeUp);
      }

      else
      {
        smoothVertical(eyeMiddle, eyeDown);
      }

      mouthServo.write(mouthOpen);

      delay(random(300, 600));

      mouthServo.write(mouthClose);

      // Return eyes to center
      smoothHorizontal(eyeHorServo.read(), eyeCenter);
      smoothVertical(eyeVerServo.read(), eyeMiddle);

      delay(random(200, 500));
    }
  }

  // Return to normal position

  smoothHorizontal(eyeHorServo.read(), eyeCenter);
  smoothVertical(eyeVerServo.read(), eyeMiddle);

  mouthServo.write(mouthClose);

  Serial.println("Shy reaction finished.");
}


//==================================================
// SETUP
//==================================================

void setup()
{
  Serial.begin(115200);

  // Touch sensor
  pinMode(TOUCH_PIN, INPUT);

  // Random seed
  randomSeed(analogRead(34));

  // Attach servos
  mouthServo.attach(MOUTH);
  eyeVerServo.attach(EYEV);
  eyeHorServo.attach(EYEH);
  neckServo.attach(NECK);

  // Initial position

  mouthServo.write(mouthClose);

  eyeVerServo.write(eyeMiddle);

  eyeHorServo.write(eyeCenter);

  neckServo.write(neckCenter);

  delay(1000);

  Serial.println("Robot Ready!");
}


//==================================================
// LOOP
//==================================================

void loop()
{
  //================================================
  // TOUCH DETECTION
  //================================================

  if (digitalRead(TOUCH_PIN) == HIGH)
  {
    shyReaction();

    // Wait until finger is removed
    while (digitalRead(TOUCH_PIN) == HIGH)
    {
      delay(20);
    }

    delay(300);
  }
}
