void movetoStart() {
  newPos1 = 10;

  updateServo();
  delay(500);
  newPos2 = 40;
  updateServo();
  delay(500);
  newPos3 = 5;
  updateServo();
  delay(500);
}

void goLoop() {


  if (turn == 0) {

    newPos1 = 10;
    //newPos2 = 60;
    newPos3 = 5;
    updateServo();
    turn = 1;
  } else if (turn == 1) {
    newPos1 = 140;
    //newPos2 = 75;
    newPos3 = 40;
    updateServo();
    turn = 0;
  }
}

void updateServo() {
  //Update the first servo
  for (int pos = pos1; pos < newPos1; pos += 1) {
    myservo1.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);
  }

  for (int pos = pos1; pos > newPos1; pos = pos - 1) {
    myservo1.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);
  }

  //Update the second servo
  for (int pos = pos2; pos < newPos2; pos += 1) {
    myservo2.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);
  }
  for (int pos = pos2; pos > newPos2; pos = pos - 1) {
    myservo2.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);
  }

  //Update the third servo
  for (int pos = pos3; pos < newPos3; pos += 1) {
    myservo3.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);
  }
  for (int pos = pos3; pos > newPos3; pos = pos - 1) {
    myservo3.write(pos);  // tell servo to go to position in variable 'pos'
    delay(15);
  }

  //Update the position
  pos1 = newPos1;
  pos2 = newPos2;
  pos3 = newPos3;
}