#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/keymap.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static bool menu_active;
static bool menu_selected;

static int menu_pressed(struct zmk_behavior_binding *binding,
                        struct zmk_behavior_binding_event event) {
    int ret = zmk_keymap_layer_activate(binding->param1, false);
    if (ret < 0) {
        return ret;
    }

    menu_active = true;
    menu_selected = false;
    return ZMK_BEHAVIOR_OPAQUE;
}

static int menu_released(struct zmk_behavior_binding *binding,
                         struct zmk_behavior_binding_event event) {
    menu_active = false;
    int ret = zmk_keymap_layer_deactivate(binding->param1, false);
    if (ret < 0 || menu_selected) {
        return ret;
    }

    const struct zmk_behavior_binding base = {
        .behavior_dev = DEVICE_DT_NAME(DT_NODELABEL(lset)),
        .param1 = zmk_keymap_layer_default(),
    };
    return zmk_behavior_invoke_binding(&base, event, true);
}

static int select_binding(struct zmk_behavior_binding *binding,
                          struct zmk_behavior_binding_event event, bool pressed) {
    if (binding->param2 > 1 || binding->param1 >= ZMK_KEYMAP_LAYERS_LEN) {
        LOG_ERR("Invalid menu selection: %u, %u", binding->param1, binding->param2);
        return -EINVAL;
    }

    const struct zmk_behavior_binding selected = {
        .behavior_dev = binding->param2 ? DEVICE_DT_NAME(DT_NODELABEL(tog))
                                        : DEVICE_DT_NAME(DT_NODELABEL(lset)),
        .param1 = binding->param1,
    };
    int ret = zmk_behavior_invoke_binding(&selected, event, pressed);
    if (pressed && ret == ZMK_BEHAVIOR_OPAQUE && menu_active) {
        menu_selected = true;
    }
    return ret;
}

static int select_pressed(struct zmk_behavior_binding *binding,
                          struct zmk_behavior_binding_event event) {
    return select_binding(binding, event, true);
}

static int select_released(struct zmk_behavior_binding *binding,
                           struct zmk_behavior_binding_event event) {
    return select_binding(binding, event, false);
}

#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
static const struct behavior_parameter_value_metadata layer_values[] = {
    {.display_name = "Layer", .type = BEHAVIOR_PARAMETER_VALUE_TYPE_LAYER_ID},
};
static const struct behavior_parameter_value_metadata select_modes[] = {
    {.display_name = "Select", .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE, .value = 0},
    {.display_name = "Toggle", .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE, .value = 1},
};
static const struct behavior_parameter_metadata_set menu_params[] = {
    {.param1_values = layer_values, .param1_values_len = ARRAY_SIZE(layer_values)},
};
static const struct behavior_parameter_metadata_set select_params[] = {
    {.param1_values = layer_values,
     .param1_values_len = ARRAY_SIZE(layer_values),
     .param2_values = select_modes,
     .param2_values_len = ARRAY_SIZE(select_modes)},
};
static const struct behavior_parameter_metadata menu_metadata = {
    .sets = menu_params, .sets_len = ARRAY_SIZE(menu_params),
};
static const struct behavior_parameter_metadata select_metadata = {
    .sets = select_params, .sets_len = ARRAY_SIZE(select_params),
};
#endif

static const struct behavior_driver_api menu_api = {
    .binding_pressed = menu_pressed,
    .binding_released = menu_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &menu_metadata,
#endif
};
static const struct behavior_driver_api select_api = {
    .binding_pressed = select_pressed,
    .binding_released = select_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &select_metadata,
#endif
};

BEHAVIOR_DT_DEFINE(DT_NODELABEL(layer_menu), NULL, NULL, NULL, NULL, POST_KERNEL,
                   CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &menu_api);
BEHAVIOR_DT_DEFINE(DT_NODELABEL(menu_select), NULL, NULL, NULL, NULL, POST_KERNEL,
                   CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &select_api);
