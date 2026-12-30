// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    adrp x9, #7458816  // target 0x038f7000
    ldar w10, [x9]
    cbz w10, L_filter_0028  // target 0x031da028
    cmp w10, #0x100
    b.hi L_filter_0028  // target 0x031da028
L_filter_0014:
    ldr x11, [x9, #8]!
    cmp x11, x0
    b.eq L_filter_0030  // target 0x031da030
    subs w10, w10, #1
    b.ne L_filter_0014  // target 0x031da014
L_filter_0028:
    stp x22, x21, [sp, #-0x30]!
    b #-36136976  // target 0x00f6381c
L_filter_0030:
    mov w0, #0
    ret
