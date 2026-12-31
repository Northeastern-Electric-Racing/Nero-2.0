// Copyright (C) 2021 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only

#include "app_environment.h"
#include "controllers/buttons.h"
#include "controllers/doomcontroller.h"
#include "controllers/endurancecontroller.h"
#include "controllers/flappybirdcontroller.h"
#include "controllers/game2048controller.h"
#include "controllers/headercontroller.h"
#include "controllers/homecontroller.h"
#include "controllers/offviewcontroller.h"
#include "controllers/snakecontroller.h"
#include "controllers/speedcontroller.h"
#include "controllers/vcu.h"
#include "import_qml_plugins.h"
#include "models/car.h"
#include "models/raspberry_model.h"
#include "models/telemetry.h"
#include "models/transport.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[]) {
  set_qt_environment();

  QGuiApplication app(argc, argv);
  QGuiApplication::setOrganizationName("NER");
  QGuiApplication::setApplicationName("NERO");
  QGuiApplication::setApplicationVersion("2.0");

  // The one way in and out; each object below registers the topics it reads
  Telemetry telemetry;
  RaspberryModel raspberryModel(&telemetry);
  Model *model = &raspberryModel;
  Car car(&telemetry);

  HomeController homeController(model);
  HeaderController headerController(model, &telemetry);
  OffViewController offViewController(model);
  Vcu vcu(&telemetry);
  Buttons buttons(&telemetry);
  FlappyBirdController flappyBirdController(model);
  SnakeController snakeController(model);
  DoomController doomController;
  Game2048Controller game2048Controller(model);
  EnduranceController enduranceController(model);
  SpeedController speedController(model);

  // Every topic is registered now, so the transport knows what to subscribe to
  startTransport(&telemetry);

  // After the controllers, so QML is torn down first when EXIT quits
  QQmlApplicationEngine engine;

  // Register DOOM's custom image provider with the QML engine.
  // Unlike other controllers which just expose properties/methods to QML,
  // DOOM renders frames to a raw pixel buffer that needs to be served to
  // QML as an image. QQuickImageProvider lets QML load frames via:
  //   Image { source: "image://doom/frame?" + frameCounter }
  // The "doom" string here is the provider ID that maps to that URI scheme.
  // This must be registered BEFORE engine.loadFromModule() so the QML
  // engine can resolve "image://doom/..." when DoomView.qml is loaded.
  engine.addImageProvider("doom", doomController.createImageProvider());

  // Give QML each object as a typed singleton of the Main module, so
  // qmllint and qmlcachegen check its use, before loadFromModule reads one
  engine.setExternalSingletonInstance("Main", "Car", &car);
  engine.setExternalSingletonInstance("Main", "Vcu", &vcu);
  engine.setExternalSingletonInstance("Main", "Buttons", &buttons);
  engine.setExternalSingletonInstance("Main", "HeaderController",
                                      &headerController);
  engine.setExternalSingletonInstance("Main", "HomeController",
                                      &homeController);
  engine.setExternalSingletonInstance("Main", "OffViewController",
                                      &offViewController);
  engine.setExternalSingletonInstance("Main", "SpeedController",
                                      &speedController);
  engine.setExternalSingletonInstance("Main", "EnduranceController",
                                      &enduranceController);
  engine.setExternalSingletonInstance("Main", "FlappyBirdController",
                                      &flappyBirdController);
  engine.setExternalSingletonInstance("Main", "SnakeController",
                                      &snakeController);
  engine.setExternalSingletonInstance("Main", "Game2048Controller",
                                      &game2048Controller);
  engine.setExternalSingletonInstance("Main", "DoomController",
                                      &doomController);

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
  engine.loadFromModule("content", "App");

  return app.exec();
}
