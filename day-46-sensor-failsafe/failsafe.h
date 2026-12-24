/* Author: Mashhood Ali */
/* Fail-safe sensor controller: hysteresis stops relay chatter, a stuck or
 * out-of-range sensor forces the safe state, and recovery needs several
 * consecutive good readings so one lucky sample cannot re-arm the output. */
#ifndef FAILSAFE_H
#define FAILSAFE_H
#include <stdbool.h>
typedef enum { FS_NORMAL, FS_ALARM, FS_FAULT } fs_state_t;
typedef struct {
  double low, high;        /* alarm band */
  double sensor_min, sensor_max;
  int recovery_needed;
  fs_state_t state;
  int good_streak;
  double last;
  int same_count;
} failsafe_t;
static inline void fs_init(failsafe_t *f, double low, double high) {
  f->low = low; f->high = high;
  f->sensor_min = -40.0; f->sensor_max = 125.0;
  f->recovery_needed = 3; f->state = FS_NORMAL;
  f->good_streak = 0; f->last = 0; f->same_count = 0;
}
/* Returns true when the output may stay energised. */
static inline bool fs_update(failsafe_t *f, double reading) {
  if (reading < f->sensor_min || reading > f->sensor_max) {
    f->state = FS_FAULT; f->good_streak = 0; return false;
  }
  f->same_count = (reading == f->last) ? f->same_count + 1 : 0;
  f->last = reading;
  if (f->same_count >= 10) {           /* stuck sensor */
    f->state = FS_FAULT; f->good_streak = 0; return false;
  }
  if (f->state == FS_FAULT) {
    if (++f->good_streak >= f->recovery_needed) {
      f->state = FS_NORMAL; f->good_streak = 0;
    } else return false;
  }
  if (f->state == FS_NORMAL && reading > f->high) f->state = FS_ALARM;
  else if (f->state == FS_ALARM && reading < f->low) f->state = FS_NORMAL;
  return f->state == FS_NORMAL;
}
#endif
