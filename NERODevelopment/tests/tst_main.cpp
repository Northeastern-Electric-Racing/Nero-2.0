#include "../src/controllers/buttons.h"
#include "../src/controllers/headercontroller.h"
#include "../src/controllers/homecontroller.h"
#include "../src/controllers/offviewcontroller.h"
#include "../src/controllers/vcu.h"
#include "../src/models/car.h"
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
    telemetry.deliver("BMS/Faults/Critical/a/b", 1);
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

  // The mirror follows the VCU's own topics with no model between them
  void vcuMirrorsWhatTheVcuSends() {
    Telemetry telemetry;
    Vcu vcu(&telemetry);
    QVERIFY(vcu.homeMenu());
    telemetry.deliver(HOMEBUTTON, 0);
    telemetry.deliver(MODEINDEX, 3);
    telemetry.deliver(TSMS, 1);
    QVERIFY(!vcu.homeMenu());
    QCOMPARE(vcu.navIndex(), 3);
    QVERIFY(vcu.tsOn());
  }

  // A press from the wheel is announced, and one from the keyboard goes out
  void buttonsHearAndSendPresses() {
    Telemetry telemetry;
    Buttons buttons(&telemetry);
    QSignalSpy pressed(&buttons, &Buttons::pressed);
    QSignalSpy sent(&telemetry, &Telemetry::sent);
    telemetry.deliver(BUTTONID, Buttons::Enter);
    telemetry.deliver(BUTTONID, 99);
    QCOMPARE(pressed.count(), 1);
    buttons.press(Buttons::Right);
    QCOMPARE(sent.count(), 1);
    QCOMPARE(sent.first().at(1).toFloat(), float(Buttons::Right));
  }

  // A fault lists under its family's severity, clears at 0, and the BMS's
  // summary topic is not a fault
  void faultsListByFamily() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    HeaderController header(&model, &telemetry);
    QSignalSpy raised(&header, &HeaderController::criticalFaultRaised);
    telemetry.deliver("BMS/Faults/Critical/Pack_too_hot", 1);
    telemetry.deliver("VCU/Faults/Non-Critical/BSPD_PREFAULT", 1);
    telemetry.deliver("BMS/Faults/Critically_Faulted", 1);
    QCOMPARE(raised.count(), 1);
    QCOMPARE(header.criticalCount(), 1);
    QCOMPARE(header.warningCount(), 1);
    telemetry.deliver("BMS/Faults/Critical/Pack_too_hot", 0);
    QCOMPARE(header.criticalCount(), 0);
  }

  // One topic reaches both objects that registered it
  void oneTopicReachesTwoObjects() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    HomeController home(&model);
    Vcu vcu(&telemetry);
    telemetry.deliver(TSMS, 1);
    QVERIFY(vcu.tsOn());
    QVERIFY(home.status());
  }

  // MQTT subscribes to what the objects registered, and to nothing else
  void keysAreWhatTheObjectsRegistered() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    Vcu vcu(&telemetry);
    Buttons buttons(&telemetry);
    HeaderController header(&model, &telemetry);
    const QStringList keys = telemetry.keys();
    QCOMPARE(keys.size(), 35);
    for (const QString &key :
         {MPH, LVVOLTAGE, HVCNCTR, MODEINDEX, FUNCTIONALSTATE, BUTTONID})
      QVERIFY2(keys.contains(key), qPrintable(key));
    QVERIFY(keys.contains("VCU/Faults/Non-Critical/#"));
  }

  // A reading reaches its page rounded, and announces the change once
  void readingReachesItsPage() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    HomeController home(&model);
    QSignalSpy speedChanged(&home, &HomeController::speedChanged);
    telemetry.deliver(MPH, 42.4f);
    QCOMPARE(home.speed(), 42);
    QCOMPARE(speedChanged.count(), 1);
  }

  // LV voltage reads 0 until its first message, then the value sent
  void lowVoltageBeforeFirstMessage() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    HomeController home(&model);
    QCOMPARE(home.lowVoltage(), 0.0f);
    telemetry.deliver(MPH, 1);
    QCOMPARE(home.lowVoltage(), 0.0f);
    telemetry.deliver(LVVOLTAGE, 12.5f);
    QCOMPARE(home.lowVoltage(), 12.5f);
  }

  // A reading is NaN until its first message, then reaches Car converted, and
  // announces a change once
  void carHoldsEachReadingOnce() {
    Telemetry telemetry;
    Car car(&telemetry);
    QSignalSpy speedChanged(&car, &Car::speedChanged);
    QVERIFY(qIsNaN(car.speed()));
    QVERIFY(qIsNaN(car.topSpeed()));
    telemetry.deliver(MPH, 42.4f);
    telemetry.deliver(MPH, 41.6f);
    telemetry.deliver(STATEOFCHARGE, 0.575f);
    telemetry.deliver(LVVOLTAGE, 24.6f);
    telemetry.deliver(DIRECTION, 0);
    QCOMPARE(car.speed(), 42.0);
    QCOMPARE(speedChanged.count(), 1);
    QCOMPARE(car.stateOfCharge(), 58.0);
    QCOMPARE(car.lowVoltage(), double(24.6f));
    QVERIFY(car.reverse());
    QVERIFY(qIsNaN(car.motorTemp()));
  }

  // Power share is the current over DCL, or over CCL while regenerating, and
  // the maxima keep the most seen, regen never counting as drawn
  void carDerivesShareAndMaxima() {
    Telemetry telemetry;
    Car car(&telemetry);
    telemetry.deliver(CURRENT, -30);
    QVERIFY(qIsNaN(car.powerShare()));
    QCOMPARE(car.maxDraw(), 0.0);
    telemetry.deliver(CCL, -60);
    QCOMPARE(car.powerShare(), -0.5);
    telemetry.deliver(DCL, 150);
    telemetry.deliver(CURRENT, 75);
    telemetry.deliver(CURRENT, 300);
    telemetry.deliver(CURRENT, 15);
    QCOMPARE(car.powerShare(), 0.1);
    QCOMPARE(car.maxDraw(), 300.0);
    telemetry.deliver(MPH, 50);
    telemetry.deliver(MPH, 20);
    QCOMPARE(car.topSpeed(), 50.0);
  }

  // A page shows a reading with its unit, and "– –" until it's heard
  void carTextShowsMissingReadings() {
    QCOMPARE(Car::text(qQNaN(), "°"), QString("– –"));
    QCOMPARE(Car::text(62, "°"), QString("62°"));
    QCOMPARE(Car::text(24.6f, " V", 1), QString("24.6 V"));
    QCOMPARE(Car::text(149.7), QString("150"));
    QCOMPARE(Car::text(-0.3), QString("0"));
    QCOMPARE(Car::text(-0.04, " V", 1), QString("0.0 V"));
  }

  // The Off page's selection stops on its last shutdown step
  void offPageSelectionStopsAtLastStep() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    OffViewController offPage(&model);
    telemetry.deliver(MPH, 0);
    const int lastStep = offPage.attributeStatus().count() - 1;
    QCOMPARE(lastStep, 10);
    for (int press = 0; press < 20; ++press)
      offPage.downButtonPressed();
    QCOMPARE(offPage.selectedFlowIndex(), lastStep);
    // A right press moves half the steps on, and not past the last one
    OffViewController fromSecondStep(&model);
    telemetry.deliver(MPH, 0);
    fromSecondStep.downButtonPressed();
    for (int press = 0; press < 3; ++press)
      fromSecondStep.rightButtonPressed();
    QCOMPARE(fromSecondStep.selectedFlowIndex(), 6);
  }

  // A message with no values leaves the reading as it was
  void messageWithNoValues() {
    Telemetry telemetry;
    RaspberryModel model(&telemetry);
    HomeController home(&model);
    telemetry.deliver(MPH, 30);
    QProtobufSerializer serializer;
    telemetry.receive(MPH, serverdata::v2::ServerData().serialize(&serializer));
    QCOMPARE(home.speed(), 30);
  }
};

QTEST_GUILESS_MAIN(tst_Main)
#include "tst_main.moc"
