#include "buttoncontroller.h"

ButtonController::ButtonController(QObject *parent) : QObject{parent} {}

void ButtonController::press(Buttons::Button button) {
  switch (button) {
  case Buttons::Enter:
    enterButtonPressed();
    break;
  case Buttons::UpRegen:
    upButtonPressed();
    break;
  case Buttons::DownRegen:
    downButtonPressed();
    break;
  case Buttons::Left:
    leftButtonPressed();
    break;
  case Buttons::Right:
    rightButtonPressed();
    break;
  default:
    break;
  }
}

void ButtonController::enterButtonPressed() {}

void ButtonController::downButtonPressed() {}

void ButtonController::upButtonPressed() {}

void ButtonController::leftButtonPressed() {}

void ButtonController::rightButtonPressed() {}
