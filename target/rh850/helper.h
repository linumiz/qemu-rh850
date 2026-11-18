/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * Copyright (c) 2026 Linumiz
 */

DEF_HELPER_3(divs, i64, env, i32, i32)
DEF_HELPER_3(divu, i64, env, i32, i32)
DEF_HELPER_2(log_undefined, void, env, ptr)
DEF_HELPER_3(stsr, i32, env, i32, i32)
DEF_HELPER_4(ldsr, void, env, i32, i32, i32)
DEF_HELPER_3(raise, noreturn, env, i32, i32)
DEF_HELPER_3(mae, noreturn, env, i32, i32)
DEF_HELPER_2(syscall, noreturn, env, i32)
DEF_HELPER_1(eiret, void, env)
DEF_HELPER_1(feret, void, env)
DEF_HELPER_1(check_uic, void, env)
DEF_HELPER_1(halt, noreturn, env)
DEF_HELPER_1(resbank, void, env)
