#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MOTOR_RESISTANCE_OHM (1.0F)    // From motor datasheet
#define STALL_CURRENT_RATIO (0.8F)     // Fraction of V / R current
#define MIN_COMMANDED_VOLTAGE_V (1.0F) // Below this, motor is considered off
#define STALL_DEBOUNCE_MS (500U)       // Must exceed motor's start-up time

typedef struct {
  float commanded_bus_voltage_V; // Commanded motor bus voltage in Volts
  float measured_current_A;      // Measured motor current in Amperes
} motor_input_data_t;

typedef struct {
  bool is_stalled;        // True if the motor is stalled, false otherwise
  uint32_t stall_time_ms; // Time that the stall condition has been present
} motor_handle_t;

void motor_stall_detect_period_run_1ms(
    const motor_input_data_t *const input_data, motor_handle_t *motor) {
  if ((input_data != NULL) && (motor != NULL)) {
    // Use magnitudes so that detection works in both directions of rotation
    const float voltage_V = fabsf(input_data->commanded_bus_voltage_V);
    const float current_A = fabsf(input_data->measured_current_A);

    // With no back-EMF, Ohm's Law gives the stall current (I = V / R)
    const float stall_current_A = voltage_V / MOTOR_RESISTANCE_OHM;

    const bool is_motor_commanded = (voltage_V >= MIN_COMMANDED_VOLTAGE_V);
    const bool is_current_high =
        (current_A >= (STALL_CURRENT_RATIO * stall_current_A));
    const bool stall_condition = is_motor_commanded && is_current_high;

    if (stall_condition == false) {
      motor->stall_time_ms = 0U;
    } else if (motor->stall_time_ms < STALL_DEBOUNCE_MS) {
      motor->stall_time_ms++; // Function is called every 1 ms
    }

    motor->is_stalled = (motor->stall_time_ms >= STALL_DEBOUNCE_MS);
  }
}
