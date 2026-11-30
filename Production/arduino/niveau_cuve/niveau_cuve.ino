// WaterFlow - Module Production : surveillance du niveau de la cuve
// Capteur ultrason HC-SR04 (au-dessus de l'eau) + buzzer actif
//
// Arduino -> Qt : "NIVEAU:75" (en %) ou "ERREUR", une ligne par seconde
// Qt -> Arduino : 'A' = alarme (buzzer), 'N' = normal

const int PIN_TRIG = 9;
const int PIN_ECHO = 10;
const int PIN_BUZZER = 8;

// A mesurer sur votre maquette (distance entre le capteur et l'eau, en cm)
const float DISTANCE_VIDE = 20.0;   // cuve vide
const float DISTANCE_PLEINE = 4.0;  // cuve pleine (garder plus de 2 cm)

bool alarme = false;
unsigned long dernierMessage = 0; // dernier ordre recu de Qt

// retourne la distance en cm, ou -1 si le capteur ne repond pas
float mesurerDistance() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long duree = pulseIn(PIN_ECHO, HIGH, 30000); // attente max 30 ms
  if (duree == 0)
    return -1;
  return duree * 0.0343 / 2.0; // vitesse du son, aller-retour
}

void setup() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // 1) lire l'ordre envoye par Qt
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == 'A') { alarme = true;  dernierMessage = millis(); }
    if (c == 'N') { alarme = false; dernierMessage = millis(); }
  }

  // si Qt ne repond plus depuis 5 s, on coupe le buzzer
  if (alarme && millis() - dernierMessage > 5000)
    alarme = false;

  // 2) mesurer et envoyer le niveau
  float d = mesurerDistance();
  if (d < 0) {
    Serial.println("ERREUR");
  } else {
    float niveau = (DISTANCE_VIDE - d) * 100.0 / (DISTANCE_VIDE - DISTANCE_PLEINE);
    niveau = constrain(niveau, 0, 100);
    Serial.print("NIVEAU:");
    Serial.println((int)(niveau + 0.5));
  }

  // 3) buzzer : un bip court pendant l'alarme
  if (alarme) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(200);
    digitalWrite(PIN_BUZZER, LOW);
    delay(800);
  } else {
    delay(1000);
  }
}
