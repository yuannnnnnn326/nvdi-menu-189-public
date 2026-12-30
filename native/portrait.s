// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    sub sp, sp, #0x40
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    mrs x8, nzcv
    str x8, [sp, #0x30]
    mrs x8, fpcr
    mrs x9, fpsr
    stp w8, w9, [sp, #0x38]
    cbz x1, L_portrait_01c8  // target 0x031dbdc8
    ldr w8, [x1, #0x10]
    cmp w8, #4
    b.eq L_portrait_0078  // target 0x031dbc78
    cmp w8, #5
    b.ne L_portrait_01c8  // target 0x031dbdc8
    ldrh w9, [x1, #0x1a]
    sub w9, w9, #0x30
    cmp w9, #1
    b.lo L_portrait_01c8  // target 0x031dbdc8
    cmp w9, #9
    b.hi L_portrait_01c8  // target 0x031dbdc8
    ldrh w10, [x1, #0x1c]
    sub w10, w10, #0x30
    cmp w10, #9
    b.hi L_portrait_01c8  // target 0x031dbdc8
    mov w11, #0xa
    madd w9, w9, w11, w10
    cmp w9, #0x62
    b.hi L_portrait_01c8  // target 0x031dbdc8
    b L_portrait_0090  // target 0x031dbc90
L_portrait_0078:
    ldrh w9, [x1, #0x1a]
    sub w9, w9, #0x30
    cmp w9, #8
    b.lo L_portrait_01c8  // target 0x031dbdc8
    cmp w9, #9
    b.hi L_portrait_01c8  // target 0x031dbdc8
L_portrait_0090:
    ldrh w8, [x1, #0x14]
    cmp w8, #0x70
    b.ne L_portrait_01c8  // target 0x031dbdc8
    ldrh w8, [x1, #0x16]
    cmp w8, #0x61
    b.ne L_portrait_01c8  // target 0x031dbdc8
    ldrh w8, [x1, #0x18]
    cmp w8, #0x6c
    b.ne L_portrait_01c8  // target 0x031dbdc8
    adrp x12, #7454720  // target 0x038f7000
    add x12, x12, #0x950
    ldar x13, [x12]
    cbz x13, L_portrait_01c0  // target 0x031dbdc0
    sub sp, sp, #0x280
    stp x0, x1, [sp]
    stp x2, x3, [sp, #0x10]
    stp x4, x5, [sp, #0x20]
    stp x6, x7, [sp, #0x30]
    stp x14, x15, [sp, #0x40]
    stp x16, x17, [sp, #0x50]
    stp x18, x30, [sp, #0x60]
    stp q0, q1, [sp, #0x80]
    stp q2, q3, [sp, #0xa0]
    stp q4, q5, [sp, #0xc0]
    stp q6, q7, [sp, #0xe0]
    stp q16, q17, [sp, #0x100]
    stp q18, q19, [sp, #0x120]
    stp q20, q21, [sp, #0x140]
    stp q22, q23, [sp, #0x160]
    stp q24, q25, [sp, #0x180]
    stp q26, q27, [sp, #0x1a0]
    stp q28, q29, [sp, #0x1c0]
    stp q30, q31, [sp, #0x1e0]
    stp q8, q9, [sp, #0x200]
    stp q10, q11, [sp, #0x220]
    stp q12, q13, [sp, #0x240]
    stp q14, q15, [sp, #0x260]
    blr x13
    str x0, [sp, #0x70]
    ldp q0, q1, [sp, #0x80]
    ldp q2, q3, [sp, #0xa0]
    ldp q4, q5, [sp, #0xc0]
    ldp q6, q7, [sp, #0xe0]
    ldp q16, q17, [sp, #0x100]
    ldp q18, q19, [sp, #0x120]
    ldp q20, q21, [sp, #0x140]
    ldp q22, q23, [sp, #0x160]
    ldp q24, q25, [sp, #0x180]
    ldp q26, q27, [sp, #0x1a0]
    ldp q28, q29, [sp, #0x1c0]
    ldp q30, q31, [sp, #0x1e0]
    ldp q8, q9, [sp, #0x200]
    ldp q10, q11, [sp, #0x220]
    ldp q12, q13, [sp, #0x240]
    ldp q14, q15, [sp, #0x260]
    ldp x0, x1, [sp]
    ldp x2, x3, [sp, #0x10]
    ldp x4, x5, [sp, #0x20]
    ldp x6, x7, [sp, #0x30]
    ldp x14, x15, [sp, #0x40]
    ldp x16, x17, [sp, #0x50]
    ldp x18, x30, [sp, #0x60]
    ldr x8, [sp, #0x70]
    add sp, sp, #0x280
    cbz x8, L_portrait_01c0  // target 0x031dbdc0
L_portrait_0194:
    mov x0, x8
    ldp w8, w9, [sp, #0x38]
    msr fpcr, x8
    msr fpsr, x9
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x8, x9, [sp]
    ldp x10, x11, [sp, #0x10]
    ldp x12, x13, [sp, #0x20]
    add sp, sp, #0x40
    ret
L_portrait_01c0:
    mov x8, x1
    b L_portrait_0194  // target 0x031dbd94
L_portrait_01c8:
    ldp w8, w9, [sp, #0x38]
    msr fpcr, x8
    msr fpsr, x9
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x8, x9, [sp]
    ldp x10, x11, [sp, #0x10]
    ldp x12, x13, [sp, #0x20]
    add sp, sp, #0x40
    b #-30661196  // target 0x0149e3a0
