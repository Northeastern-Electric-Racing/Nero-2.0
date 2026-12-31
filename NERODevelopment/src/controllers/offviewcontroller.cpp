#include "offviewcontroller.h"
#include "../utils/data_type_names.h"
#include <QDebug>

OffViewController::OffViewController(Model *model, Telemetry *telemetry,
                                     QObject *parent)
    : ButtonController{model, parent} {
  for (const QString &topic :
       {EFUSE_SHUTDOWN_ENABLED, EFUSE_SHUTDOWN_FAULTED, EFUSE_MC_ENABLED,
        EFUSE_MC_FAULTED, BMS, IMD, BSPD, BOTS, INERTIA, CPBRB, TSMS, HVDINTRLK,
        HVCNCTR}) {
    telemetry->on(topic, [this](const QString &topic, float value) {
      m_heard[topic] = value;
      update();
    });
  }
  // Lists every step, OFF, before the car sends any
  update();
}

QVariantMap OffViewController::attributeStatus() const {
  return m_attributeStatus;
}
void OffViewController::setAttributeStatus(const QString &name, int status) {
  if (m_attributeStatus.value(name) != status) {
    qDebug() << "setting attribute status";
    m_attributeStatus[name] = status;
    emit attributeStatusChanged(m_attributeStatus);
  }
}

// Works out each step's status from the latest values. A topic not heard yet
// reads 0, which is OFF, since GOOD would hide missing data
void OffViewController::update() {
  // An eFuse's step is FAULTED once it trips, else GOOD while it's enabled
  const auto efuse = [this](const char *faulted, const char *enabled) {
    return static_cast<int>(
        m_heard.value(faulted) == 1   ? AttributeStatus::FAULTED
        : m_heard.value(enabled) == 1 ? AttributeStatus::GOOD
                                      : AttributeStatus::OFF);
  };
  setAttributeStatus(SHUTDOWN_EFUSE,
                     efuse(EFUSE_SHUTDOWN_FAULTED, EFUSE_SHUTDOWN_ENABLED));
  setAttributeStatus(MC_EFUSE, efuse(EFUSE_MC_FAULTED, EFUSE_MC_ENABLED));
  // The other steps send their status as its number
  for (const QString &step :
       {BMS, IMD, BSPD, BOTS, INERTIA, CPBRB, TSMS, HVDINTRLK, HVCNCTR}) {
    setAttributeStatus(step, static_cast<int>(m_heard.value(step)));
  }
}

int OffViewController::selectedFlowIndex() const { return m_selectedFlowIndex; }
void OffViewController::setSelectedFlowIndex(int index) {
  if (index != this->m_selectedFlowIndex) {
    this->m_selectedFlowIndex = index;
    emit selectedFlowIndexChanged();
  }
}

bool OffViewController::didSelect() const { return m_didSelect; }
void OffViewController::setDidSelect(bool didSelect) {
  if (didSelect != this->m_didSelect) {
    qDebug() << "did select";
    this->m_didSelect = didSelect;
    emit didSelectChanged();
  }
}

QString OffViewController::selectedName() const { return m_selectedName; }
void OffViewController::setSelectedName(QString name) {
  if (name != this->m_selectedName) {
    this->m_selectedName = name;
    emit this->selectedNameChanged();
  }
}

QString OffViewController::selectedDescription() const {
  return m_selectedDescription;
}
void OffViewController::setSelectedDescription(QString description) {
  if (description != this->m_selectedDescription) {
    this->m_selectedDescription = description;
    emit this->selectedDescriptionChanged();
  }
}

QString OffViewController::selectedUrl() const { return m_selectedUrl; }
void OffViewController::setSelectedUrl(QString url) {
  if (url != this->m_selectedUrl) {
    this->m_selectedUrl = url;
    emit this->selectedUrlChanged();
  }
}

void OffViewController::enterButtonPressed() {
  DescriptionInfo info =
      this->m_descriptionInfo->value(this->m_selectedFlowIndex);
  this->setSelectedName(info.name());
  this->setSelectedDescription(info.description());
  this->setSelectedUrl(info.url());
  this->setDidSelect(!this->m_didSelect);
}

void OffViewController::downButtonPressed() {
  if (this->m_selectedFlowIndex + 1 < this->m_attributeStatus.count()) {
    this->setSelectedFlowIndex(this->m_selectedFlowIndex + 1);
  }
}

void OffViewController::upButtonPressed() {
  if (this->m_selectedFlowIndex - 1 >= 0) {
    this->setSelectedFlowIndex(this->m_selectedFlowIndex - 1);
  }
}

void OffViewController::leftButtonPressed() {
  int half = this->m_attributeStatus.count() / 2;
  if (this->m_selectedFlowIndex - half >= 0) {
    this->setSelectedFlowIndex(this->m_selectedFlowIndex - half);
  }
}

void OffViewController::rightButtonPressed() {
  int half = this->m_attributeStatus.count() / 2;
  if (this->m_selectedFlowIndex + half < this->m_attributeStatus.count()) {
    this->setSelectedFlowIndex(this->m_selectedFlowIndex + half);
  }
}
