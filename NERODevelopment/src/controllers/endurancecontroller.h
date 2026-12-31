#ifndef ENDURANCECONTROLLER_H
#define ENDURANCECONTROLLER_H

#include "buttoncontroller.h"
#include <QElapsedTimer>
#include <QObject>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

/**
 * @brief The EnduranceController class
 * Controller for the endurance view
 */
class EnduranceController : public ButtonController {
  Q_OBJECT
  QML_ELEMENT
  QML_SINGLETON
  QML_UNCREATABLE("Set by main.cpp")
  Q_PROPERTY(int currentTime READ currentTime WRITE setCurrentTime NOTIFY
                 currentTimeChanged)
  Q_PROPERTY(int fastestTime READ fastestTime WRITE setFastestTime NOTIFY
                 fastestTimeChanged)
  Q_PROPERTY(
      int lastTime READ lastTime WRITE setLastTime NOTIFY lastTimeChanged)

public:
  explicit EnduranceController(Model *model, QObject *parent = nullptr);
  int currentTime() const;
  int fastestTime() const;
  int lastTime() const;

signals:
  void currentTimeChanged(int);
  void fastestTimeChanged(int);
  void lastTimeChanged(int);

public slots:
  void setCurrentTime(int);
  void setFastestTime(int);
  void setLastTime(int);

  void enterButtonPressed() override;
  void updateCurrentTime();

private:
  int m_currentTime = 0;
  int m_fastestTime = 0;
  int m_lastTime = 0;
  bool m_timerRunning = false;
  QElapsedTimer m_timer;
  QTimer *m_updateTimer;
};

#endif // ENDURANCECONTROLLER_H
