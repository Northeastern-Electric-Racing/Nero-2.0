#ifndef FAULT_NAMES_H
#define FAULT_NAMES_H

#include <QString>

struct FaultName {
  const char *topic;
  const char *name;
};

// Each fault topic Odyssey-Definitions defines, by the short name the Faults
// popup lists it under: the mock's where it names one, else the topic's words
inline constexpr FaultName FAULT_NAMES[] = {
    {"BMS/Faults/Critical/CCL_Enforce", "Charge limit enforced"},
    {"BMS/Faults/Critical/Cell_open_wire", "Cell open wire"},
    {"BMS/Faults/Critical/Cell_Voltage_High", "Cell voltage high"},
    {"BMS/Faults/Critical/Cell_Voltage_Low", "Cell voltage low"},
    {"BMS/Faults/Critical/Charging_Voltage_High", "Charging voltage high"},
    {"BMS/Faults/Critical/DCL_Enforce", "Discharge limit enforced"},
    {"BMS/Faults/Critical/High_die_temp", "High die temp"},
    {"BMS/Faults/Critical/Pack_too_hot", "Pack too hot"},
    {"BMS/Faults/Non-Critical/HV_Plate_Comms_Fault", "HV plate comms"},
    {"BMS/Faults/Non-Critical/Segment_Comms_fault", "Segment comms"},
    {"VCU/Faults/Critical/BMS_CAN_MONITOR_FAULT", "BMS CAN monitor"},
    {"VCU/Faults/Critical/CAN_INCOMING_FAULT", "CAN incoming fault"},
    {"VCU/Faults/Critical/CAN_OUTGOING_FAULT", "CAN outgoing fault"},
    {"VCU/Faults/Critical/LIGHTNING_CAN_MONITOR_FAULT",
     "Lightning CAN monitor"},
    {"VCU/Faults/Critical/PRECHARGE_FLOATING_FAULT", "Precharge floating"},
    {"VCU/Faults/Non-Critical/BSPD_PREFAULT", "BSPD pre-fault"},
    {"VCU/Faults/Non-Critical/IMU_ACCEL_FAULT", "IMU accel"},
    {"VCU/Faults/Non-Critical/IMU_GYRO_FAULT", "IMU gyro"},
    {"VCU/Faults/Non-Critical/LV_LOW_VOLTAGE_FAULT", "LV low voltage"},
    {"VCU/Faults/Non-Critical/ONBOARD_ACCEL_OPEN_CIRCUIT_FAULT",
     "Accel open circuit"},
    {"VCU/Faults/Non-Critical/ONBOARD_ACCEL_SHORT_CIRCUIT_FAULT",
     "Accel short circuit"},
    {"VCU/Faults/Non-Critical/ONBOARD_BRAKE_OPEN_CIRCUIT_FAULT",
     "Brake open circuit"},
    {"VCU/Faults/Non-Critical/ONBOARD_BRAKE_SHORT_CIRCUIT_FAULT",
     "Brake short circuit"},
    {"VCU/Faults/Non-Critical/ONBOARD_PEDAL_DIFFERENCE_FAULT",
     "Pedal difference"},
    {"VCU/Faults/Non-Critical/ONBOARD_TEMP_FAULT", "Onboard temp"},
    {"VCU/Faults/Non-Critical/RTDS_FAULT", "RTDS fault"},
};

// A fault's short name; a topic newer than the table reads its last segment
// with spaces for underscores
inline QString faultName(const QString &topic) {
  for (const FaultName &entry : FAULT_NAMES) {
    if (topic == QLatin1StringView(entry.topic))
      return QString::fromUtf8(entry.name);
  }
  return topic.section('/', -1).replace('_', ' ');
}

#endif // FAULT_NAMES_H
