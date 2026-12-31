#ifndef BUTTONCONTROLLER_H
#define BUTTONCONTROLLER_H

#include "buttons.h"
#include <QObject>

class ButtonController : public QObject {
  Q_OBJECT
public:
  explicit ButtonController(QObject *parent = nullptr);

  Q_INVOKABLE void press(Buttons::Button button);

public slots:
  virtual void enterButtonPressed();
  virtual void upButtonPressed();
  virtual void downButtonPressed();
  virtual void rightButtonPressed();
  virtual void leftButtonPressed();
};

#endif // BUTTONCONTROLLER_H
