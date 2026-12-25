/* Handwritten processor routines of the cartridge boot code: the exception vector install, cache and status. */
.set noreorder
.set noat
.section .text
.globl cartInstallExceptionVector
cartInstallExceptionVector:
    addi $sp, $sp, -0x8
    sw $ra, 0x0($sp)
    lui $t0, %hi(D_800770B4 - 0x14)
    addiu $t0, $t0, %lo(D_800770B4 - 0x14)
    lui $t1, %hi(D_800770B4)
    addiu $t1, $t1, %lo(D_800770B4)
    lui $t2, (0x80000180 >> 16)
    ori $t2, $t2, (0x80000180 & 0xFFFF)
    lui $t3, %hi(D_800770B4)
    addiu $t3, $t3, %lo(D_800770B4)
.LcopyVector:
    lw $t4, 0x0($t2)
    lw $t5, 0x0($t0)
    addiu $t0, $t0, 0x4
    sw $t4, 0x0($t1)
    addiu $t1, $t1, 0x4
    sw $t5, 0x0($t2)
    bne $t0, $t3, .LcopyVector
    addiu $t2, $t2, 0x4
    lui $t0, %hi(D_800770EC - 0x14)
    addiu $t0, $t0, %lo(D_800770EC - 0x14)
    lui $t1, %hi(D_800770EC)
    addiu $t1, $t1, %lo(D_800770EC)
    lui $t2, 0x8000
    lui $t3, %hi(D_800770EC)
    addiu $t3, $t3, %lo(D_800770EC)
.LcopyRefillVector:
    lw $t4, 0x0($t2)
    lw $t5, 0x0($t0)
    addiu $t0, $t0, 0x4
    sw $t4, 0x0($t1)
    addiu $t1, $t1, 0x4
    sw $t5, 0x0($t2)
    bne $t0, $t3, .LcopyRefillVector
    addiu $t2, $t2, 0x4
    jal cartFlushDataCache
    nop
    jal cartInvalidateInstructionCache
    nop
    addiu $t0, $zero, -0x802
    lui $at, %hi(D_auto_80147388)
    sw $t0, %lo(D_auto_80147388)($at)
    lw $ra, 0x0($sp)
    jr $ra
    addi $sp, $sp, 0x8

.globl cartFlushDataCache
cartFlushDataCache:
    lui $t0, 0x8000
    addiu $t1, $t0, 0x1FF0
.LwritebackLine:
    cache 1, 0x0($t0)
    bne $t0, $t1, .LwritebackLine
    addiu $t0, $t0, 0x10
    jr $ra
    nop

.globl cartInvalidateInstructionCache
cartInvalidateInstructionCache:
    lui $t0, 0x8000
    addiu $t1, $t0, 0x3FE0
.LinvalidateLine:
    cache 0, 0x0($t0)
    bne $t0, $t1, .LinvalidateLine
    addiu $t0, $t0, 0x20
    jr $ra
    nop

.globl cartReadStatus
cartReadStatus:
    mfc0 $v0, $12
    jr $ra
    nop

.globl cartWriteStatus
cartWriteStatus:
    mtc0 $a0, $12
    jr $ra
    nop

/* The exception handler stores whole 64-bit registers. */
.set gp=64

/* Exception vector target: serves breakpoints and cartridge commands, then returns. */
.globl cartExceptionHandler
cartExceptionHandler:
    lui $k0, %hi(D_auto_80147050)
    addiu $k0, $k0, %lo(D_auto_80147050)
    sd $at, 0x328($k0)
    sd $v0, 0x330($k0)
    mfc0 $at, $13
    lw $v0, 0x338($k0)
    srl $at, $at, 2
    andi $at, $at, 0x1F
    beqz $at, .L80077250
    srlv $v0, $v0, $at
    andi $v0, $v0, 0x1
    bnez $v0, .L8007726C
    nop
.L80077240:
    ld $at, 0x328($k0)
    ld $v0, 0x330($k0)
    bgez $zero, D_800770B4
    nop
.L80077250:
    mfc0 $at, $13
    nop
    andi $at, $at, 0x800
    beqz $at, .L80077240
    nop
    bgez $zero, .L800772A4
    nop
.L8007726C:
    addiu $v0, $zero, 0x9
    bne $at, $v0, .L8007729C
    nop
    mfc0 $v0, $14
    nop
    lw $v0, 0x0($v0)
    nop
    srl $v0, $v0, 6
    addiu $at, $v0, -0x400
    bgez $at, .L8007746C
    nop
.L80077298:
    addiu $at, $zero, 0x9
.L8007729C:
    sb $at, 0x320($k0)
    sb $zero, 0x322($k0)
.L800772A4:
    addiu $at, $zero, 0x1
    sw $at, 0x33C($k0)
    ld $at, 0x328($k0)
    ld $v0, 0x330($k0)
    sd $ra, 0xF8($k0)
    jal cartExceptionSaveContext
    nop
    lui $sp, %hi(D_auto_801479D0)
    addiu $sp, $sp, %lo(D_auto_801479D0)
    jal cartCommandServerLoop
    nop
    jal cartFlushDataCache
    nop
    jal cartInvalidateInstructionCache
    nop
    lui $k0, %hi(D_auto_80147050)
    addiu $k0, $k0, %lo(D_auto_80147050)
    addiu $at, $zero, 0x1
    sb $at, 0x320($k0)
    ld $t0, 0x108($k0)
    nop
    mthi $t0
    ld $t0, 0x100($k0)
    nop
    mtlo $t0
    ld $t0, 0x178($k0)
    nop
    mtc0 $t0, $12
    ld $t0, 0x110($k0)
    nop
    mtc0 $t0, $14
    ld $t0, 0xD0($k0)
    mtc0 $t0, $30
    ld $t0, 0x178($k0)
    lui $t1, (0x20000000 >> 16)
    and $t1, $t1, $t0
    beqz $t1, .L800773E8
    nop
    lw $t0, 0x318($k0)
    nop
    ctc1 $t0, $0
    lw $t0, 0x31C($k0)
    nop
    ctc1 $t0, $31
    ldc1 $f0, 0x218($k0)
    ldc1 $f2, 0x228($k0)
    ldc1 $f4, 0x238($k0)
    ldc1 $f6, 0x248($k0)
    ldc1 $f8, 0x258($k0)
    ldc1 $f10, 0x268($k0)
    ldc1 $f12, 0x278($k0)
    ldc1 $f14, 0x288($k0)
    ldc1 $f16, 0x298($k0)
    ldc1 $f18, 0x2A8($k0)
    ldc1 $f20, 0x2B8($k0)
    ldc1 $f22, 0x2C8($k0)
    ldc1 $f24, 0x2D8($k0)
    ldc1 $f26, 0x2E8($k0)
    ldc1 $f28, 0x2F8($k0)
    ldc1 $f30, 0x308($k0)
    ld $t0, 0x178($k0)
    lui $t1, (0x4000000 >> 16)
    and $t1, $t1, $t0
    beqz $t1, .L800773E8
    nop
    ldc1 $f1, 0x220($k0)
    ldc1 $f3, 0x230($k0)
    ldc1 $f5, 0x240($k0)
    ldc1 $f7, 0x250($k0)
    ldc1 $f9, 0x260($k0)
    ldc1 $f11, 0x270($k0)
    ldc1 $f13, 0x280($k0)
    ldc1 $f15, 0x290($k0)
    ldc1 $f17, 0x2A0($k0)
    ldc1 $f19, 0x2B0($k0)
    ldc1 $f21, 0x2C0($k0)
    ldc1 $f23, 0x2D0($k0)
    ldc1 $f25, 0x2E0($k0)
    ldc1 $f27, 0x2F0($k0)
    ldc1 $f29, 0x300($k0)
    ldc1 $f31, 0x310($k0)
.L800773E8:
    ld $at, 0x8($k0)
    ld $v0, 0x10($k0)
    ld $v1, 0x18($k0)
    ld $a0, 0x20($k0)
    ld $a1, 0x28($k0)
    ld $a2, 0x30($k0)
    ld $a3, 0x38($k0)
    ld $t0, 0x40($k0)
    ld $t1, 0x48($k0)
    ld $t2, 0x50($k0)
    ld $t3, 0x58($k0)
    ld $t4, 0x60($k0)
    ld $t5, 0x68($k0)
    ld $t6, 0x70($k0)
    ld $t7, 0x78($k0)
    ld $s0, 0x80($k0)
    ld $s1, 0x88($k0)
    ld $s2, 0x90($k0)
    ld $s3, 0x98($k0)
    ld $s4, 0xA0($k0)
    ld $s5, 0xA8($k0)
    ld $s6, 0xB0($k0)
    ld $s7, 0xB8($k0)
    ld $t8, 0xC0($k0)
    ld $t9, 0xC8($k0)
    ld $k1, 0xD8($k0)
    ld $gp, 0xE0($k0)
    ld $sp, 0xE8($k0)
    ld $s8, 0xF0($k0)
    ld $ra, 0xF8($k0)
    sw $zero, 0x33C($k0)
    mfc0 $k0, $30
    eret
.L8007746C:
    addiu $at, $v0, -0x409
    bgez $at, .L80077298
    nop
    lui $at, %hi(.L8007749C)
    addiu $at, $at, %lo(.L8007749C)
    addiu $v0, $v0, -0x400
    sll $v0, $v0, 2
    addu $v0, $v0, $at
    lw $v0, 0x0($v0)
    nop
    jr $v0
    nop
.L8007749C:
    .word .L800774C0
    .word .L80077518
    .word .L80077524
    .word .L80077298
    .word .L80077530
    .word .L80077538
    .word .L800775C8
    .word .L800775D4
    .word .L800775F0
.L800774C0:
    lw $at, 0x33C($k0)
    nop
    bnez $at, .L80077600
    nop
    addiu $at, $zero, 0x64
.L800774D4:
    bnez $at, .L800774D4
    addi $at, $at, -0x1
    lui $at, (0xA4600010 >> 16)
    ori $at, $at, (0xA4600010 & 0xFFFF)
.L800774E4:
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x3
    bnez $v0, .L800774E4
    nop
    lui $at, (0xB1FFFFF0 >> 16)
    ori $at, $at, (0xB1FFFFF0 & 0xFFFF)
    lw $at, 0x0($at)
    nop
    beqz $at, .L80077600
    nop
    bgez $zero, .L800772A4
    nop
.L80077518:
    addiu $at, $zero, -0x1
    j .L8007729C
    nop
.L80077524:
    addiu $at, $zero, -0x1
    j .L8007729C
    nop
.L80077530:
    j .L80077298
    nop
.L80077538:
    sd $v1, 0x18($k0)
    sd $a0, 0x20($k0)
    sd $ra, 0xF8($k0)
    bgezal $zero, .LrestoreVectors
    nop
    ld $ra, 0xF8($k0)
    ld $a0, 0x20($k0)
    bgez $zero, .L80077600
    ld $v1, 0x18($k0)
.LrestoreVectors:
    lui $v1, (0x80000180 >> 16)
    ori $v1, $v1, (0x80000180 & 0xFFFF)
    lui $v0, %hi(D_800770B4)
    addiu $v0, $v0, %lo(D_800770B4)
    addi $a0, $v0, 0x14
.L80077570:
    lw $at, 0x0($v0)
    addi $v0, $v0, 0x4
    sw $at, 0x0($v1)
    addi $v1, $v1, 0x4
    bne $v0, $a0, .L80077570
    nop
    lui $v1, 0x8000
    lui $v0, %hi(D_800770EC)
    addiu $v0, $v0, %lo(D_800770EC)
    addi $a0, $v0, 0x14
.L80077598:
    lw $at, 0x0($v0)
    addi $v0, $v0, 0x4
    sw $at, 0x0($v1)
    addi $v1, $v1, 0x4
    bne $v0, $a0, .L80077598
    nop
    jal cartFlushDataCache
    nop
    jal cartInvalidateInstructionCache
    nop
    jr $ra
    nop
.L800775C8:
    sw $a0, 0x338($k0)
    j .L80077600
    nop
.L800775D4:
    mfc0 $at, $14
    nop
    addiu $at, $at, 0x4
    mtc0 $at, $14
    addiu $at, $zero, 0x0
    j .L8007729C
    nop
.L800775F0:
    lui $v0, %hi(cartProbeMemorySize)
    addiu $v0, $v0, %lo(cartProbeMemorySize)
    j .L80077604
    nop
.L80077600:
    ld $v0, 0x330($k0)
.L80077604:
    mfc0 $at, $14
    nop
    addiu $at, $at, 0x4
    mtc0 $at, $14
    ld $at, 0x328($k0)
    mfc0 $k0, $30
    eret

/* Store the interrupted registers in the context area that $k0 points at. */
.globl cartExceptionSaveContext
cartExceptionSaveContext:
    sd $zero, 0x0($k0)
    sd $at, 0x8($k0)
    sd $v0, 0x10($k0)
    sd $v1, 0x18($k0)
    sd $a0, 0x20($k0)
    sd $a1, 0x28($k0)
    sd $a2, 0x30($k0)
    sd $a3, 0x38($k0)
    sd $t0, 0x40($k0)
    sd $t1, 0x48($k0)
    sd $t2, 0x50($k0)
    sd $t3, 0x58($k0)
    sd $t4, 0x60($k0)
    sd $t5, 0x68($k0)
    sd $t6, 0x70($k0)
    sd $t7, 0x78($k0)
    sd $s0, 0x80($k0)
    sd $s1, 0x88($k0)
    sd $s2, 0x90($k0)
    sd $s3, 0x98($k0)
    sd $s4, 0xA0($k0)
    sd $s5, 0xA8($k0)
    sd $s6, 0xB0($k0)
    sd $s7, 0xB8($k0)
    sd $t8, 0xC0($k0)
    sd $t9, 0xC8($k0)
    sd $k1, 0xD8($k0)
    sd $gp, 0xE0($k0)
    sd $sp, 0xE8($k0)
    sd $s8, 0xF0($k0)
    mfc0 $t0, $30
    sd $t0, 0xD0($k0)
    mflo $t0
    sd $t0, 0x100($k0)
    mfhi $t0
    sd $t0, 0x108($k0)
    mfc0 $t0, $0
    nop
    sd $t0, 0x118($k0)
    mfc0 $t0, $1
    nop
    sd $t0, 0x120($k0)
    mfc0 $t0, $2
    nop
    sd $t0, 0x128($k0)
    mfc0 $t0, $3
    nop
    sd $t0, 0x130($k0)
    mfc0 $t0, $4
    nop
    sd $t0, 0x138($k0)
    mfc0 $t0, $5
    nop
    sd $t0, 0x140($k0)
    mfc0 $t0, $6
    nop
    sd $t0, 0x148($k0)
    mfc0 $t0, $7
    nop
    sd $t0, 0x150($k0)
    mfc0 $t0, $8
    nop
    sd $t0, 0x158($k0)
    mfc0 $t0, $9
    nop
    sd $t0, 0x160($k0)
    mfc0 $t0, $10
    nop
    sd $t0, 0x168($k0)
    mfc0 $t0, $11
    nop
    sd $t0, 0x170($k0)
    mfc0 $t0, $12
    nop
    sd $t0, 0x178($k0)
    mfc0 $t0, $13
    nop
    sd $t0, 0x180($k0)
    mfc0 $t0, $14
    nop
    sd $t0, 0x188($k0)
    mfc0 $t0, $15
    nop
    sd $t0, 0x190($k0)
    mfc0 $t0, $16
    nop
    sd $t0, 0x198($k0)
    mfc0 $t0, $17
    nop
    sd $t0, 0x1A0($k0)
    mfc0 $t0, $18
    nop
    sd $t0, 0x1A8($k0)
    mfc0 $t0, $19
    nop
    sd $t0, 0x1B0($k0)
    mfc0 $t0, $20
    nop
    sd $t0, 0x1B8($k0)
    mfc0 $t0, $21
    nop
    sd $t0, 0x1C0($k0)
    mfc0 $t0, $22
    nop
    sd $t0, 0x1C8($k0)
    mfc0 $t0, $23
    nop
    sd $t0, 0x1D0($k0)
    mfc0 $t0, $24
    nop
    sd $t0, 0x1D8($k0)
    mfc0 $t0, $25
    nop
    sd $t0, 0x1E0($k0)
    mfc0 $t0, $26
    nop
    sd $t0, 0x1E8($k0)
    mfc0 $t0, $27
    nop
    sd $t0, 0x1F0($k0)
    mfc0 $t0, $28
    nop
    sd $t0, 0x1F8($k0)
    mfc0 $t0, $29
    nop
    sd $t0, 0x200($k0)
    mfc0 $t0, $30
    nop
    sd $t0, 0x208($k0)
    mfc0 $t0, $31
    nop
    sd $t0, 0x210($k0)
    ld $t0, 0x178($k0)
    lui $t1, (0x20000000 >> 16)
    and $t1, $t1, $t0
    beqz $t1, .L800778F0
    nop
    cfc1 $t0, $0
    nop
    sw $t0, 0x318($k0)
    cfc1 $t0, $31
    nop
    sw $t0, 0x31C($k0)
    sdc1 $f0, 0x218($k0)
    sdc1 $f2, 0x228($k0)
    sdc1 $f4, 0x238($k0)
    sdc1 $f6, 0x248($k0)
    sdc1 $f8, 0x258($k0)
    sdc1 $f10, 0x268($k0)
    sdc1 $f12, 0x278($k0)
    sdc1 $f14, 0x288($k0)
    sdc1 $f16, 0x298($k0)
    sdc1 $f18, 0x2A8($k0)
    sdc1 $f20, 0x2B8($k0)
    sdc1 $f22, 0x2C8($k0)
    sdc1 $f24, 0x2D8($k0)
    sdc1 $f26, 0x2E8($k0)
    sdc1 $f28, 0x2F8($k0)
    sdc1 $f30, 0x308($k0)
    ld $t0, 0x178($k0)
    lui $t1, (0x4000000 >> 16)
    and $t1, $t1, $t0
    beqz $t1, .L800778F0
    nop
    sdc1 $f1, 0x220($k0)
    sdc1 $f3, 0x230($k0)
    sdc1 $f5, 0x240($k0)
    sdc1 $f7, 0x250($k0)
    sdc1 $f9, 0x260($k0)
    sdc1 $f11, 0x270($k0)
    sdc1 $f13, 0x280($k0)
    sdc1 $f15, 0x290($k0)
    sdc1 $f17, 0x2A0($k0)
    sdc1 $f19, 0x2B0($k0)
    sdc1 $f21, 0x2C0($k0)
    sdc1 $f23, 0x2D0($k0)
    sdc1 $f25, 0x2E0($k0)
    sdc1 $f27, 0x2F0($k0)
    sdc1 $f29, 0x300($k0)
    sdc1 $f31, 0x310($k0)
.L800778F0:
    ld $t0, 0x178($k0)
    nop
    andi $t0, $t0, 0x4
    bnez $t0, .L80077910
    nop
    ld $t0, 0x188($k0)
    j .L80077918
    nop
.L80077910:
    ld $t0, 0x208($k0)
    nop
.L80077918:
    sd $t0, 0x110($k0)
    jr $ra
    nop

/* Three words the cartridge holds after the routine. */
    addi $t7, $k1, 0x2F18
    ldc2 $23, 0x5058($s8)
    lb $a3, 0x1810($s1)
