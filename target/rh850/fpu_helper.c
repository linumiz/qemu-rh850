/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * Copyright (c) 2026 Linumiz
 */

#include "qemu/osdep.h"
#include "cpu.h"
#include "sysreg.h"
#include "exec/helper-proto.h"
#include "accel/tcg/cpu-loop.h"
#include "fpu/softfloat.h"
#include "fpu/softfloat-helpers.h"

#define FPSR_FN         (1u << 23)
#define FPSR_IF         (1u << 22)
#define FPSR_PEM        (1u << 21)
#define FPSR_RM_SHIFT   18
#define FPSR_FS         (1u << 17)
#define FPSR_XC_SHIFT   10
#define FPSR_XE_SHIFT   5
#define FPSR_CAUSES     0x1fu

enum {
    FPC_I = 1 << 0,
    FPC_U = 1 << 1,
    FPC_O = 1 << 2,
    FPC_Z = 1 << 3,
    FPC_V = 1 << 4,
};

enum { FPRM_RN, FPRM_RZ, FPRM_RP, FPRM_RM };

void rh850_fpu_sync(CPURH850State *env)
{
    static const FloatRoundMode rm[4] = {
        float_round_nearest_even, float_round_to_zero, float_round_up,
        float_round_down,
    };
    uint32_t fpsr = RH850_SR(env, RH850_SR_FPSR);
    float_status *s = &env->fp_status;

    set_float_rounding_mode(rm[(fpsr >> FPSR_RM_SHIFT) & 3], s);
    set_flush_to_zero(false, s);
    set_flush_inputs_to_zero(fpsr & FPSR_FS, s);
    set_snan_rule(float_snan_bit_is_zero, s);
    set_default_nan_mode(false, s);
    set_float_default_nan_pattern(0x7f, s);
    set_float_2nan_prop_rule(float_2nan_prop_ab, s);
    set_float_3nan_prop_rule(float_3nan_prop_abc, s);
    set_float_infzeronan_rule(float_infzeronan_dnan_never |
                              float_infzeronan_suppress_invalid, s);
    set_float_detect_tininess(float_tininess_before_rounding, s);
    set_float_ftz_detection(float_ftz_before_rounding, s);
}

bool rh850_fpu_flags(CPURH850State *env, uint32_t causes, bool unimpl,
                     uintptr_t retaddr)
{
    uint32_t *fpsr = &RH850_SR(env, RH850_SR_FPSR);
    uint32_t xe = (*fpsr >> FPSR_XE_SHIFT) & FPSR_CAUSES;
    CPUState *cs = env_cpu(env);

    if (unimpl || (causes & xe)) {
        *fpsr = deposit32(*fpsr, FPSR_XC_SHIFT, 6, unimpl << 5 | causes);
        RH850_SR(env, RH850_SR_FPEPC) = env->pc;
        if (*fpsr & FPSR_PEM) {
            rh850_raise_exception(env, RH850_EXCP_FPE, RH850_CAUSE_FPE,
                                  retaddr);
        }
        RH850_SR(env, RH850_SR_FPEC) = 1;
        cpu_set_interrupt(cs, RH850_INTERRUPT_FPI);
        env->pc += 4;
        cpu_loop_exit(cs);
    }
    *fpsr |= causes;
    return true;
}

