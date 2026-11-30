# SPDX-License-Identifier: MIT

# [OPTION 2] Adds src/conn_led.c, which listens for endpoint changes and drives
# underglow automatically. Toggle via CONFIG_CORNIX_CONN_LED_AUTO in cornix_left.conf.
if(CONFIG_CORNIX_CONN_LED_AUTO)
  target_sources(app PRIVATE src/conn_led.c)
endif()
