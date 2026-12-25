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
