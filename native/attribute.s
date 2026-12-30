// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    sub sp, sp, #0x50
    stp x8, x9, [sp]
    stp x10, x11, [sp, #0x10]
    stp x12, x13, [sp, #0x20]
    stp x14, x15, [sp, #0x30]
    mrs x8, nzcv
    str x8, [sp, #0x40]
    cbz x0, L_attribute_017c  // target 0x031da87c
    adrp x15, #7458816  // target 0x038f7000
    add x15, x15, #0x840
L_attribute_0028:
    ldaxr x10, [x15]
    add x11, x10, #1
    cbz x11, L_attribute_0078  // target 0x031da778
    stlxr w8, x11, [x15]
    cbnz w8, L_attribute_0028  // target 0x031da728
    dmb ish
L_attribute_0040:
    add x8, x15, #8
    ldar x13, [x8]
    cbz x13, L_attribute_015c  // target 0x031da85c
    ldr x10, [x13]
    cbz x10, L_attribute_015c  // target 0x031da85c
    ldr x9, [x13, #8]
    cbz x9, L_attribute_015c  // target 0x031da85c
L_attribute_005c:
    ldr x11, [x9]
    cmp x11, x0
    b.eq L_attribute_0080  // target 0x031da780
    add x9, x9, #0x18
    subs x10, x10, #1
    b.ne L_attribute_005c  // target 0x031da75c
    b L_attribute_015c  // target 0x031da85c
L_attribute_0078:
    clrex
    b L_attribute_017c  // target 0x031da87c
L_attribute_0080:
    ldr w11, [x9, #0x14]
    cmp w11, #2
    b.ne L_attribute_015c  // target 0x031da85c
    ldr w14, [x9, #0x10]
    cmp w14, #0x12
    b.ne L_attribute_015c  // target 0x031da85c
    ldr x8, [x0, #0x10]
    cbz x8, L_attribute_015c  // target 0x031da85c
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_attribute_015c  // target 0x031da85c
    ldr w12, [x8, #0x2c]
    ldp w10, w11, [x9, #8]
    cmp w10, #0
    b.le L_attribute_015c  // target 0x031da85c
    cmp w12, w10
    b.ne L_attribute_015c  // target 0x031da85c
    cmp w11, #0x12
    b.lt L_attribute_015c  // target 0x031da85c
    cmp w14, w11
    b.gt L_attribute_015c  // target 0x031da85c
    ldr w12, [x8, #0x30]
    cmp w12, w11
    b.eq L_attribute_00f0  // target 0x031da7f0
    adds w11, w11, #1
    b.vs L_attribute_015c  // target 0x031da85c
    cmp w12, w11
    b.ne L_attribute_015c  // target 0x031da85c
L_attribute_00f0:
    ldr x8, [x0, #0x20]
    cbz x8, L_attribute_015c  // target 0x031da85c
    ldr w11, [x8, #0x18]
    cmp w11, #4
    b.ls L_attribute_015c  // target 0x031da85c
    ldrb w11, [x8, #0x23]
    cmp w11, #1
    b.ne L_attribute_015c  // target 0x031da85c
    ldrb w11, [x8, #0x24]
    cbnz w11, L_attribute_015c  // target 0x031da85c
    add x8, x15, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_attribute_0040  // target 0x031da740
L_attribute_0128:
    ldaxr x10, [x15]
    sub x11, x10, #1
    stlxr w8, x11, [x15]
    cbnz w8, L_attribute_0128  // target 0x031da828
    mov w0, w14
    ldr x8, [sp, #0x40]
    msr nzcv, x8
    ldp x14, x15, [sp, #0x30]
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x50
    ret
L_attribute_015c:
    add x8, x15, #8
    ldar x10, [x8]
    cmp x10, x13
    b.ne L_attribute_0040  // target 0x031da740
L_attribute_016c:
    ldaxr x10, [x15]
    sub x11, x10, #1
    stlxr w8, x11, [x15]
    cbnz w8, L_attribute_016c  // target 0x031da86c
L_attribute_017c:
    ldr x8, [sp, #0x40]
    msr nzcv, x8
    ldp x14, x15, [sp, #0x30]
    ldp x12, x13, [sp, #0x20]
    ldp x10, x11, [sp, #0x10]
    ldp x8, x9, [sp]
    add sp, sp, #0x50
    b #-36302860  // target 0x00f3b88c
