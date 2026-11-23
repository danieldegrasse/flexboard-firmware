/*
 * Copyright 2026 Daniel DeGrasse
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT zephyr_gpio_key

#include <errno.h>

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_utils.h>

struct gpio_key_config {
	struct gpio_driver_config common;
	const struct gpio_dt_spec row_gpio;
	const struct gpio_dt_spec col_gpio;
};

struct gpio_key_data {
	struct gpio_driver_data common;
};

static int gpio_key_configure(const struct device *port, gpio_pin_t pin, gpio_flags_t flags)
{
	const struct gpio_key_config *config = port->config;
	int ret;

	ARG_UNUSED(flags);
	if (pin != 0) {
		return -EINVAL;
	}

	ret = gpio_pin_configure_dt(&config->col_gpio, GPIO_OUTPUT);
	if (ret) {
		return ret;
	}
	ret = gpio_pin_configure_dt(&config->row_gpio, GPIO_INPUT);
	if (ret) {
		return ret;
	}

	return 0;
}

static int gpio_key_get_raw(const struct device *port, uint32_t *value)
{
	const struct gpio_key_config *config = port->config;
	int ret;

	ret = gpio_pin_set_dt(&config->col_gpio, 1);
	if (ret) {
		return ret;
	}

	ret = gpio_pin_get_dt(&config->row_gpio);
	if (ret < 0) {
		return ret;
	}
	*value = ret;
	return 0;
}

static DEVICE_API(gpio, gpio_key_driver_api) = {.pin_configure = gpio_key_configure,
						.port_get_raw = gpio_key_get_raw};

static int gpio_key_initialize(const struct device *port)
{
	const struct gpio_key_config *config = port->config;

	if (!gpio_is_ready_dt(&config->row_gpio) || !gpio_is_ready_dt(&config->col_gpio)) {
		return -ENODEV;
	}

	return 0;
}

#define GPIO_KEY_INIT(n)                                                                           \
	static const struct gpio_key_config gpio_key_config_##n = {                                \
		.row_gpio = GPIO_DT_SPEC_INST_GET(n, row_gpios),                                   \
		.col_gpio = GPIO_DT_SPEC_INST_GET(n, col_gpios),                                   \
	};                                                                                         \
	static struct gpio_key_data gpio_key_data_##n;                                             \
                                                                                                   \
	DEVICE_DT_INST_DEFINE(n, gpio_key_initialize, NULL, &gpio_key_data_##n,                    \
			      &gpio_key_config_##n, POST_KERNEL, CONFIG_GPIO_INIT_PRIORITY,        \
			      &gpio_key_driver_api);

DT_INST_FOREACH_STATUS_OKAY(GPIO_KEY_INIT)