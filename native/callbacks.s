// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    adrp x16, #7458816  // target 0x038f7000
    ldr x16, [x16, #0x810]
    cbz x16, L_callbacks_0030  // target 0x031da130
    stp x29, x30, [sp, #-0x20]!
    mov x29, sp
    str w0, [sp, #0x10]
    bl L_callbacks_0030  // target 0x031da130
    ldr w1, [sp, #0x10]
    ldp x29, x30, [sp], #0x20
    adrp x16, #7458816  // target 0x038f7000
    ldr x16, [x16, #0x810]
    br x16
L_callbacks_0030:
    sub sp, sp, #0x50
    b #-37957792  // target 0x00da7094
    adrp x16, #7458816  // target 0x038f7000
    ldr x16, [x16, #0x818]
    cbz x16, L_callbacks_0068  // target 0x031da168
    stp x29, x30, [sp, #-0x20]!
    mov x29, sp
    stp x0, x1, [sp, #0x10]
    bl L_callbacks_0068  // target 0x031da168
    ldp x0, x1, [sp, #0x10]
    ldp x29, x30, [sp], #0x20
    adrp x16, #7458816  // target 0x038f7000
    ldr x16, [x16, #0x818]
    br x16
L_callbacks_0068:
    b #-8865724  // target 0x029659ac
