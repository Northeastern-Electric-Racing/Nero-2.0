#ifndef SNAKECONTROLLER_H
#define SNAKECONTROLLER_H

#include "../models/telemetry.h"
#include "buttoncontroller.h"
#include <QObject>
#include <QtQml/qqmlregistration.h>

class SnakeController : public ButtonController {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  Q_PROPERTY(bool didStart READ didStart WRITE setDidStart NOTIFY
                 didStartChanged FINAL)
  Q_PROPERTY(int direction READ direction WRITE setDirection NOTIFY
                 directionChanged FINAL)
  Q_PROPERTY(bool gameOver READ gameOver WRITE setGameOver NOTIFY
                 gameOverChanged FINAL)
  Q_PROPERTY(int bestScore READ bestScore NOTIFY bestScoreChanged FINAL)

public:
  explicit SnakeController(Telemetry *telemetry, QObject *parent = nullptr);
  bool didStart() const;
  int direction() const;
  bool gameOver() const;
  int bestScore() const;

public slots:
  void enterButtonPressed() override;
  void upButtonPressed() override;
  void downButtonPressed() override;
  void rightButtonPressed() override;
  void leftButtonPressed() override;
  void saveScore(int);
  void setDidStart(bool);
  void setDirection(int);
  void setGameOver(bool);
  Q_INVOKABLE void resetGame();

signals:
  void didStartChanged();
  void directionChanged();
  void gameOverChanged();
  void bestScoreChanged();

private:
  Telemetry *m_telemetry;
  bool isSameOrOppositeDirection(int newDirection);
  bool m_didStart = false;
  int m_direction = 1;
  bool m_gameOver = true;
  int m_bestScore = 0;
};

#endif // SNAKECONTROLLER_H
