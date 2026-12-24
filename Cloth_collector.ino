#define RAIN_SENSOR A0

// Motor driver pins

#define IN1 8

#define IN2 9

#define ENA 5

// Limit switch pins

#define RETRACT_LIMIT 2

#define EXTEND_LIMIT 3

int rainValue;

int rainThreshold = 500;

void setup()

{

  Serial.begin(9600);

  pinMode(RAIN_SENSOR, INPUT);

  pinMode(IN1, OUTPUT);

  pinMode(IN2, OUTPUT);

  pinMode(ENA, OUTPUT);

  pinMode(RETRACT_LIMIT, INPUT_PULLUP);

  pinMode(EXTEND_LIMIT, INPUT_PULLUP);

  stopMotor();

}

void loop()

{

  rainValue = analogRead(RAIN_SENSOR);

  Serial.print("Rain Sensor Value: ");

  Serial.println(rainValue);

  // Rain detected

  if (rainValue < rainThreshold)

  {

    Serial.println("Rain Detected - Retracting Clothes");

    if (digitalRead(RETRACT_LIMIT) == HIGH)

    {

      retractClothes();

    }

    else

    {

      stopMotor();

      Serial.println("Clothes Fully Retracted");

    }

  }

  // No rain detected

  else

  {

    Serial.println("No Rain - Extending Clothes");

    if (digitalRead(EXTEND_LIMIT) == HIGH)

    {

      extendClothes();

    }

    else

    {

      stopMotor();

      Serial.println("Clothes Fully Extended");

    }

  }

  delay(200);

}

// Retract clothes

void retractClothes()

{

  digitalWrite(IN1, HIGH);

  digitalWrite(IN2, LOW);

  analogWrite(ENA, 180);

}

// Extend clothes

void extendClothes()

{

  digitalWrite(IN1, LOW);

  digitalWrite(IN2, HIGH);

  analogWrite(ENA, 180);

}

// Stop motor

void stopMotor()

{

  digitalWrite(IN1, LOW);

  digitalWrite(IN2, LOW);

  analogWrite(ENA, 0);

}