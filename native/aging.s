// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    sub sp, sp, #0x40
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    mrs x8, nzcv
    str x8, [sp, #0x30]
    cbz x19, L_aging_017c  // target 0x031da37c
    adrp x9, #7458816  // target 0x038f7000
    add x12, x9, #0x840
L_aging_0024:
    ldaxr x10, [x12]
    add x11, x10, #1
    cbz x11, L_aging_0074  // target 0x031da274
    stlxr w8, x11, [x12]
    cbnz w8, L_aging_0024  // target 0x031da224
    dmb ish
L_aging_003c:
    add x8, x12, #8
    ldar x13, [x8]
    cbz x13, L_aging_015c  // target 0x031da35c
    ldr x10, [x13]
    cbz x10, L_aging_015c  // target 0x031da35c
    ldr x9, [x13, #8]
    cbz x9, L_aging_015c  // target 0x031da35c
L_aging_0058:
    ldr x11, [x9]
    cmp x11, x19
    b.eq L_aging_007c  // target 0x031da27c
    add x9, x9, #0x18
    subs x10, x10, #1
    b.ne L_aging_0058  // target 0x031da258
    b L_aging_015c  // target 0x031da35c
L_aging_0074:
    clrex
    b L_aging_017c  // target 0x031da37c
L_aging_007c:
    ldr x8, [x19, #0x10]
    cbz x8, L_aging_015c  // target 0x031da35c
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_aging_015c  // target 0x031da35c
    ldr w11, [x8, #0x2c]
    ldr w10, [x9, #8]
    cmp w11, w10
    b.ne L_aging_015c  // target 0x031da35c
    ldr w10, [x9, #0xc]
    cmp w10, #0
    b.lt L_aging_015c  // target 0x031da35c
    ldr w11, [x9, #0x10]
    ldr w9, [x9, #0x14]
    cmp w9, #2
    b.eq L_aging_00d0  // target 0x031da2d0
    cmp w9, #1
    b.ne L_aging_015c  // target 0x031da35c
    cmp w11, w10
    b.ne L_aging_015c  // target 0x031da35c
    b L_aging_00e0  // target 0x031da2e0
L_aging_00d0:
    cmp w11, #0x12
    b.ne L_aging_015c  // target 0x031da35c
    cmp w10, #0x12
    b.lt L_aging_015c  // target 0x031da35c
L_aging_00e0:
    ldr w11, [x8, #0x30]
    cmp w11, w10
    b.eq L_aging_00f8  // target 0x031da2f8
    add w10, w10, #1
    cmp w11, w10
    b.ne L_aging_015c  // target 0x031da35c
L_aging_00f8:
    ldr x8, [x19, #0x20]
    cbz x8, L_aging_015c  // target 0x031da35c
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_aging_015c  // target 0x031da35c
    ldrb w11, [x8, #0x23]
    cmp w11, #1
    b.ne L_aging_015c  // target 0x031da35c
    ldrb w11, [x8, #0x24]
    cbnz w11, L_aging_015c  // target 0x031da35c
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_aging_003c  // target 0x031da23c
L_aging_0130:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_aging_0130  // target 0x031da330
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    b #-36602708  // target 0x00ef2004
L_aging_015c:
    add x8, x12, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_aging_003c  // target 0x031da23c
L_aging_016c:
    ldaxr x10, [x12]
    sub x11, x10, #1
    stlxr w8, x11, [x12]
    cbnz w8, L_aging_016c  // target 0x031da36c
L_aging_017c:
    ldr x8, [sp, #0x30]
    msr nzcv, x8
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x40
    mov w1, #3
    b #-36601088  // target 0x00ef2698
