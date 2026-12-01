#define DT_DRV_COMPAT skinner39_input_processor_auto_mouse

#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/dt-bindings/input/input-event-codes.h>
#include <zephyr/logging/log.h>
#include <drivers/input_processor.h>
#include <zmk/keymap.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static int auto_mouse_handle_event(const struct device *dev, struct input_event *event,
                                   uint32_t mouse_layer, uint32_t snipe_layer,
                                   struct zmk_input_processor_state *state) {
    if (event->type != INPUT_EV_REL ||
        (event->code != INPUT_REL_X && event->code != INPUT_REL_Y) || event->value == 0) {
        return ZMK_INPUT_PROC_CONTINUE;
    }

    if (mouse_layer >= ZMK_KEYMAP_LAYERS_LEN || snipe_layer >= ZMK_KEYMAP_LAYERS_LEN ||
        mouse_layer == snipe_layer || mouse_layer == zmk_keymap_layer_default()) {
        LOG_ERR("Invalid auto-mouse layers: %u, %u", mouse_layer, snipe_layer);
        return -EINVAL;
    }

    for (uint32_t layer = 0; layer < ZMK_KEYMAP_LAYERS_LEN; layer++) {
        if (layer == zmk_keymap_layer_default() || layer == mouse_layer || layer == snipe_layer ||
            !zmk_keymap_layer_active(layer)) {
            continue;
        }

        int ret = zmk_keymap_layer_deactivate(layer, true);
        if (ret < 0) {
            return ret;
        }
    }

    int ret = zmk_keymap_layer_activate(mouse_layer, true);
    return ret < 0 ? ret : ZMK_INPUT_PROC_CONTINUE;
}

static const struct zmk_input_processor_driver_api auto_mouse_driver_api = {
    .handle_event = auto_mouse_handle_event,
};

DEVICE_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,
                      &auto_mouse_driver_api);
