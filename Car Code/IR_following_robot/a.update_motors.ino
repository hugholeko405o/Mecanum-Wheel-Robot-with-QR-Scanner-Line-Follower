
int getDirection1(float value) {
  int direction;
  if (value > 0) {
    direction = 1;
  } else if (value < 0 || value == 0) {
    direction = 0;
  }
  return direction;
}

int getDirection2(float value) {
  int direction;
  if (value < 0) {
    direction = 1;
  } else if (value > 0 || value == 0) {
    direction = 0;
  }
  return direction;
}


void update_motor() {

  //checkStatut();
  
  //Update values
  cosValue = cos(angle);
  sinValue = sin(angle);
  lf_PWM = abs(PwmLf * cosValue);
  rf_PWM = abs(PwmRf * sinValue);
  lr_PWM = abs(PwmLr * sinValue);
  rr_PWM = abs(PwmRr * cosValue);
  
  //Left Front Motor
  digitalWrite(MF_BI1, getDirection1(cosValue));
  digitalWrite(MF_BI2, getDirection2(cosValue));
  analogWrite(MF_PWMB, lf_PWM);

  // Right Front Motor
  digitalWrite(MF_AI1, getDirection1(sinValue));
  digitalWrite(MF_AI2, getDirection2(sinValue));
  analogWrite(MF_PWMA, rf_PWM);

  // Left Rear Motor
  digitalWrite(MR_BI1, getDirection1(sinValue));
  digitalWrite(MR_BI2, getDirection2(sinValue));
  analogWrite(MR_PWMB, lr_PWM);

  // Right Rear Motor
  digitalWrite(MR_AI1, getDirection1(cosValue));
  digitalWrite(MR_AI2, getDirection2(cosValue));
  analogWrite(MR_PWMA, rr_PWM);

  /*
  Serial.println(sinValue);
  Serial.println(cosValue);
  Serial.println(lf_PWM);
  Serial.println(rf_PWM);
  Serial.println(lr_PWM);
  Serial.println(rr_PWM);
  */
  delay(delayTrans);
  //stopMotor();
}

void stopMotor() {

  lf_PWM = 0;
  rf_PWM = 0;
  lr_PWM = 0;
  rr_PWM = 0;

  analogWrite(MF_PWMB, lf_PWM);
  analogWrite(MF_PWMA, rf_PWM);
  analogWrite(MR_PWMB, lr_PWM);
  analogWrite(MR_PWMA, rr_PWM);
  /*
  Serial.println(lf_PWM);
  Serial.println(rf_PWM);
  Serial.println(lr_PWM);
  Serial.println(rr_PWM);
  */
}

void rotate() {
  int turn1;
  int turn2;
  if (rot_Direction == 1) {
    turn1 = 1;
    turn2 = 0;
    lf_PWM = PwmLf;
    rf_PWM = PwmRf;
    lr_PWM = PwmLr;
    rr_PWM = PwmRr;
  } else if (rot_Direction == -1) {
    turn1 = 0;
    turn2 = 1;
    lf_PWM = PwmLf;
    rf_PWM = PwmRf;
    lr_PWM = PwmLr;
    rr_PWM = PwmRr;
  }
  
  digitalWrite(MF_AI1, turn1);
  digitalWrite(MF_AI2, turn2);
  digitalWrite(MF_BI1, turn2);
  digitalWrite(MF_BI2, turn1);
  digitalWrite(MR_BI1, turn2);
  digitalWrite(MR_BI2, turn1);
  digitalWrite(MR_AI1, turn1);
  digitalWrite(MR_AI2, turn2);
  analogWrite(MF_PWMB, lf_PWM);
  analogWrite(MF_PWMA, rf_PWM);
  analogWrite(MR_PWMB, lr_PWM);
  analogWrite(MR_PWMA, rr_PWM);

  /*
  Serial.println(lf_PWM);
  Serial.println(rf_PWM);
  Serial.println(lr_PWM);
  Serial.println(rr_PWM);
  */

  delay(delayRot);
  update_motor();
  //stopMotor();
}