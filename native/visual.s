// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    sub sp, sp, #0x40
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    mrs x8, nzcv
    str x8, [sp, #0x30]
    cbz x19, L_visual_0174  // target 0x031daf74
    adrp x9, #7458816  // target 0x038f7000
    add x12, x9, #0x840
L_visual_0024:
    ldaxr x10, [x12]
    add x11, x10, #1
    cbz x11, L_visual_0074  // target 0x031dae74
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0024  // target 0x031dae24
    dmb ish
L_visual_003c:
    add x8, x12, #8
    ldar x13, [x8]
    cbz x13, L_visual_0154  // target 0x031daf54
    ldr x10, [x13]
    cbz x10, L_visual_0154  // target 0x031daf54
    ldr x9, [x13, #8]
    cbz x9, L_visual_0154  // target 0x031daf54
L_visual_0058:
    ldr x11, [x9]
    cmp x11, x19
    b.eq L_visual_007c  // target 0x031dae7c
    add x9, x9, #0x18
    subs x10, x10, #1
    b.ne L_visual_0058  // target 0x031dae58
    b L_visual_0154  // target 0x031daf54
L_visual_0074:
    clrex
    b L_visual_0174  // target 0x031daf74
L_visual_007c:
    ldr x8, [x19, #0x10]
    cbz x8, L_visual_0154  // target 0x031daf54
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_0154  // target 0x031daf54
    ldr w11, [x8, #0x2c]
    ldr w10, [x9, #8]
    cmp w11, w10
    b.ne L_visual_0154  // target 0x031daf54
    ldr w10, [x9, #0xc]
    cmp w10, #0
    b.lt L_visual_0154  // target 0x031daf54
    ldr w11, [x9, #0x10]
    ldr w9, [x9, #0x14]
    cmp w9, #2
    b.eq L_visual_00c8  // target 0x031daec8
    cmp w9, #1
    b.ne L_visual_0154  // target 0x031daf54
    b L_visual_0154  // target 0x031daf54
L_visual_00c8:
    cmp w11, #0x12
    b.ne L_visual_0154  // target 0x031daf54
    cmp w10, #0x12
    b.lt L_visual_0154  // target 0x031daf54
    ldr w11, [x8, #0x30]
    cmp w11, w10
    b.eq L_visual_00f0  // target 0x031daef0
    add w10, w10, #1
    cmp w11, w10
    b.ne L_visual_0154  // target 0x031daf54
L_visual_00f0:
    ldr x8, [x19, #0x20]
    cbz x8, L_visual_0154  // target 0x031daf54
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_0154  // target 0x031daf54
    ldrb w11, [x8, #0x23]
    cmp w11, #1
    b.ne L_visual_0154  // target 0x031daf54
    ldrb w11, [x8, #0x24]
    cbnz w11, L_visual_0154  // target 0x031daf54
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_003c  // target 0x031dae3c
L_visual_0128:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0128  // target 0x031daf28
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    b #-36239956  // target 0x00f4b4fc
L_visual_0154:
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_003c  // target 0x031dae3c
L_visual_0164:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0164  // target 0x031daf64
L_visual_0174:
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    sub w8, w8, #0x24
    b #-36240048  // target 0x00f4b4e0
    b.lt L_visual_02e8  // target 0x031db0e8
    sub sp, sp, #0x40
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    mrs x8, nzcv
    str x8, [sp, #0x30]
    cbz x19, L_visual_030c  // target 0x031db10c
    adrp x9, #7458816  // target 0x038f7000
    add x12, x9, #0x840
L_visual_01bc:
    ldaxr x10, [x12]
    add x11, x10, #1
    cbz x11, L_visual_020c  // target 0x031db00c
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_01bc  // target 0x031dafbc
    dmb ish
L_visual_01d4:
    add x8, x12, #8
    ldar x13, [x8]
    cbz x13, L_visual_02ec  // target 0x031db0ec
    ldr x10, [x13]
    cbz x10, L_visual_02ec  // target 0x031db0ec
    ldr x9, [x13, #8]
    cbz x9, L_visual_02ec  // target 0x031db0ec
L_visual_01f0:
    ldr x11, [x9]
    cmp x11, x19
    b.eq L_visual_0214  // target 0x031db014
    add x9, x9, #0x18
L_visual_0200:
    subs x10, x10, #1
    b.ne L_visual_01f0  // target 0x031daff0
    b L_visual_02ec  // target 0x031db0ec
L_visual_020c:
    clrex
    b L_visual_030c  // target 0x031db10c
L_visual_0214:
    ldr x8, [x19, #0x10]
    cbz x8, L_visual_02ec  // target 0x031db0ec
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_02ec  // target 0x031db0ec
    ldr w11, [x8, #0x2c]
    ldr w10, [x9, #8]
    cmp w11, w10
    b.ne L_visual_02ec  // target 0x031db0ec
    ldr w10, [x9, #0xc]
    cmp w10, #0
    b.lt L_visual_02ec  // target 0x031db0ec
    ldr w11, [x9, #0x10]
    ldr w9, [x9, #0x14]
    cmp w9, #2
    b.eq L_visual_0260  // target 0x031db060
    cmp w9, #1
    b.ne L_visual_02ec  // target 0x031db0ec
    b L_visual_02ec  // target 0x031db0ec
L_visual_0260:
    cmp w11, #0x12
    b.ne L_visual_02ec  // target 0x031db0ec
    cmp w10, #0x12
    b.lt L_visual_02ec  // target 0x031db0ec
    ldr w11, [x8, #0x30]
    cmp w11, w10
    b.eq L_visual_0288  // target 0x031db088
    add w10, w10, #1
    cmp w11, w10
    b.ne L_visual_02ec  // target 0x031db0ec
L_visual_0288:
    ldr x8, [x19, #0x20]
    cbz x8, L_visual_02ec  // target 0x031db0ec
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_02ec  // target 0x031db0ec
    ldrb w11, [x8, #0x23]
    cmp w11, #1
    b.ne L_visual_02ec  // target 0x031db0ec
    ldrb w11, [x8, #0x24]
    cbnz w11, L_visual_02ec  // target 0x031db0ec
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_01d4  // target 0x031dafd4
L_visual_02c0:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_02c0  // target 0x031db0c0
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
L_visual_02e8:
    b #-36637096  // target 0x00eea740
L_visual_02ec:
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_01d4  // target 0x031dafd4
L_visual_02fc:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_02fc  // target 0x031db0fc
L_visual_030c:
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    b #-36637364  // target 0x00eea670
    b.lt L_visual_047c  // target 0x031db27c
    sub sp, sp, #0x40
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    mrs x8, nzcv
    str x8, [sp, #0x30]
    cbz x19, L_visual_04a0  // target 0x031db2a0
    adrp x9, #7454720  // target 0x038f7000
    add x12, x9, #0x840
L_visual_0350:
    ldaxr x10, [x12]
    add x11, x10, #1
    cbz x11, L_visual_03a0  // target 0x031db1a0
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0350  // target 0x031db150
    dmb ish
L_visual_0368:
    add x8, x12, #8
    ldar x13, [x8]
    cbz x13, L_visual_0480  // target 0x031db280
    ldr x10, [x13]
    cbz x10, L_visual_0480  // target 0x031db280
    ldr x9, [x13, #8]
    cbz x9, L_visual_0480  // target 0x031db280
L_visual_0384:
    ldr x11, [x9]
    cmp x11, x19
    b.eq L_visual_03a8  // target 0x031db1a8
    add x9, x9, #0x18
    subs x10, x10, #1
    b.ne L_visual_0384  // target 0x031db184
    b L_visual_0480  // target 0x031db280
L_visual_03a0:
    clrex
    b L_visual_04a0  // target 0x031db2a0
L_visual_03a8:
    ldr x8, [x19, #0x10]
    cbz x8, L_visual_0480  // target 0x031db280
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_0480  // target 0x031db280
    ldr w11, [x8, #0x2c]
    ldr w10, [x9, #8]
    cmp w11, w10
    b.ne L_visual_0480  // target 0x031db280
    ldr w10, [x9, #0xc]
    cmp w10, #0
    b.lt L_visual_0480  // target 0x031db280
    ldr w11, [x9, #0x10]
    ldr w9, [x9, #0x14]
    cmp w9, #2
    b.eq L_visual_03f4  // target 0x031db1f4
    cmp w9, #1
    b.ne L_visual_0480  // target 0x031db280
    b L_visual_0480  // target 0x031db280
L_visual_03f4:
    cmp w11, #0x12
    b.ne L_visual_0480  // target 0x031db280
    cmp w10, #0x12
    b.lt L_visual_0480  // target 0x031db280
    ldr w11, [x8, #0x30]
    cmp w11, w10
    b.eq L_visual_041c  // target 0x031db21c
    add w10, w10, #1
    cmp w11, w10
    b.ne L_visual_0480  // target 0x031db280
L_visual_041c:
    ldr x8, [x19, #0x20]
    cbz x8, L_visual_0480  // target 0x031db280
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_0480  // target 0x031db280
    ldrb w11, [x8, #0x23]
    cmp w11, #1
    b.ne L_visual_0480  // target 0x031db280
    ldrb w11, [x8, #0x24]
    cbnz w11, L_visual_0480  // target 0x031db280
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_0368  // target 0x031db168
L_visual_0454:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0454  // target 0x031db254
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
L_visual_047c:
    b #-36637340  // target 0x00eea7e0
L_visual_0480:
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_0368  // target 0x031db168
L_visual_0490:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0490  // target 0x031db290
L_visual_04a0:
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    b #-36637540  // target 0x00eea754
    sub sp, sp, #0x40
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    mrs x8, nzcv
    str x8, [sp, #0x30]
    cbz x19, L_visual_0638  // target 0x031db438
    adrp x9, #7454720  // target 0x038f7000
    add x12, x9, #0x840
L_visual_04e0:
    ldaxr x10, [x12]
    add x11, x10, #1
    cbz x11, L_visual_0530  // target 0x031db330
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_04e0  // target 0x031db2e0
    dmb ish
L_visual_04f8:
    add x8, x12, #8
    ldar x13, [x8]
    cbz x13, L_visual_0618  // target 0x031db418
    ldr x10, [x13]
    cbz x10, L_visual_0618  // target 0x031db418
    ldr x9, [x13, #8]
    cbz x9, L_visual_0618  // target 0x031db418
L_visual_0514:
    ldr x11, [x9]
    cmp x11, x19
    b.eq L_visual_0538  // target 0x031db338
    add x9, x9, #0x18
    subs x10, x10, #1
    b.ne L_visual_0514  // target 0x031db314
    b L_visual_0618  // target 0x031db418
L_visual_0530:
    clrex
    b L_visual_0638  // target 0x031db438
L_visual_0538:
    ldr x8, [x19, #0x10]
    cbz x8, L_visual_0618  // target 0x031db418
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_0618  // target 0x031db418
    ldr w11, [x8, #0x2c]
    ldr w10, [x9, #8]
    cmp w11, w10
    b.ne L_visual_0618  // target 0x031db418
    ldr w10, [x9, #0xc]
    cmp w10, #0
    b.lt L_visual_0618  // target 0x031db418
    ldr w11, [x9, #0x10]
    ldr w9, [x9, #0x14]
    cmp w9, #2
    b.eq L_visual_0584  // target 0x031db384
    cmp w9, #1
    b.ne L_visual_0618  // target 0x031db418
    b L_visual_0618  // target 0x031db418
L_visual_0584:
    cmp w11, #0x12
    b.ne L_visual_0618  // target 0x031db418
    cmp w10, #0x12
    b.lt L_visual_0618  // target 0x031db418
    ldr w11, [x8, #0x30]
    cmp w11, w10
    b.eq L_visual_05ac  // target 0x031db3ac
    add w10, w10, #1
    cmp w11, w10
    b.ne L_visual_0618  // target 0x031db418
L_visual_05ac:
    cmp w11, #0x2e
    b.lt L_visual_0618  // target 0x031db418
    ldr x8, [x19, #0x20]
    cbz x8, L_visual_0618  // target 0x031db418
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_visual_0618  // target 0x031db418
    ldrb w11, [x8, #0x23]
    cmp w11, #1
    b.ne L_visual_0618  // target 0x031db418
    ldrb w11, [x8, #0x24]
    cbnz w11, L_visual_0618  // target 0x031db418
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_04f8  // target 0x031db2f8
L_visual_05ec:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_05ec  // target 0x031db3ec
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    b L_visual_069c  // target 0x031db49c
L_visual_0618:
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_visual_04f8  // target 0x031db2f8
L_visual_0628:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_visual_0628  // target 0x031db428
L_visual_0638:
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    fcmp s0, s8
    b #-36613292  // target 0x00ef07a8
    sub sp, sp, #0x10
    stp x9, x10, [sp]
    adrp x9, #0  // target 0x031db000
    add x9, x9, #0x52c
    ldr x10, [x29, #8]
    cmp x9, x10
    b.ne L_visual_068c  // target 0x031db48c
    cmp w8, #0x2e
    b.lt L_visual_068c  // target 0x031db48c
    ldp x9, x10, [sp]
    add sp, sp, #0x10
    mov w8, #0x12
    b #-36094908  // target 0x00f6f0cc
L_visual_068c:
    ldp x9, x10, [sp]
    add sp, sp, #0x10
    cmp w8, #0x2f
    b #-36095076  // target 0x00f6f034
L_visual_069c:
    sub sp, sp, #0x310
    stp x0, x1, [sp]
    stp x2, x3, [sp, #0x10]
    stp x4, x5, [sp, #0x20]
    stp x6, x7, [sp, #0x30]
    stp x8, x9, [sp, #0x40]
    stp x10, x11, [sp, #0x50]
    stp x12, x13, [sp, #0x60]
    stp x14, x15, [sp, #0x70]
    stp x16, x17, [sp, #0x80]
    stp x18, x19, [sp, #0x90]
    stp x20, x21, [sp, #0xa0]
    stp x22, x23, [sp, #0xb0]
    stp x24, x25, [sp, #0xc0]
    stp x26, x27, [sp, #0xd0]
    stp x28, x29, [sp, #0xe0]
    stp x30, xzr, [sp, #0xf0]
    stp q0, q1, [sp, #0x100]
    stp q2, q3, [sp, #0x120]
    stp q4, q5, [sp, #0x140]
    stp q6, q7, [sp, #0x160]
    stp q8, q9, [sp, #0x180]
    stp q10, q11, [sp, #0x1a0]
    stp q12, q13, [sp, #0x1c0]
    stp q14, q15, [sp, #0x1e0]
    stp q16, q17, [sp, #0x200]
    stp q18, q19, [sp, #0x220]
    stp q20, q21, [sp, #0x240]
    stp q22, q23, [sp, #0x260]
    stp q24, q25, [sp, #0x280]
    stp q26, q27, [sp, #0x2a0]
    stp q28, q29, [sp, #0x2c0]
    stp q30, q31, [sp, #0x2e0]
    mov x0, x19
    mov x1, #0
    bl #-36095352  // target 0x00f6efb0
    ldr s1, [sp, #0x100]
    fcmp s1, s0
    mrs x16, nzcv
    str x16, [sp, #0x300]
    ldp q0, q1, [sp, #0x100]
    ldp q2, q3, [sp, #0x120]
    ldp q4, q5, [sp, #0x140]
    ldp q6, q7, [sp, #0x160]
    ldp q8, q9, [sp, #0x180]
    ldp q10, q11, [sp, #0x1a0]
    ldp q12, q13, [sp, #0x1c0]
    ldp q14, q15, [sp, #0x1e0]
    ldp q16, q17, [sp, #0x200]
    ldp q18, q19, [sp, #0x220]
    ldp q20, q21, [sp, #0x240]
    ldp q22, q23, [sp, #0x260]
    ldp q24, q25, [sp, #0x280]
    ldp q26, q27, [sp, #0x2a0]
    ldp q28, q29, [sp, #0x2c0]
    ldp q30, q31, [sp, #0x2e0]
    ldp x0, x1, [sp]
    ldp x2, x3, [sp, #0x10]
    ldp x4, x5, [sp, #0x20]
    ldp x6, x7, [sp, #0x30]
    ldp x8, x9, [sp, #0x40]
    ldp x10, x11, [sp, #0x50]
    ldp x12, x13, [sp, #0x60]
    ldp x14, x15, [sp, #0x70]
    ldp x18, x19, [sp, #0x90]
    ldp x20, x21, [sp, #0xa0]
    ldp x22, x23, [sp, #0xb0]
    ldp x24, x25, [sp, #0xc0]
    ldp x26, x27, [sp, #0xd0]
    ldp x28, x29, [sp, #0xe0]
    ldr x30, [sp, #0xf0]
    ldr x16, [sp, #0x300]
    msr nzcv, x16
    ldp x16, x17, [sp, #0x80]
    add sp, sp, #0x310
    b #-36613664  // target 0x00ef07a8
