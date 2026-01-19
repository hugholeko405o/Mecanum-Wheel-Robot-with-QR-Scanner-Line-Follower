void checkPhase() {
  if (loaded == 0) {
    if (incHum == 0) {
      if (incTemp == 1) {
        currentLine = currentLine + 1;
        if (currentLine == 7) {
          currentLine = 1;
        }

        if (placeTocheck == currentLine) {
          newPos1 = 143;
          newPos2 = 65;
          newPos3 = 5;
          updateServo();
          temperature = 1;
          humidity = 1;
          sendtoCam();
          for (int i = 0; i < 6; i = 1 + i) {
            newPos3 = newPos3 + 5;
            updateServo();
            delay(4000);
          }
        } else {
          temperature = 4;
          humidity = 1;
          sendtoWheels();
        }
      }
      if (incTemp == 2) {
        newPos3 = 7;
        updateServo();
        newPos1 = 10;
        newPos2 = 40;
        updateServo();
        temperature = 3;
        humidity = 1;
        sendtoWheels();
        //Wait for the robot to move
        delay(2000);

        temperature = 4;
        humidity = 1;
        sendtoWheels();

        loaded = 1;
      }
    } else if (incHum == 2) {
      bookPlace = incTemp + 3;
      Serial.println("book position");
      Serial.println(bookPlace);
      Serial.println("");
      temperature = 0;
      humidity = 1;
      sendtoCam();
      newPos3 = 30;
      updateServo();
      delay(200);
      temperature = 2;
      humidity = 1;
      sendtoWheels();
    }
  } else if (loaded == 1) {
    if (incHum == 0) {
      if (incTemp == 1) {
        currentLine = currentLine + 1;
        if (currentLine == 7) {
          currentLine = 1;
        }
        if (currentLine == bookPlace) {
          temperature = 2;
          humidity = 1;
          sendtoWheels();

        } else {
          temperature = 4;
          humidity = 1;
          delay(100);
          sendtoWheels();
        }
      } else if (incTemp == 2) {
        newPos1 = 143;
        newPos2 = 65;
        newPos3 = 30;
        updateServo();
        newPos1 = 110;
        newPos2 = 100;
        newPos3 = 45;
        updateServo();
        newPos1 = 90;
        newPos2 = 120;
        newPos3 = 60;
        updateServo();
        newPos1 = 70;
        newPos2 = 140;
        //newPos3 = 60;
        updateServo();
        newPos3 = 5;
        updateServo();
        newPos1 = 10;
        newPos2 = 40;
        //newPos3 = 5;
        updateServo();
        temperature = 3;
        humidity = 1;
        sendtoWheels();

        delay(200);
        temperature = 4;
        humidity = 1;
        sendtoWheels();
        loaded = 0;
        placeTocheck = placeTocheck + 1;
      }
    }
  }
  Serial.println("current Line");
  Serial.print(currentLine);
  Serial.println("");
}