const int RELAY_PIN = 25;       
const int ADC_dry = 3200;       
const int ADC_wet = 1200;       

int ADC_raw = ADC_dry;          
float filteredADC = ADC_dry;    
const float ALPHA = 0.2;        
const int LOWER_THRESHOLD = 30; 
const int UPPER_THRESHOLD = 45; 

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); 
  
  Serial.println("=================================================");
  Serial.println("   DECODELABS AUTOMATED IRRIGATION CONTROLLER   ");
  Serial.println(" -> TYPE a number between 1200 and 3200 below <- ");
  Serial.println("=================================================");
}

void loop() {
  if (Serial.available() > 0) {
    int inputVal = Serial.parseInt();
    while (Serial.available() > 0) {
      Serial.read();
    }
    if (inputVal >= 1000 && inputVal <= 4095) {
      ADC_raw = inputVal;
      
      // 1. Process Signal
      filteredADC = (ALPHA * ADC_raw) + ((1.0 - ALPHA) * filteredADC);

      // 2. Scale
      int M = map((int)filteredADC, ADC_dry, ADC_wet, 0, 100);
      int safeMoisture = constrain(M, 0, 100);

      // 3. Check Threshold Conditions
      if (safeMoisture < LOWER_THRESHOLD) {
        digitalWrite(RELAY_PIN, HIGH); // Pump ON
      } else if (safeMoisture > UPPER_THRESHOLD) {
        digitalWrite(RELAY_PIN, LOW);  // Pump OFF
      }

      // 4. Print Telemetry Once
      Serial.print("[NEW INPUT MATCHED] -> ");
      Serial.print("ADC_RAW:"); Serial.print(ADC_raw);
      Serial.print("\tFILTERED_ADC:"); Serial.print((int)filteredADC);
      Serial.print("\tMOISTURE_M:"); Serial.print(safeMoisture);
      Serial.print("%\tPUMP:"); Serial.println(digitalRead(RELAY_PIN) ? "ON_ACTUATED" : "OFF_IDLE");
    }
  }
}