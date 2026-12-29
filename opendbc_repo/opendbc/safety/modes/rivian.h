#ifndef SAFETY_MODES_RIVIAN_H
#define SAFETY_MODES_RIVIAN_H

#include "opendbc/safety/declarations.h"

static uint8_t rivian_get_counter(const CANPacket_t *msg) {
  // Signal: ESP_Status_Counter, VDM_PropStatus_Counter, VDM_AdasStatus_Counter
  return msg->data[1] & 0xFU;
}

static uint32_t rivian_get_checksum(const CANPacket_t *msg) {
  return msg->data[0];
}

static uint8_t rivian_checksum(const CANPacket_t *msg, uint8_t poly, uint8_t xor_output) {
  uint32_t len = GET_LEN(msg);

  uint8_t crc = 0;
  // Skip the checksum byte
  for (uint32_t i = 1U; i < len; i++) {
    crc = crc8_update(crc, msg->data[i], poly);
  }
  return crc ^ xor_output;
}

static uint32_t rivian_compute_checksum(const CANPacket_t *msg) {
  uint8_t chksum = 0;
  if (msg->addr == 0x208U) {
    chksum = rivian_checksum(msg, 0x1D, 0xB1);
  }
  if (msg->addr == 0x150U) {
    chksum = rivian_checksum(msg, 0x1D, 0x9A);
  }
  if (msg->addr == 0x162U) {
    chksum = rivian_checksum(msg, 0x1D, 0xD1);
  }
  if (msg->addr == 0x380U) {
    chksum = rivian_checksum(msg, 0x1D, 0x1E);
  }
  if (msg->addr == 0x38FU) {
    chksum = rivian_checksum(msg, 0x1D, 0x37);
  }
  if (msg->addr == 0x100U) {
    chksum = rivian_checksum(msg, 0x1D, 0x5F);
  }
  return chksum;
}

static uint8_t rivian_prev_user_adas_request = 0U;
// "Use enhanced Rivian MADS" setting. Off, MADS here is stock: no stalk MADS toggle.
static bool rivian_enhanced_mads = false;
// Extended torque limits: the driver picked a steering tune other than Stock (Advanced Controls). Only a truck on
// torque control can have it; with the angle channel it is ignored and the torque limits stay stock.
static bool rivian_extended_torque = false;

static bool rivian_get_quality_flag_valid(const CANPacket_t *msg) {
  bool valid = false;
  if (msg->addr == 0x208U) {
    valid = ((msg->data[3] >> 3) & 0x3U) == 0x1U;  // ESP_Vehicle_Speed_Q
  }
  if (msg->addr == 0x150U) {
    valid = (msg->data[1] >> 6) == 0x1U;  // VDM_VehicleSpeedQ
  }
  if (msg->addr == 0x38FU) {
    valid = ((msg->data[2] >> 5) & 0x3U) == 0x1U;  // iBESP2_BrakePedalApplied_Q
  }
  return valid;
}

static void rivian_rx_hook(const CANPacket_t *msg) {
  // Vehicle speed
  if (msg_matches(msg, 0x208U, 0U)) {
    float speed = (float)GET_BYTES_BE(msg, 6, 2) * 0.01f;
    safety.vehicle_moving = speed > 0.0f;
    UPDATE_VEHICLE_SPEED(speed * KPH_TO_MS);
  }

  // Gas pressed and second speed source for variable torque limit
  if (msg_matches(msg, 0x150U, 0U)) {
    safety.gas_pressed = (msg->data[3] | (msg->data[4] & 0xC0U)) != 0U;

    // Disable controls if speeds from VDM and ESP ECUs are too far apart.
    float vdm_speed = (float)GET_BYTES_BE(msg, 5, 2) * 0.01f * KPH_TO_MS;
    speed_mismatch_check(vdm_speed);
  }

  // VDM_AdasSts: stalk position: used to manage MADS lateral state
  if (msg_matches(msg, 0x162U, 0U) && rivian_enhanced_mads) {
    const uint8_t user_adas_request = msg->data[7] & 0x7U;

    // UP_1 (value 1) is the MADS toggle gesture. Drive mads_button_press so
    // the panda MADS state machine can grant controls_allowed_lateral for Mode B
    // without requiring ACC to be active.
    // Only count it when stock ACC is NOT engaged: with ACC active python treats UP_1
    // as cancel-only (no MADS toggle), so counting it here desyncs the two MADS state
    // machines (panda-ON/python-OFF), and once the heartbeat-mismatch exit fires, the
    // next real engage can be revoked mid-stream: the rejected 0x110 frames put
    // counter gaps on the bus and the EPAS faults with AngleControlCntr (route
    // c17ea97dc5472650/00000006 seg 3). While ACC is engaged, lateral is already
    // granted via op_controls_allowed, so no capability is lost.
    safety.mads_button_press = ((user_adas_request == 1U) && !safety.cruise_engaged_prev) ? MADS_BUTTON_PRESSED : MADS_BUTTON_NOT_PRESSED;

    // UP_2 (value 2, past detent): do not force-disengage here. Python suppresses
    // pcmEnable via altButton2 to prevent unintended MADS engagement from disengaged.
    // Forcing mads_exit_controls() would clear controls_allowed_lateral while Python
    // MADS stays active, causing a lateral mismatch and immediate red screen.

    rivian_prev_user_adas_request = user_adas_request;
  }

  // Driver torque
  if (msg_matches(msg, 0x380U, 0U)) {
    int torque_driver_new = from_offset(GET_BYTES_BE(msg, 2, 2) >> 4, 2050);
    update_sample(&safety.torque_driver, torque_driver_new);
  }

  // Measured steering angle from EPAS (EPAS_AdasStatus)
  if (msg_matches(msg, 0x390U, 0U)) {
    // EPAS_InternalSas: 47|14@0+ (0.1,-819.2) deg
    // Stored as degrees * 10 to match angle_deg_to_can
    int angle_meas_new = ((msg->data[5] << 6) | (msg->data[6] >> 2)) - 8192U;
    update_sample(&safety.angle_meas, angle_meas_new);
  }

  // Brake pressed
  if (msg_matches(msg, 0x38fU, 0U)) {
    safety.brake_pressed = GET_BIT(msg, 23U);
  }

  // Cruise state. safety.h runs mads_state_update() on every RX, so controls_allowed_lateral
  // follows this message without anything here.
  // acc_main_on is left false: lateral is not tied to ACC state, allowing Mode B
  // (MADS active without ACC) to work correctly for Keep Active / Pause modes.
  if (msg_matches(msg, 0x100U, 2U)) {
    const uint8_t feature_status = msg->data[2] >> 5U;
    pcm_cruise_check(feature_status == 1U);
  }
}

static bool rivian_tx_hook(const CANPacket_t *msg) {
  const AngleSteeringLimits RIVIAN_ANGLE_STEERING_LIMITS = {
    .max_angle = 5000,  // 500 deg
    .angle_deg_to_can = 10,
    .frequency = 100U,
  };

  const AngleSteeringParams RIVIAN_ANGLE_STEERING_PARAMS = {
    .slip_factor = -0.0005445721739802007,
    .steer_ratio = 15.2,
    .wheelbase = 3.08,
  };

  const TorqueSteeringLimits RIVIAN_STEERING_LIMITS = {
    .max_torque = 385,
    .dynamic_max_torque = true,
    // 3-point envelope around the carcontroller's 4-point lookup
    // ([9,13,25,27]->[385,350,295,275]). Safety must permit anything the software
    // may send: this curve sits >= software at every speed (verified 9-27 m/s).
    .max_torque_lookup = {
      {9.f, 25.f, 27.f},
      {385.0f, 295.0f, 275.0f},
    },
    .max_rate_up = 3,
    .max_rate_down = 5,
    .max_rt_delta = 125,
    .driver_torque_multiplier = 2,
    .driver_torque_allowance = 100,
    .type = TorqueDriverLimited,
    // 2-frame blip: openpilot sends torque=0 and steer_req=0; panda holds last torque for rate limit
    .min_valid_request_frames = 89,
    .max_invalid_request_frames = 2,
    .min_valid_request_rt_interval = 810000,  // 810ms min between blips
    .has_steer_req_tolerance = true,
  };

  // The ceiling of the driver-selectable steering tunes, only with the extended torque flag. openpilot keeps every
  // tune at or below the carcontroller lookup [9,13,25,27]->[440,420,325,305] with rates up 4 / down 7 (steer_tune.py).
  // A flat 440 below 13 m/s covers the 9 m/s point (440) and the 13 m/s point (420), then it tracks the highway points
  // exactly: >= software at every speed. Panda lookups are fixed at 3 points. Everything else matches the stock limits.
  const TorqueSteeringLimits RIVIAN_EXTENDED_STEERING_LIMITS = {
    .max_torque = 440,
    .dynamic_max_torque = true,
    .max_torque_lookup = {
      {13.f, 25.f, 27.f},
      {440.0f, 325.0f, 305.0f},
    },
    .max_rate_up = 4,
    .max_rate_down = 7,
    .max_rt_delta = 125,
    .driver_torque_multiplier = 2,
    .driver_torque_allowance = 100,
    .type = TorqueDriverLimited,
    .min_valid_request_frames = 89,
    .max_invalid_request_frames = 2,
    .min_valid_request_rt_interval = 810000,
    .has_steer_req_tolerance = true,
  };

  const LongitudinalLimits RIVIAN_LONG_LIMITS = {
    .max_accel = 200,
    .min_accel = -350,
    .inactive_accel = 0,
  };

  bool tx = true;

  // Angle steering control
  if (msg_matches(msg, 0x110U, 0U)) {
    int desired_angle = ((msg->data[2] << 7) | (msg->data[3] >> 1)) - 16384U;
    bool lka_active = GET_BIT(msg, 12U);

    if (steer_angle_cmd_checks_vm(desired_angle, lka_active, RIVIAN_ANGLE_STEERING_LIMITS, RIVIAN_ANGLE_STEERING_PARAMS)) {
      tx = false;
    }
  }

  // Torque steering control (cooperative override)
  if (msg_matches(msg, 0x120U, 0U)) {
    int desired_torque = from_offset(GET_BYTES_BE(msg, 2, 2) >> 5U, 1024);
    bool steer_req = GET_BIT(msg, 28U);

    bool violation;
    if (rivian_extended_torque) {
      violation = steer_torque_cmd_checks(desired_torque, steer_req, RIVIAN_EXTENDED_STEERING_LIMITS);
    } else {
      violation = steer_torque_cmd_checks(desired_torque, steer_req, RIVIAN_STEERING_LIMITS);
    }
    if (violation) {
      tx = false;
    }
  }

  // Longitudinal control
  if (msg_matches(msg, 0x160U, 0U)) {
    int raw_accel = from_offset(GET_BYTES_BE(msg, 2, 2) >> 5U, 1024);
    if (longitudinal_accel_checks(raw_accel, RIVIAN_LONG_LIMITS)) {
      tx = false;
    }
  }

  return tx;
}

static safety_config rivian_init(uint16_t param) {
  // base torque channel (dev's RIVIAN_TX_MSGS minus the long/cancel slot)
  #define RIVIAN_BASE_TX_FRAGMENT {0x120, 0, 8, .check_relay = true}, {0x321, 2, 7, .check_relay = true}
  // angle channel add-on (only present when the ANGLE_CONTROL flag is set): 0x100 = ACM_Status,
  // 0x110 = ACM_SteeringControl replace the stock ACM's copies, which the harness cuts
  #define RIVIAN_ANGLE_TX_FRAGMENT {0x100, 0, 8, .check_relay = true}, {0x110, 0, 8, .check_relay = true}

  // SCCM_WheelTouch: for hiding hold wheel alert
  // VDM_AdasSts: for canceling stock ACC
  // 0x120 = ACM_lkaHbaCmd, 0x321 = SCCM_WheelTouch, 0x162 = VDM_AdasSts
  // A base truck (no angle flag) must NOT carry 0x100/0x110 here: check_relay would block the
  // stock ACM's own copies from forwarding bus 2 -> 0 while we send no replacement.
  static const CanMsg RIVIAN_TX_MSGS[] = {RIVIAN_BASE_TX_FRAGMENT, {0x162, 2, 8, .check_relay = true}};
  static const CanMsg RIVIAN_ANGLE_TX_MSGS[] = {RIVIAN_ANGLE_TX_FRAGMENT, RIVIAN_BASE_TX_FRAGMENT, {0x162, 2, 8, .check_relay = true}};
#ifdef ALLOW_DEBUG
  // 0x160 = ACM_longitudinalRequest, 0x162 = VDM_AdasSts (forwarded to the ACM so openpilot can hide ACC engage requests it would refuse)
  static const CanMsg RIVIAN_LONG_TX_MSGS[] = {RIVIAN_BASE_TX_FRAGMENT, {0x160, 0, 5, .check_relay = true}, {0x162, 2, 8, .check_relay = true}};
  static const CanMsg RIVIAN_ANGLE_LONG_TX_MSGS[] = {RIVIAN_ANGLE_TX_FRAGMENT, RIVIAN_BASE_TX_FRAGMENT, {0x160, 0, 5, .check_relay = true}, {0x162, 2, 8, .check_relay = true}};
#endif

  #define RIVIAN_BASE_RX_CHECKS \
    {.msg = {{0x162, 0, 8, 50U, .max_counter = 14U, .ignore_quality_flag = true}, { 0 }, { 0 }}},  /* VDM_AdasSts (stalk) */ \
    {.msg = {{0x208, 0, 8, 50U, .max_counter = 14U}, { 0 }, { 0 }}},   /* ESP_Status (speed) */ \
    {.msg = {{0x150, 0, 7, 50U, .max_counter = 14U}, { 0 }, { 0 }}},   /* VDM_PropStatus (gas pedal & 2nd speed) */ \
    {.msg = {{0x38f, 0, 6, 50U, .max_counter = 14U}, { 0 }, { 0 }}},   /* iBESP2 (brakes) */ \
    {.msg = {{0x380, 0, 5, 100U, .max_counter = 14U, .ignore_quality_flag = true}, { 0 }, { 0 }}},  /* EPAS_SystemStatus (driver torque) */ \
    {.msg = {{0x100, 2, 8, 100U, .max_counter = 14U, .ignore_quality_flag = true}, { 0 }, { 0 }}},  /* ACM_Status (cruise state) */

  // base trucks keep dev's RX list. 0x390 (EPAS_AdasStatus, measured angle) only feeds the angle checks, so it is
  // monitored only with the angle flag: a base truck must not lose controls_allowed over a message it never uses
  // (its 100 Hz rate is measured on Gen 1 only).
  static const RxCheck rivian_rx_checks[] = {RIVIAN_BASE_RX_CHECKS};
  static const RxCheck rivian_angle_rx_checks[] = {
    RIVIAN_BASE_RX_CHECKS
    {.msg = {{0x390, 0, 7, 100U, .ignore_checksum = true, .ignore_counter = true, .ignore_quality_flag = true}, { 0 }, { 0 }}},  // EPAS_AdasStatus (measured angle)
  };

  rivian_prev_user_adas_request = 0U;
  safety_config ret = BUILD_SAFETY_CFG(rivian_rx_checks, RIVIAN_TX_MSGS);

  const uint16_t RIVIAN_PARAM_SP_ENHANCED_MADS = 1;
  rivian_enhanced_mads = GET_FLAG(safety_setup.current_safety_param_sp, RIVIAN_PARAM_SP_ENHANCED_MADS);

  // uint16_t not int: MISRA essential-type in the checked build (ford precedent). Read OUTSIDE
  // ALLOW_DEBUG so the angle channel works on release pandas.
  const uint16_t FLAG_RIVIAN_ANGLE_CONTROL = 4U;
  const bool rivian_angle = GET_FLAG(param, FLAG_RIVIAN_ANGLE_CONTROL);

  // sunnypilot param, read on release pandas too (the tune is a driver setting, not a development toggle)
  const uint16_t RIVIAN_PARAM_SP_EXTENDED_TORQUE = 2;
  rivian_extended_torque = GET_FLAG(safety_setup.current_safety_param_sp, RIVIAN_PARAM_SP_EXTENDED_TORQUE) && !rivian_angle;

  // Deliberately asymmetric: openpilot longitudinal stays behind ALLOW_DEBUG (alpha long is a development-only
  // toggle, as upstream), while the angle channel above is read on release pandas too.
#ifdef ALLOW_DEBUG
  const uint16_t FLAG_RIVIAN_LONG_CONTROL = 1U;
  const bool rivian_longitudinal = GET_FLAG(param, FLAG_RIVIAN_LONG_CONTROL);
  if (rivian_angle) {
    ret = rivian_longitudinal ? BUILD_SAFETY_CFG(rivian_angle_rx_checks, RIVIAN_ANGLE_LONG_TX_MSGS)
                              : BUILD_SAFETY_CFG(rivian_angle_rx_checks, RIVIAN_ANGLE_TX_MSGS);
  } else if (rivian_longitudinal) {
    ret = BUILD_SAFETY_CFG(rivian_rx_checks, RIVIAN_LONG_TX_MSGS);
  }
#else
  if (rivian_angle) {
    ret = BUILD_SAFETY_CFG(rivian_angle_rx_checks, RIVIAN_ANGLE_TX_MSGS);
  }
#endif

  return ret;
}

static const safety_hooks rivian_hooks = {
  .init = rivian_init,
  .rx = rivian_rx_hook,
  .tx = rivian_tx_hook,
  .get_counter = rivian_get_counter,
  .get_checksum = rivian_get_checksum,
  .compute_checksum = rivian_compute_checksum,
  .get_quality_flag_valid = rivian_get_quality_flag_valid,
};

#endif  // SAFETY_MODES_RIVIAN_H
