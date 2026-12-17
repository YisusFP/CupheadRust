    .set noreorder

    .global __o32_atan2f
__o32_atan2f:
    j     atan2f
    mov.s $f13, $f14

    .global __o32_fmodf
__o32_fmodf:
    j     fmodf
    mov.s $f13, $f14

    .global psp_core_init
psp_core_init:
    addiu $sp, $sp, -24
    sw    $ra, 20($sp)
    jal   game_init
    nop
    lw    $ra, 20($sp)
    jr    $ra
    addiu $sp, $sp, 24

    .global psp_core_update
psp_core_update:
    addiu $sp, $sp, -24
    sw    $ra, 20($sp)
    mfc1  $a2, $f12
    jal   game_update
    nop
    lw    $ra, 20($sp)
    jr    $ra
    addiu $sp, $sp, 24
