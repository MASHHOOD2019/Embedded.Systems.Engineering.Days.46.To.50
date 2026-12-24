/* Author: Mashhood Ali */
#include "failsafe.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
  failsafe_t f; fs_init(&f, 70.0, 80.0);   /* alarm >80, clear <70 */
  assert(fs_update(&f, 50.0));
  assert(!fs_update(&f, 85.0) && f.state == FS_ALARM);
  assert(!fs_update(&f, 75.0));            /* hysteresis: still alarm */
  assert(fs_update(&f, 65.0) && f.state == FS_NORMAL);
  assert(!fs_update(&f, 999.0) && f.state == FS_FAULT);  /* out of range */
  assert(!fs_update(&f, 50.0));            /* recovery 1/3, still safe-off */
  assert(!fs_update(&f, 51.0));            /* 2/3 */
  assert(fs_update(&f, 52.0) && f.state == FS_NORMAL);   /* 3/3 re-arms */
  failsafe_t g; fs_init(&g, 70.0, 80.0);
  bool on = true;
  for (int i = 0; i < 12; i++) on = fs_update(&g, 42.0); /* stuck sensor */
  assert(!on && g.state == FS_FAULT);
  printf("sensor-failsafe: all tests passed (hysteresis, out-of-range fault, "
         "3-sample recovery, stuck-sensor detection)\n");
  return 0;
}
