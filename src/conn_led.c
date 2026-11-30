/*
 * SPDX-License-Identifier: MIT
 *
 * [OPTION 2] Automatic connection-preference RGB indicator.
 * Listens for zmk_endpoint_changed events and sets underglow color:
 *   BLE  -> blue  (h=170, s=100, b=30)
 *   USB  -> white (h=0,   s=0,   b=30)
 *
 * Enabled via CONFIG_CORNIX_CONN_LED_AUTO (see cornix_left.conf). Requires
 * CONFIG_ZMK_RGB_UNDERGLOW=y. See boards/shields/cornix/cornix.keymap for the
 * alternative manual [OPTION 1] macros (sw_ble / sw_usb).
 */

#include <zephyr/kernel.h>
#include <zmk/event_manager.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/endpoints.h>
#include <zmk/rgb_underglow.h>

static void apply_color(struct zmk_endpoint_instance ep) {
    struct zmk_led_hsb color =
        (ep.transport == ZMK_TRANSPORT_USB)
            ? (struct zmk_led_hsb){.h = 0,   .s = 0,   .b = 30}
            : (struct zmk_led_hsb){.h = 170, .s = 100, .b = 30};

    zmk_rgb_underglow_set_hsb(color);
    zmk_rgb_underglow_on();
}

static int conn_led_listener(const zmk_event_t *eh) {
    const struct zmk_endpoint_changed *ev = as_zmk_endpoint_changed(eh);
    if (ev != NULL) {
        apply_color(ev->endpoint);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(conn_led, conn_led_listener);
ZMK_SUBSCRIPTION(conn_led, zmk_endpoint_changed);
