#include "../src/controllers/homecontroller.h"
#include "../src/controllers/offviewcontroller.h"
#include "../src/models/raspberry_model.h"
#include "../src/utils/data_type_names.h"
#include <QSignalSpy>
#include <QTest>

// Feeds the Main module's objects the way the transport does, with no broker,
// window or QML engine
class tst_Main : public QObject {
  Q_OBJECT

  // Hands the model one message, as MqttClient and the WASM bridge do
  static void receive(RaspberryModel &model, const QString &topic,
                      const QList<float> &values) {
    serverdata::v2::ServerData data;
    data.setValues(values);
    model.receiveServerData(data, topic);
  }

private slots:
  // A reading reaches its page rounded, and announces the change once
  void readingReachesItsPage() {
    RaspberryModel model;
    HomeController home(&model);
    QSignalSpy speedChanged(&home, &HomeController::speedChanged);
    receive(model, MPH, {42.4f});
    QCOMPARE(home.speed(), 42);
    QCOMPARE(speedChanged.count(), 1);
  }

  // LV voltage reads 0 until its first message, then the value sent
  void lowVoltageBeforeFirstMessage() {
    RaspberryModel model;
    HomeController home(&model);
    QCOMPARE(home.lowVoltage(), 0.0f);
    receive(model, MPH, {1});
    QCOMPARE(home.lowVoltage(), 0.0f);
    receive(model, LVVOLTAGE, {12.5f});
    QCOMPARE(home.lowVoltage(), 12.5f);
  }

  // The Off page's selection stops on its last shutdown step
  void offPageSelectionStopsAtLastStep() {
    RaspberryModel model;
    OffViewController offPage(&model);
    receive(model, MPH, {0});
    const int lastStep = offPage.attributeStatus().count() - 1;
    QCOMPARE(lastStep, 10);
    for (int press = 0; press < 20; ++press)
      offPage.downButtonPressed();
    QCOMPARE(offPage.selectedFlowIndex(), lastStep);
    // A right press moves half the steps on, and not past the last one
    OffViewController fromSecondStep(&model);
    receive(model, MPH, {0});
    fromSecondStep.downButtonPressed();
    for (int press = 0; press < 3; ++press)
      fromSecondStep.rightButtonPressed();
    QCOMPARE(fromSecondStep.selectedFlowIndex(), 6);
  }

  // A message with no values leaves its reading missing and announces no value
  void messageWithNoValues() {
    RaspberryModel model;
    HomeController home(&model);
    QSignalSpy topicReceived(&model, &Model::topicReceived);
    receive(model, MPH, {});
    QVERIFY(!model.getMph());
    QCOMPARE(home.speed(), 0);
    QCOMPARE(topicReceived.count(), 0);
  }
};

QTEST_GUILESS_MAIN(tst_Main)
#include "tst_main.moc"
