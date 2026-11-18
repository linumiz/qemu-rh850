# SPDX-License-Identifier: GPL-2.0-or-later
# Copyright (c) 2026 Linumiz

    .include "macros.inc"
    .text
    VECTORS 0
    SETPSW 0x00030020
    LI32 21, 0xfe010000
    LI32 10, 0x11111111
    st.w r10, 0[r21]
    LI32 10, 0x22222222
    st.w r10, 4[r21]
    LI32 10, 0x33333333
    st.w r10, 8[r21]
    LI32 10, 0x44444444
    st.w r10, 12[r21]
    .hword 0x07b5, 0x083d, 0x0005
    .hword 0x07b5, 0x0a1d, 0x0023
    CHECKM 0xfe010020, 0x22222222, 1
    CHECKM 0xfe010024, 0, 2
    .hword 0x07b5, 0x133d, 0x000c
    .hword 0x07b5, 0x139d, 0x0034
    CHECKM 0xfe010030, 0x33333333, 3
    CHECKM 0xfe010034, 0x44444444, 4
    CHECKM 0xfe010038, 0, 5
    .hword 0x07b5, 0x1a9d, 0x0008
    .hword 0x07b5, 0x1abd, 0x004c
    CHECKM 0xfe010040, 0x11111111, 6
    CHECKM 0xfe010044, 0x22222222, 7
    CHECKM 0xfe010048, 0x33333333, 8
    CHECKM 0xfe01004c, 0x44444444, 9
    CHECKM 0xfe010050, 0, 10
    PASS
