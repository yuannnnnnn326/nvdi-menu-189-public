// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    cmp w22, #7
    b.ls L_state_0168  // target 0x031dbb68
    cmp w22, #0x62
    b.hi L_state_0164  // target 0x031dbb64
    cmp x0, x26
    b.ne L_state_0164  // target 0x031dbb64
    add x8, x26, #0x170
    cmp x21, x8
    b.ne L_state_0164  // target 0x031dbb64
    ldr w8, [x21]
    cmp w8, w22
    b.ne L_state_0164  // target 0x031dbb64
    ldrb w8, [x26, #0x14c]
    cbnz w8, L_state_0164  // target 0x031dbb64
    ldr w8, [x26, #0x150]
    cbnz w8, L_state_0164  // target 0x031dbb64
    ldrb w8, [x26, #0x174]
    cmp w8, #1
    b.ne L_state_0164  // target 0x031dbb64
    adrp x9, #7454720  // target 0x038f7000
    add x9, x9, #0x900
    ldar w8, [x9]
    cmp w8, #1
    b.ne L_state_0164  // target 0x031dbb64
    ldr w8, [x9, #4]
    cmp w8, w22
    b.ne L_state_0164  // target 0x031dbb64
    ldr x8, [x9, #8]
    cmp x8, x26
    b.ne L_state_0164  // target 0x031dbb64
    ldr w8, [x9, #0x2c]
    mov w10, #0x5331
    movk w10, #0x4e4c, lsl #16
    cmp w8, w10
    b.ne L_state_0164  // target 0x031dbb64
    ldr x10, [x27]
    cbz x10, L_state_0164  // target 0x031dbb64
    ldr x10, [x10, #0xb8]
    cbz x10, L_state_0164  // target 0x031dbb64
    ldr x8, [x9, #0x10]
    cmp x8, x10
    b.ne L_state_0164  // target 0x031dbb64
    ldr x11, [x10, #0x4a0]
    cbz x11, L_state_0164  // target 0x031dbb64
    ldr x8, [x9, #0x18]
    cmp x8, x11
    b.ne L_state_0164  // target 0x031dbb64
    ldr x12, [x10, #0x4b0]
    cbz x12, L_state_0164  // target 0x031dbb64
    ldr x8, [x9, #0x20]
    cmp x8, x12
    b.ne L_state_0164  // target 0x031dbb64
    ldr w8, [x12, #0x18]
    cbnz w8, L_state_0164  // target 0x031dbb64
    ldr w8, [x10, #0x4bc]
    cmn w8, #1
    b.ne L_state_0164  // target 0x031dbb64
    ldr w13, [x9, #0x28]
    cmp w13, #0
    b.ne L_state_0164  // target 0x031dbb64
    ldr w8, [x11, #0x18]
    cmp w8, w13
    b.ne L_state_0164  // target 0x031dbb64
    cbz w13, L_state_0144  // target 0x031dbb44
    ldr x12, [x11, #0x10]
    cbz x12, L_state_0164  // target 0x031dbb64
    ldr w8, [x12, #0x18]
    cmp w8, w13
    b.lo L_state_0164  // target 0x031dbb64
    add x12, x12, #0x20
    add x14, x9, #0x30
    mov w15, #0
L_state_0120:
    ldr w8, [x12, w15, uxtw #2]
    ldr w16, [x14, w15, uxtw #2]
    cmp w8, w16
    b.ne L_state_0164  // target 0x031dbb64
    cmp w8, #1
    b.lt L_state_0164  // target 0x031dbb64
    add w15, w15, #1
    cmp w15, w13
    b.lo L_state_0120  // target 0x031dbb20
L_state_0144:
    ldaxr w8, [x9]
    cmp w8, #1
    b.ne L_state_0160  // target 0x031dbb60
    mov w8, #2
    stlxr w10, w8, [x9]
    cbnz w10, L_state_0160  // target 0x031dbb60
    b #-35445804  // target 0x0100df30
L_state_0160:
    clrex
L_state_0164:
    b #-35426748  // target 0x010129a8
L_state_0168:
    adrp x30, #-35450880  // target 0x0100c000
    add x30, x30, #0xdc4
    b #-35425316  // target 0x01012f4c
