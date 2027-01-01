#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define STALL_SPEED_RAD_PER_S (1.0F)   // Below this, rotor is not rotating
#define MIN_COMMANDED_VOLTAGE_V (1.0F) // Below this, motor is considered off
#define STALL_DEBOUNCE_MS (500U)       // Must exceed motor's start-up time

typedef struct {
  float commanded_bus_voltage_V; // Commanded motor bus voltage in Volts
  float motor_speed_rad_per_s;   // Motor speed from encoder in rad/s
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
    const float speed_rad_per_s = fabsf(input_data->motor_speed_rad_per_s);

    // A stationary motor is only stalled if it is being commanded to move
    const bool is_motor_commanded = (voltage_V >= MIN_COMMANDED_VOLTAGE_V);
    const bool is_speed_low = (speed_rad_per_s <= STALL_SPEED_RAD_PER_S);
    const bool stall_condition = is_motor_commanded && is_speed_low;

    if (stall_condition == false) {
      motor->stall_time_ms = 0U;
    } else if (motor->stall_time_ms < STALL_DEBOUNCE_MS) {
      motor->stall_time_ms++; // Function is called every 1 ms
    }

    motor->is_stalled = (motor->stall_time_ms >= STALL_DEBOUNCE_MS);
  }
}
