.set noreorder
    # EABI passes floats separately. Rust o32 counts them as argument words.
    .macro call_rust func
    addiu $sp,$sp,-24
    sw $ra,20($sp)
    jal \func
    nop
    lw $ra,20($sp)
    jr $ra
    addiu $sp,$sp,24
    .endm
    .globl isle_menu
isle_menu:
    mfc1 $a2,$f12
    call_rust menu_update
    .globl isle_step
isle_step:
    move $a3,$a2
    mfc1 $a2,$f12
    call_rust map_update_gated
    .globl isle_place
isle_place:
    mfc1 $a1,$f12
    mfc1 $a2,$f13
    call_rust map_place_player
    .globl isle_house
isle_house:
    mfc1 $a3,$f12
    call_rust house_update
    .globl isle_tutorial
isle_tutorial:
    mfc1 $a3,$f12
    call_rust tutorial_update
    .globl isle_shop_tick
isle_shop_tick:
    mfc1 $a1,$f12
    call_rust shop_tick
