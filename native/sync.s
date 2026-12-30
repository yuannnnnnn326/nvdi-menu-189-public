// 1.89 ARM64. Local jumps use labels. External deltas refer to the fixed game layout.
.text
.p2align 2
    adrp x16, #7454720  // target 0x038f7000
    add x16, x16, #0x880
    ldar x17, [x16]
    cbz x17, L_sync_0020  // target 0x031db920
    cmp x17, x19
    b.ne L_sync_0020  // target 0x031db920
    mov w0, #0
    ret
L_sync_0020:
    b #-36722620  // target 0x00ed6164
