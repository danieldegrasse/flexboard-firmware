/*
 * Copyright 2022,2026 Daniel DeGrasse
 *
 * SPDX-License-Identifier: Apache-2.0
 */

.global SystemInitHook

.thumb
SystemInitHook:
    mov r0, #0
_debug_spin:
    cmp r0, #0
    beq _debug_spin
    bx lr