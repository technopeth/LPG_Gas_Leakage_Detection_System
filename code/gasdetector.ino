#include <WiFi.h>
#include <MySQL_Connection.h>
#include <MySQL_Cursor.h>

// WiFi details
const char* ssid = "motorola edge 50 pro_3285";
const char* password = "technopeth";

// MySQL server details
IPAddress server_addr(192, 168, 35, 85); 
char user[] = "root";           
char password_db[] = "technopeth";
char database[] = "trafficsafety";

// Motor control pins
#define MOTOR_ENA 32  
#define MOTOR_IN1 26  
#define MOTOR_IN2 27  


WiFiClient client;
MySQL_Connection conn((Client *)&client);

void setup() {
  Serial.begin(115200);
  delay(1000);

 
  pinMode(MOTOR_ENA, OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

 
  stopMotor();

  
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");

  // Connect to MySQL server
  Serial.print("Connecting to MySQL server...");
  if (conn.connect(server_addr, 3306, user, password_db)) {
    Serial.println("\nConnected to MySQL");
  } else {
    Serial.println("\nConnection failed.");
    return;
  }
}

void loop() {
  
  char query[] = "SELECT danger_level, speed_limit FROM AreaDetails WHERE area_name = 'Downtown'";
  MySQL_Cursor *cur = new MySQL_Cursor(&conn);

  // Execute the query
  cur->execute(query);
  column_names *cols = cur->get_columns();

  // print the danger level and speed limit
  row_values *row = cur->get_next_row();
  if (row) {
    String danger_level = row->values[0]; // Danger level
    int speed_limit = atoi(row->values[1]); // Speed limit
    Serial.print("Danger Level: ");
    Serial.println(danger_level);
    Serial.print("Speed Limit: ");
    Serial.println(speed_limit);

    
    controlMotor(danger_level, speed_limit);
  }

  delete cur;
  delay(5000); 
}

void controlMotor(String danger_level, int speed_limit) {
  int pwm_value = map(speed_limit, 0, 100, 0, 255); // Map speed limit to PWM value 
  if (danger_level == "High") {
    pwm_value = pwm_value * 0.5; // Reduce speed by 50% for high danger
  } else if (danger_level == "Medium") {
    pwm_value = pwm_value * 0.75; // Reduce speed by 25% for medium danger
  }

  Serial.print("Setting motor speed to PWM value: ");
  Serial.println(pwm_value);

  // Run motor
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_ENA, pwm_value);
}

void stopMotor() {
  digitalWrite(MOTOR_IN1, LOW);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_ENA,0);
}