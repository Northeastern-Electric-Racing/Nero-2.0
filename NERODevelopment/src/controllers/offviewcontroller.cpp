#include "offviewcontroller.h"
#include "../utils/data_type_names.h"
#include <QDebug>

OffViewController::OffViewController(Model *model, QObject *parent)
    : ButtonController{model, parent}, m_packTemp(0.0), m_motorTemp(0.0),
      m_stateOfCharge(0.0) {
  connect(m_model, &Model::onCurrentDataChange, this,
          &OffViewController::update);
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

void OffViewController::update() {
  std::optional<float> shutdownFaulted =
      this->m_model->getById(EFUSE_SHUTDOWN_FAULTED);
  std::optional<float> shutdownEnabled =
      this->m_model->getById(EFUSE_SHUTDOWN_ENABLED);
  if (shutdownFaulted && *shutdownFaulted == 1) {
    setAttributeStatus(SHUTDOWN_EFUSE,
                       static_cast<int>(AttributeStatus::FAULTED));
  } else if (shutdownEnabled && *shutdownEnabled == 1) {
    setAttributeStatus(SHUTDOWN_EFUSE, static_cast<int>(AttributeStatus::GOOD));
  } else {
    setAttributeStatus(SHUTDOWN_EFUSE, static_cast<int>(AttributeStatus::OFF));
  }

  std::optional<float> mcFaulted = this->m_model->getById(EFUSE_MC_FAULTED);
  std::optional<float> mcEnabled = this->m_model->getById(EFUSE_MC_ENABLED);
  if (mcFaulted && *mcFaulted == 1) {
    setAttributeStatus(MC_EFUSE, static_cast<int>(AttributeStatus::FAULTED));
  } else if (mcEnabled && *mcEnabled == 1) {
    setAttributeStatus(MC_EFUSE, static_cast<int>(AttributeStatus::GOOD));
  } else {
    setAttributeStatus(MC_EFUSE, static_cast<int>(AttributeStatus::OFF));
  }

  for (const QString &attributeName :
       {BMS, IMD, BSPD, BOTS, INERTIA, CPBRB, TSMS, HVDINTRLK, HVCNCTR}) {
    std::optional<float> value = this->m_model->getById(attributeName);
    if (value) {
      setAttributeStatus(
          attributeName,
          static_cast<int>(this->mapFloatToAttributeStatus(*value)));
    } else {
      // A step with no status yet shows OFF, since GOOD would hide missing data
      setAttributeStatus(attributeName, static_cast<int>(AttributeStatus::OFF));
    }
  }
  // Skip values that haven't arrived yet, since reading one aborts Debug builds
  std::optional<float> packTemp = m_model->getPackTemp();
  std::optional<float> motorTemp = m_model->getMotorTemp();
  std::optional<float> stateOfCharge = m_model->getStateOfCharge();
  if (packTemp) {
    setPackTemp(*packTemp);
  }
  if (motorTemp) {
    setMotorTemp(*motorTemp);
  }
  if (stateOfCharge) {
    setStateOfCharge(*stateOfCharge);
  }
}

AttributeStatus OffViewController::mapFloatToAttributeStatus(float value) {
  return AttributeStatus(int(value));
}

float OffViewController::packTemp() const { return m_packTemp; }
void OffViewController::setPackTemp(float degrees) {
  if (degrees != m_packTemp) {
    m_packTemp = degrees;
    emit packTempChanged(degrees);
  }
}

float OffViewController::motorTemp() const { return m_motorTemp; }
void OffViewController::setMotorTemp(float temp) {
  if (temp != m_motorTemp) {
    m_motorTemp = temp;
    emit motorTempChanged(temp);
  }
}

float OffViewController::stateOfCharge() const { return m_stateOfCharge; }
void OffViewController::setStateOfCharge(float charge) {
  if (charge != m_stateOfCharge) {
    m_stateOfCharge = charge;
    emit stateOfChargeChanged(charge);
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
