# Copyright 2026 Daniel DeGrasse
# SPDX-License-Identifier: Apache-2.0
zephyr_library_amend()
zephyr_library_sources_ifdef(CONFIG_GPIO_KEY gpio_key.c)