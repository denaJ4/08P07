#define PIN_LED  9
#define PIN_TRIG 12   // sonar sensor TRIGGER
#define PIN_ECHO 13   // sonar ECHO

// configurable parameters
#define SND_VEL 346.0     // sound velocity at 24 celsius degree (unit: m/sec)
#define INTERVAL 25      // sampling interval (unit: msec)
#define PULSE_DURATION 10 // ultra-sound Pulse Duration (unit: usec)
#define _DIST_MIN 100.0   // minimum distance to be measured (unit: mm)
#define _DIST_MAX 300.0   // maximum distance to be measured (unit: mm)

#define TIMEOUT ((INTERVAL / 2) * 1000.0) // maximum echo waiting time (unit: usec)
#define SCALE (0.001 * 0.5 * SND_VEL) 

unsigned long last_sampling_time;   // unit: msec

void setup() {
  // initialize GPIO pins
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);  // sonar TRIGGER
  pinMode(PIN_ECHO, INPUT);   // sonar ECHO
  digitalWrite(PIN_TRIG, LOW);  // turn-off Sonar 
  
  // initialize serial port
  Serial.begin(115200);
}

void loop() { 
  float distance;

  // wait until next sampling time. // polling
  if (millis() < (last_sampling_time + INTERVAL))
    return;

  distance = USS_measure(PIN_TRIG, PIN_ECHO); // read distance

  int pwm_value;
  
  if ((distance == 0.0) || (distance > 400.0)) {
      // Invalid measurement or too far - LED OFF
      pwm_value = 255;
  } else if (distance < _DIST_MIN) {
      // Too close - LED OFF
      pwm_value = 255;
  } else if (distance <= 200.0) {
      // 100-200mm: increasing brightness (decreasing PWM)
      // PWM = 255 - ((distance - 100) / (200 - 100)) * 255
      pwm_value = 255 - ((distance - _DIST_MIN) / 100.0) * 255;
  } else if (distance <= _DIST_MAX) {
      // 200-300mm: decreasing brightness (increasing PWM)
      // PWM = 0 + ((distance - 200) / (300 - 200)) * 255
      pwm_value = ((distance - 200.0) / 100.0) * 255;
  } else {
      // 300-400mm: LED OFF
      pwm_value = 255;
  }

  // Constrain to valid PWM range (0-255)
  pwm_value = constrain(pwm_value, 0, 255);

  // Apply PWM to LED (active low: 0 = brightest, 255 = darkest)
  analogWrite(PIN_LED, pwm_value);

  // output the distance and PWM value to the serial port for debugging
  Serial.print("Distance:");  Serial.print(distance);
  Serial.print("mm, PWM:");   Serial.print(pwm_value);
  
  // Calculate brightness percentage for better debugging
  int brightness = 100 - (pwm_value * 100 / 255);
  Serial.print(", Brightness:"); Serial.print(brightness); Serial.println("%");
  
  // update last sampling time
  last_sampling_time += INTERVAL;
}

// get a distance reading from USS. return value is in millimeter.
float USS_measure(int TRIG, int ECHO)
{
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(PULSE_DURATION);
  digitalWrite(TRIG, LOW);
  
  return pulseIn(ECHO, HIGH, TIMEOUT) * SCALE; // unit: mm
}
