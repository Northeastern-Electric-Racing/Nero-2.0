#include "../src/controllers/homecontroller.h"
#include "../src/controllers/offviewcontroller.h"
#include "../src/models/raspberry_model.h"
#include "../src/models/telemetry.h"
#include "../src/utils/data_type_names.h"
#include <QSignalSpy>
#include <QTest>
#include <serverdata.qpb.h>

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
  // A value reaches the handlers of its topic and of its family, and no other
  void telemetryRoutesByTopicAndFamily() {
    Telemetry telemetry;
    QStringList heard;
    const Telemetry::Handler note = [&heard](const QString &topic,
                                             float value) {
      heard << topic + '=' + QString::number(value);
    };
    telemetry.on(MPH, note);
    telemetry.on("BMS/Faults/Critical/#", note);
    telemetry.deliver(MPH, 7);
    telemetry.deliver("BMS/Faults/Critical/Pack_Too_High", 1);
    telemetry.deliver(LVVOLTAGE, 12);
    QCOMPARE(heard, QStringList({"VCU/CarState/speed=7",
                                 "BMS/Faults/Critical/Pack_Too_High=1"}));
    QCOMPARE(telemetry.keys().size(), 2);
  }

  // A ServerData message is decoded once, and one with no values is dropped
  void telemetryDecodesServerData() {
    Telemetry telemetry;
    QList<float> heard;
    telemetry.on(MPH,
                 [&heard](const QString &, float value) { heard << value; });
    QProtobufSerializer serializer;
    serverdata::v2::ServerData data;
    telemetry.receive(MPH, data.serialize(&serializer));
    data.setValues({42.5f, 1});
    telemetry.receive(MPH, data.serialize(&serializer));
    QCOMPARE(heard, QList<float>({42.5f}));
  }

  // A value sent out is announced once for the transport to publish
  void telemetryAnnouncesWhatIsSent() {
    Telemetry telemetry;
    QSignalSpy sent(&telemetry, &Telemetry::sent);
    telemetry.send(BUTTONID, 5);
    QCOMPARE(sent.count(), 1);
    QCOMPARE(sent.first().at(0).toString(), QString(BUTTONID));
    QCOMPARE(sent.first().at(1).toFloat(), 5.0f);
  }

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
