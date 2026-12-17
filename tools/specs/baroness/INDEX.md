# Indice de Acciones / Ataques — Baroness

Lee primero `00_overview.md` (propiedades y campos). Luego pasa a la IA **solo el archivo de la accion que vas a implementar**:

| # | Archivo | Clase | Metodos C# | Audios | Estados Animator |
|---|---|---|---|---|---|
| 01 | [actions/01_baronesslevel_pickminibosses.md](actions/01_baronesslevel_pickminibosses.md) | `BaronessLevel` | `PickMiniBosses, pickminibosses_cr` | - | - |
| 02 | [actions/02_baronesslevel_update_current_boss.md](actions/02_baronesslevel_update_current_boss.md) | `BaronessLevel` | `update_current_boss_cr` | - | - |
| 03 | [actions/03_baronesslevel_setuptimeline.md](actions/03_baronesslevel_setuptimeline.md) | `BaronessLevel` | `SetUpTimeline` | - | - |
| 04 | [actions/04_baronesslevel_onstatechanged.md](actions/04_baronesslevel_onstatechanged.md) | `BaronessLevel` | `OnStateChanged` | - | - |
| 05 | [actions/05_baronesslevel_onlevelstart.md](actions/05_baronesslevel_onlevelstart.md) | `BaronessLevel` | `OnLevelStart` | - | - |
| 06 | [actions/06_baronesslevel_baronesspattern.md](actions/06_baronesslevel_baronesspattern.md) | `BaronessLevel` | `baronessPattern_cr` | - | - |
| 07 | [actions/07_baronesslevel_nextpattern.md](actions/07_baronesslevel_nextpattern.md) | `BaronessLevel` | `nextPattern_cr` | - | - |
| 08 | [actions/08_baronesslevel_chase.md](actions/08_baronesslevel_chase.md) | `BaronessLevel` | `chase_cr` | - | Castle_Chase, Castle_Chase_Arms, Castle_Chase_Arms_Death |
| 09 | [actions/09_baroness_ondamagetaken.md](actions/09_baroness_ondamagetaken.md) | `Baroness` | `OnDamageTaken` | - | - |
| 10 | [actions/10_baroness_getproperties.md](actions/10_baroness_getproperties.md) | `Baroness` | `getProperties` | - | - |
| 11 | [actions/11_baroness_shootcounter.md](actions/11_baroness_shootcounter.md) | `Baroness` | `ShootCounter` | - | - |
| 12 | [actions/12_baroness_popupcounter.md](actions/12_baroness_popupcounter.md) | `Baroness` | `PopUpCounter` | - | - |
| 13 | [actions/13_baroness_transformcounter.md](actions/13_baroness_transformcounter.md) | `Baroness` | `TransformCounter` | - | - |
| 14 | [actions/14_baroness_fireprojectilebunch.md](actions/14_baroness_fireprojectilebunch.md) | `Baroness` | `FireProjectileBunch` | level_baroness_gun_fire | - |
| 15 | [actions/15_baroness_firefinalprojectile.md](actions/15_baroness_firefinalprojectile.md) | `Baroness` | `FireFinalProjectile` | - | - |
| 16 | [actions/16_baroness_soundvoiceangry.md](actions/16_baroness_soundvoiceangry.md) | `Baroness` | `SoundVoiceAngry` | level_baroness_voice_angry | - |
| 17 | [actions/17_baroness_soundvoiceeffort.md](actions/17_baroness_soundvoiceeffort.md) | `Baroness` | `SoundVoiceEffort` | level_baroness_voice_effort | - |
| 18 | [actions/18_baroness_soundvoicecastleyank.md](actions/18_baroness_soundvoicecastleyank.md) | `Baroness` | `SoundVoiceCastleyank` | level_baroness_voice_castleyank | - |
| 19 | [actions/19_baroness_soundvoiceintroa.md](actions/19_baroness_soundvoiceintroa.md) | `Baroness` | `SoundVoiceIntroA` | level_baroness_voice_intro_a | - |
| 20 | [actions/20_baroness_soundvoiceintrob.md](actions/20_baroness_soundvoiceintrob.md) | `Baroness` | `SoundVoiceIntroB` | level_baroness_voice_intro_b | - |
| 21 | [actions/21_baronessprojectile_oncollisionplayer.md](actions/21_baronessprojectile_oncollisionplayer.md) | `BaronessProjectile` | `OnCollisionPlayer` | - | - |
| 22 | [actions/22_baronessprojectile_ondamagetaken.md](actions/22_baronessprojectile_ondamagetaken.md) | `BaronessProjectile` | `OnDamageTaken` | - | - |
| 23 | [actions/23_baronessprojectile_die.md](actions/23_baronessprojectile_die.md) | `BaronessProjectile` | `Die` | - | - |
| 24 | [actions/24_baronessprojectilebunch_init.md](actions/24_baronessprojectilebunch_init.md) | `BaronessProjectileBunch` | `Init` | - | - |
| 25 | [actions/25_baronessprojectilebunch_killprojectilebunch.md](actions/25_baronessprojectilebunch_killprojectilebunch.md) | `BaronessProjectileBunch` | `KillProjectileBunch` | - | - |
| 26 | [actions/26_baronessprojectilebunch_scale_up.md](actions/26_baronessprojectilebunch_scale_up.md) | `BaronessProjectileBunch` | `scale_up_cr` | - | - |
| 27 | [actions/27_baronessprojectilebunch_dying.md](actions/27_baronessprojectilebunch_dying.md) | `BaronessProjectileBunch` | `Dying` | - | - |
| 28 | [actions/28_candycorn_oncollisionplayer.md](actions/28_candycorn_oncollisionplayer.md) | `CandyCorn` | `OnCollisionPlayer` | - | - |
| 29 | [actions/29_candycorn_init.md](actions/29_candycorn_init.md) | `CandyCorn` | `Init` | - | - |
| 30 | [actions/30_candycorn_ondamagetaken.md](actions/30_candycorn_ondamagetaken.md) | `CandyCorn` | `OnDamageTaken` | - | - |
| 31 | [actions/31_candycorn_switchlayer.md](actions/31_candycorn_switchlayer.md) | `CandyCorn` | `switchLayer_cr` | - | - |
| 32 | [actions/32_candycorn_spawnminis.md](actions/32_candycorn_spawnminis.md) | `CandyCorn` | `spawnMinis_cr` | - | - |
| 33 | [actions/33_candycorn_movealongx.md](actions/33_candycorn_movealongx.md) | `CandyCorn` | `MoveAlongX` | - | - |
| 34 | [actions/34_candycorn_movealongy.md](actions/34_candycorn_movealongy.md) | `CandyCorn` | `MoveAlongY` | - | - |
| 35 | [actions/35_candycorn_checkifswitch.md](actions/35_candycorn_checkifswitch.md) | `CandyCorn` | `checkIfSwitch` | - | - |
| 36 | [actions/36_candycorn_switch.md](actions/36_candycorn_switch.md) | `CandyCorn` | `switch_cr` | - | - |
| 37 | [actions/37_candycorn_startdeath.md](actions/37_candycorn_startdeath.md) | `CandyCorn` | `StartDeath` | - | - |
| 38 | [actions/38_candycorn_death.md](actions/38_candycorn_death.md) | `CandyCorn` | `death_cr` | - | Death, Death_End, Death_Start, Death... |
| 39 | [actions/39_candycorn_soundcandycornbite.md](actions/39_candycorn_soundcandycornbite.md) | `CandyCorn` | `SoundCandyCornBite` | level_baroness_candycorn_bite | - |
| 40 | [actions/40_candycornmini_oncollisionplayer.md](actions/40_candycornmini_oncollisionplayer.md) | `CandyCornMini` | `OnCollisionPlayer` | - | - |
| 41 | [actions/41_candycornmini_init.md](actions/41_candycornmini_init.md) | `CandyCornMini` | `Init` | - | - |
| 42 | [actions/42_candycornmini_hitpausecoefficient.md](actions/42_candycornmini_hitpausecoefficient.md) | `CandyCornMini` | `hitPauseCoefficient` | - | - |
| 43 | [actions/43_candycornmini_ondamagetaken.md](actions/43_candycornmini_ondamagetaken.md) | `CandyCornMini` | `OnDamageTaken` | - | - |
| 44 | [actions/44_candycornmini_die.md](actions/44_candycornmini_die.md) | `CandyCornMini` | `Die` | - | - |
| 45 | [actions/45_candycornmini_soundcandycornminibite.md](actions/45_candycornmini_soundcandycornminibite.md) | `CandyCornMini` | `SoundCandyCornMiniBite` | level_baroness_candycorn_mini_bite | - |
| 46 | [actions/46_castle_ondamagetaken.md](actions/46_castle_ondamagetaken.md) | `Castle` | `OnDamageTaken` | - | - |
| 47 | [actions/47_castle_startintro.md](actions/47_castle_startintro.md) | `Castle` | `StartIntro` | - | - |
| 48 | [actions/48_castle_intro.md](actions/48_castle_intro.md) | `Castle` | `intro_cr` | level_baroness_castle_gate_open | Castle_Open, Castle_Open_Loop, Baroness_Intro_Start, Baroness_Intro |
| 49 | [actions/49_castle_oncollisionplayer.md](actions/49_castle_oncollisionplayer.md) | `Castle` | `OnCollisionPlayer` | - | - |
| 50 | [actions/50_castle_startopen.md](actions/50_castle_startopen.md) | `Castle` | `StartOpen` | - | - |
| 51 | [actions/51_castle_seteyes.md](actions/51_castle_seteyes.md) | `Castle` | `SetEyes` | - | Castle_Open_Loop, Castle_Close, Closed, Castle_Open_Eyes_Loop |
| 52 | [actions/52_castle_open.md](actions/52_castle_open.md) | `Castle` | `open_cr` | level_baroness_castle_gate_close, level_baroness_castle_gate_open, level_baroness_stick_head_pop | Idle, Castle_Open, Castle_Open_Loop, Castle_Close... |
| 53 | [actions/53_castle_blink.md](actions/53_castle_blink.md) | `Castle` | `Blink` | - | Blink |
| 54 | [actions/54_castle_spawngumball.md](actions/54_castle_spawngumball.md) | `Castle` | `SpawnGumball` | - | - |
| 55 | [actions/55_castle_spawnwaffle.md](actions/55_castle_spawnwaffle.md) | `Castle` | `SpawnWaffle` | - | - |
| 56 | [actions/56_castle_spawncandycorn.md](actions/56_castle_spawncandycorn.md) | `Castle` | `SpawnCandyCorn` | - | - |
| 57 | [actions/57_castle_spawncupcake.md](actions/57_castle_spawncupcake.md) | `Castle` | `SpawnCupcake` | - | - |
| 58 | [actions/58_castle_spawnjawbreaker.md](actions/58_castle_spawnjawbreaker.md) | `Castle` | `SpawnJawbreaker` | - | - |
| 59 | [actions/59_castle_startbaronessshoot.md](actions/59_castle_startbaronessshoot.md) | `Castle` | `StartBaronessShoot` | - | - |
| 60 | [actions/60_castle_shoot.md](actions/60_castle_shoot.md) | `Castle` | `shoot_cr` | level_baroness_stick_head_closed, level_baroness_stick_head_open | Idle, Castle_Open_Loop, Castle_Close, Baroness_Pop_Up... |
| 61 | [actions/61_castle_shoot_easy.md](actions/61_castle_shoot_easy.md) | `Castle` | `shoot_easy_cr` | level_baroness_stick_head_open | Idle, Castle_Open_Loop, Castle_Close, Castle_Death_Easy... |
| 62 | [actions/62_castle_startjellybeans.md](actions/62_castle_startjellybeans.md) | `Castle` | `StartJellybeans` | - | - |
| 63 | [actions/63_castle_spawnjellybeans.md](actions/63_castle_spawnjellybeans.md) | `Castle` | `SpawnJellyBeans, spawnJellybeans_cr` | - | - |
| 64 | [actions/64_castle_startdeatheasy.md](actions/64_castle_startdeatheasy.md) | `Castle` | `StartDeathEasy` | - | - |
| 65 | [actions/65_castle_death_easy.md](actions/65_castle_death_easy.md) | `Castle` | `death_easy_cr` | - | Death, Death_End, Death_Start, Death... |
| 66 | [actions/66_castle_startdeath.md](actions/66_castle_startdeath.md) | `Castle` | `StartDeath` | - | - |
| 67 | [actions/67_castle_death.md](actions/67_castle_death.md) | `Castle` | `death_cr` | - | Death, Death_End, Death_Start, Death... |
| 68 | [actions/68_castle_startchase.md](actions/68_castle_startchase.md) | `Castle` | `StartChase` | - | - |
| 69 | [actions/69_castle_chase_intro.md](actions/69_castle_chase_intro.md) | `Castle` | `chase_intro_cr` | level_baroness_grab_castle | Idle, Castle_Transition_4, Castle_Transition_10, Castle_Transition_11... |
| 70 | [actions/70_castle_pausescroll.md](actions/70_castle_pausescroll.md) | `Castle` | `PauseScroll` | - | - |
| 71 | [actions/71_castle_activateteeth.md](actions/71_castle_activateteeth.md) | `Castle` | `ActivateTeeth` | - | Off, Castle_Chase_Arms, Castle_Chase_Arms_Death |
| 72 | [actions/72_castle_hitcastleframe.md](actions/72_castle_hitcastleframe.md) | `Castle` | `HitCastleFrame` | - | - |
| 73 | [actions/73_castle_transitioncounter.md](actions/73_castle_transitioncounter.md) | `Castle` | `TransitionCounter` | - | - |
| 74 | [actions/74_castle_switchlayerstodefault.md](actions/74_castle_switchlayerstodefault.md) | `Castle` | `SwitchLayersToDefault` | - | - |
| 75 | [actions/75_castle_handle_scroll.md](actions/75_castle_handle_scroll.md) | `Castle` | `handle_scroll_cr` | - | - |
| 76 | [actions/76_castle_handssound.md](actions/76_castle_handssound.md) | `Castle` | `HandsSound` | level_baroness_castle_hands | - |
| 77 | [actions/77_castle_castleroar.md](actions/77_castle_castleroar.md) | `Castle` | `CastleRoar` | level_baroness_castle_roar | - |
| 78 | [actions/78_castle_pointsound.md](actions/78_castle_pointsound.md) | `Castle` | `PointSound` | level_baroness_go_castle | - |
| 79 | [actions/79_castle_peppermint.md](actions/79_castle_peppermint.md) | `Castle` | `peppermint_cr` | - | Peppermint, Peppermint_Shadow_Shine |
| 80 | [actions/80_castle_openteeth.md](actions/80_castle_openteeth.md) | `Castle` | `OpenTeeth` | - | - |
| 81 | [actions/81_castle_open_teeth.md](actions/81_castle_open_teeth.md) | `Castle` | `open_teeth_cr` | - | Castle_Open, Castle_Open_Loop, Closed, Castle_Open_Eyes_Loop 0... |
| 82 | [actions/82_castle_closeteeth.md](actions/82_castle_closeteeth.md) | `Castle` | `CloseTeeth` | - | Closed, Castle_Teeth_Open, Castle_Teeth_Close, Teeth_Off_Open |
| 83 | [actions/83_castle_hideteeth.md](actions/83_castle_hideteeth.md) | `Castle` | `HideTeeth` | - | - |
| 84 | [actions/84_castle_showteeth.md](actions/84_castle_showteeth.md) | `Castle` | `ShowTeeth` | - | - |
| 85 | [actions/85_castle_final_shoot.md](actions/85_castle_final_shoot.md) | `Castle` | `final_shoot_cr` | - | Castle_Chase, Castle_Toss, Baroness_Shoot |
| 86 | [actions/86_castle_firehead.md](actions/86_castle_firehead.md) | `Castle` | `FireHead` | - | Castle_Chase, Castle_Toss |
| 87 | [actions/87_cupcake_init.md](actions/87_cupcake_init.md) | `Cupcake` | `Init` | - | - |
| 88 | [actions/88_cupcake_ondamagetaken.md](actions/88_cupcake_ondamagetaken.md) | `Cupcake` | `OnDamageTaken` | - | - |
| 89 | [actions/89_cupcake_oncollisionplayer.md](actions/89_cupcake_oncollisionplayer.md) | `Cupcake` | `OnCollisionPlayer` | - | - |
| 90 | [actions/90_cupcake_hitpausecoefficient.md](actions/90_cupcake_hitpausecoefficient.md) | `Cupcake` | `hitPauseCoefficient` | - | - |
| 91 | [actions/91_cupcake_setlaunchoffset.md](actions/91_cupcake_setlaunchoffset.md) | `Cupcake` | `SetLaunchOffset` | - | - |
| 92 | [actions/92_cupcake_moving.md](actions/92_cupcake_moving.md) | `Cupcake` | `moving_cr` | - | Slam_Start, Slam_Up, Slam_Curl, Slam_Fall... |
| 93 | [actions/93_cupcake_goingup.md](actions/93_cupcake_goingup.md) | `Cupcake` | `GoingUp` | - | - |
| 94 | [actions/94_cupcake_goingdown.md](actions/94_cupcake_goingdown.md) | `Cupcake` | `GoingDown` | - | - |
| 95 | [actions/95_cupcake_boundarycheck.md](actions/95_cupcake_boundarycheck.md) | `Cupcake` | `BoundaryCheck` | - | - |
| 96 | [actions/96_cupcake_select_x_speed.md](actions/96_cupcake_select_x_speed.md) | `Cupcake` | `select_x_speed_cr` | - | - |
| 97 | [actions/97_cupcake_firebullets.md](actions/97_cupcake_firebullets.md) | `Cupcake` | `FireBullets` | - | - |
| 98 | [actions/98_cupcake_startsplashes.md](actions/98_cupcake_startsplashes.md) | `Cupcake` | `StartSplashes` | - | - |
| 99 | [actions/99_cupcake_splash.md](actions/99_cupcake_splash.md) | `Cupcake` | `splash_cr` | - | - |
| 100 | [actions/100_cupcake_startdeath.md](actions/100_cupcake_startdeath.md) | `Cupcake` | `StartDeath` | - | - |
| 101 | [actions/101_cupcake_death.md](actions/101_cupcake_death.md) | `Cupcake` | `death_cr` | - | Death, Death_End, Death_Start, Death... |
| 102 | [actions/102_cupcake_soundcupcakejump.md](actions/102_cupcake_soundcupcakejump.md) | `Cupcake` | `SoundCupcakeJump` | level_baroness_cupcake_jump | - |
| 103 | [actions/103_cupcake_soundcupcakeland.md](actions/103_cupcake_soundcupcakeland.md) | `Cupcake` | `SoundCupcakeLand` | level_baroness_cupcake_land | - |
| 104 | [actions/104_cupcake_soundcupcakespin.md](actions/104_cupcake_soundcupcakespin.md) | `Cupcake` | `SoundCupcakeSpin` | level_baroness_cupcake_spin | - |
| 105 | [actions/105_followingprojectile_init.md](actions/105_followingprojectile_init.md) | `FollowingProjectile` | `Init` | - | - |
| 106 | [actions/106_followingprojectile_killprojectile.md](actions/106_followingprojectile_killprojectile.md) | `FollowingProjectile` | `KillProjectile` | - | - |
| 107 | [actions/107_followingprojectile_oncollisionplayer.md](actions/107_followingprojectile_oncollisionplayer.md) | `FollowingProjectile` | `OnCollisionPlayer` | - | - |
| 108 | [actions/108_followingprojectile_move.md](actions/108_followingprojectile_move.md) | `FollowingProjectile` | `move_cr` | - | Loop_Move |
| 109 | [actions/109_followingprojectile_die.md](actions/109_followingprojectile_die.md) | `FollowingProjectile` | `Die` | - | - |
| 110 | [actions/110_foregroundchange_start_phase2.md](actions/110_foregroundchange_start_phase2.md) | `ForegroundChange` | `start_phase2_cr` | - | - |
| 111 | [actions/111_foregroundchange_startloop.md](actions/111_foregroundchange_startloop.md) | `ForegroundChange` | `StartLoop` | - | - |
| 112 | [actions/112_foregroundchange_loop.md](actions/112_foregroundchange_loop.md) | `ForegroundChange` | `loop_cr` | - | Loop_Move, Castle_Open_Loop, Castle_Transition_6_Loop, Castle_Open_Eyes_Loop 0... |
| 113 | [actions/113_foregroundchange_onspawn.md](actions/113_foregroundchange_onspawn.md) | `ForegroundChange` | `OnSpawn` | - | - |
| 114 | [actions/114_gumball_init.md](actions/114_gumball_init.md) | `Gumball` | `Init` | - | - |
| 115 | [actions/115_gumball_leaving_castle.md](actions/115_gumball_leaving_castle.md) | `Gumball` | `leaving_castle_cr` | - | Castle_Open, Castle_Open_Loop, Castle_Close, Castle_Transition_4... |
| 116 | [actions/116_gumball_switch_child.md](actions/116_gumball_switch_child.md) | `Gumball` | `switch_child_cr` | - | - |
| 117 | [actions/117_gumball_oncollisionplayer.md](actions/117_gumball_oncollisionplayer.md) | `Gumball` | `OnCollisionPlayer` | - | - |
| 118 | [actions/118_gumball_ondamagetaken.md](actions/118_gumball_ondamagetaken.md) | `Gumball` | `OnDamageTaken` | - | - |
| 119 | [actions/119_gumball_move.md](actions/119_gumball_move.md) | `Gumball` | `move_cr` | level_baroness_gumball_feet_loop | Loop_Move, Turn, Waffle_Turn, Waffle_Flap... |
| 120 | [actions/120_gumball_switch.md](actions/120_gumball_switch.md) | `Gumball` | `Switch` | - | Loop_Move, Turn, Waffle_Turn, Waffle_Flap... |
| 121 | [actions/121_gumball_on.md](actions/121_gumball_on.md) | `Gumball` | `on_cr` | level_baroness_gumball_shoot_loop | Closed, Castle_Teeth_Open, Castle_Teeth_Close, Teeth_Off_Open |
| 122 | [actions/122_gumball_fireprojectiles.md](actions/122_gumball_fireprojectiles.md) | `Gumball` | `fireProjectiles` | - | - |
| 123 | [actions/123_gumball_gumball_off_timer.md](actions/123_gumball_gumball_off_timer.md) | `Gumball` | `gumball_off_timer_cr` | level_baroness_gumball_shoot_loop | Teeth_Off_Open, Off, Off, Off... |
| 124 | [actions/124_gumball_death.md](actions/124_gumball_death.md) | `Gumball` | `death_cr` | - | Death, Death_End, Death_Start, Death... |
| 125 | [actions/125_gumball_soundgumballlidopen.md](actions/125_gumball_soundgumballlidopen.md) | `Gumball` | `SoundGumballLidOpen` | level_baroness_gumball_lid_open | - |
| 126 | [actions/126_gumball_soundgumballlidclose.md](actions/126_gumball_soundgumballlidclose.md) | `Gumball` | `SoundGumballLidClose` | level_baroness_gumball_lid_close | - |
| 127 | [actions/127_gumballprojectile_create.md](actions/127_gumballprojectile_create.md) | `GumballProjectile` | `Create` | - | - |
| 128 | [actions/128_gumballprojectile_oncollisionplayer.md](actions/128_gumballprojectile_oncollisionplayer.md) | `GumballProjectile` | `OnCollisionPlayer` | - | - |
| 129 | [actions/129_gumballprojectile_spawn_trail.md](actions/129_gumballprojectile_spawn_trail.md) | `GumballProjectile` | `spawn_trail_cr` | - | - |
| 130 | [actions/130_gumballprojectile_die.md](actions/130_gumballprojectile_die.md) | `GumballProjectile` | `Die` | - | Death, Death_End, Death_Start, Death... |
| 131 | [actions/131_gumballprojectile_kill.md](actions/131_gumballprojectile_kill.md) | `GumballProjectile` | `Kill` | - | - |
| 132 | [actions/132_jawbreaker_switch.md](actions/132_jawbreaker_switch.md) | `Jawbreaker` | `switch_cr` | - | - |
| 133 | [actions/133_jawbreaker_oncollisionplayer.md](actions/133_jawbreaker_oncollisionplayer.md) | `Jawbreaker` | `OnCollisionPlayer` | - | - |
| 134 | [actions/134_jawbreaker_check_rotation.md](actions/134_jawbreaker_check_rotation.md) | `Jawbreaker` | `check_rotation_cr` | - | Loop_Move, Turn, Waffle_Turn, Waffle_Flap... |
| 135 | [actions/135_jawbreaker_turn.md](actions/135_jawbreaker_turn.md) | `Jawbreaker` | `Turn` | - | Turn, Turn_A, Turn_Between, Turn_B... |
| 136 | [actions/136_jawbreaker_ondamagetaken.md](actions/136_jawbreaker_ondamagetaken.md) | `Jawbreaker` | `OnDamageTaken` | - | - |
| 137 | [actions/137_jawbreaker_init.md](actions/137_jawbreaker_init.md) | `Jawbreaker` | `Init` | - | - |
| 138 | [actions/138_jawbreaker_pickplayer.md](actions/138_jawbreaker_pickplayer.md) | `Jawbreaker` | `pickplayer_cr` | - | - |
| 139 | [actions/139_jawbreaker_minis.md](actions/139_jawbreaker_minis.md) | `Jawbreaker` | `minis_cr` | - | - |
| 140 | [actions/140_jawbreaker_stopminis.md](actions/140_jawbreaker_stopminis.md) | `Jawbreaker` | `stopminis_cr` | - | - |
| 141 | [actions/141_jawbreaker_killminis.md](actions/141_jawbreaker_killminis.md) | `Jawbreaker` | `killminis_cr` | - | - |
| 142 | [actions/142_jawbreaker_startdeath.md](actions/142_jawbreaker_startdeath.md) | `Jawbreaker` | `StartDeath` | - | - |
| 143 | [actions/143_jawbreaker_dying.md](actions/143_jawbreaker_dying.md) | `Jawbreaker` | `dying_cr` | - | Death, Death_End, Dead, Death_Start... |
| 144 | [actions/144_jawbreaker_reset_sprite.md](actions/144_jawbreaker_reset_sprite.md) | `Jawbreaker` | `reset_sprite_cr` | - | - |
| 145 | [actions/145_jawbreaker_soundjawbreakermouth.md](actions/145_jawbreaker_soundjawbreakermouth.md) | `Jawbreaker` | `SoundJawbreakerMouth` | level_baroness_large_jawbreaker_mouth | - |
| 146 | [actions/146_jawbreaker_soundjawbreakerdeath.md](actions/146_jawbreaker_soundjawbreakerdeath.md) | `Jawbreaker` | `SoundJawbreakerDeath` | level_baroness_large_jawbreaker_death, level_baroness_large_jawbreaker_mouth | - |
| 147 | [actions/147_jawbreakerghost_deathrotation.md](actions/147_jawbreakerghost_deathrotation.md) | `JawbreakerGhost` | `deathrotation_cr` | - | - |
| 148 | [actions/148_jawbreakerghost_die.md](actions/148_jawbreakerghost_die.md) | `JawbreakerGhost` | `Die` | - | - |
| 149 | [actions/149_jawbreakermini_oncollisionplayer.md](actions/149_jawbreakermini_oncollisionplayer.md) | `JawbreakerMini` | `OnCollisionPlayer` | - | - |
| 150 | [actions/150_jawbreakermini_init.md](actions/150_jawbreakermini_init.md) | `JawbreakerMini` | `Init` | - | - |
| 151 | [actions/151_jawbreakermini_switch.md](actions/151_jawbreakermini_switch.md) | `JawbreakerMini` | `switch_cr` | - | - |
| 152 | [actions/152_jawbreakermini_turn.md](actions/152_jawbreakermini_turn.md) | `JawbreakerMini` | `Turn` | - | Turn, Turn_A, Turn_Between, Turn_B... |
| 153 | [actions/153_jawbreakermini_check_rotation.md](actions/153_jawbreakermini_check_rotation.md) | `JawbreakerMini` | `check_rotation_cr` | - | Loop_Move, Turn, Waffle_Turn, Waffle_Flap... |
| 154 | [actions/154_jawbreakermini_move.md](actions/154_jawbreakermini_move.md) | `JawbreakerMini` | `move_cr` | - | Loop_Move |
| 155 | [actions/155_jawbreakermini_calculate_path.md](actions/155_jawbreakermini_calculate_path.md) | `JawbreakerMini` | `calculate_path_cr` | - | - |
| 156 | [actions/156_jawbreakermini_stop.md](actions/156_jawbreakermini_stop.md) | `JawbreakerMini` | `Stop` | - | - |
| 157 | [actions/157_jawbreakermini_startdying.md](actions/157_jawbreakermini_startdying.md) | `JawbreakerMini` | `StartDying` | - | - |
| 158 | [actions/158_jawbreakermini_rotateexplode.md](actions/158_jawbreakermini_rotateexplode.md) | `JawbreakerMini` | `RotateExplode` | - | - |
| 159 | [actions/159_jawbreakermini_dying.md](actions/159_jawbreakermini_dying.md) | `JawbreakerMini` | `dying_cr` | - | Death, Death_End, Dead |
| 160 | [actions/160_jawbreakermini_blink.md](actions/160_jawbreakermini_blink.md) | `JawbreakerMini` | `blink_cr` | - | Loop_Move, Blink |
| 161 | [actions/161_jawbreakermini_killmini.md](actions/161_jawbreakermini_killmini.md) | `JawbreakerMini` | `KillMini` | - | - |
| 162 | [actions/162_jellybeans_create.md](actions/162_jellybeans_create.md) | `Jellybeans` | `Create` | - | - |
| 163 | [actions/163_jellybeans_killjelly.md](actions/163_jellybeans_killjelly.md) | `Jellybeans` | `KillJelly` | - | - |
| 164 | [actions/164_jellybeans_oncollisionplayer.md](actions/164_jellybeans_oncollisionplayer.md) | `Jellybeans` | `OnCollisionPlayer` | - | - |
| 165 | [actions/165_jellybeans_ondamagetaken.md](actions/165_jellybeans_ondamagetaken.md) | `Jellybeans` | `OnDamageTaken` | - | - |
| 166 | [actions/166_jellybeans_hitpausecoefficient.md](actions/166_jellybeans_hitpausecoefficient.md) | `Jellybeans` | `hitPauseCoefficient` | - | - |
| 167 | [actions/167_jellybeans_fade_color.md](actions/167_jellybeans_fade_color.md) | `Jellybeans` | `fade_color_cr` | - | - |
| 168 | [actions/168_jellybeans_beginning_offset.md](actions/168_jellybeans_beginning_offset.md) | `Jellybeans` | `beginning_offset_cr` | - | - |
| 169 | [actions/169_jellybeans_move.md](actions/169_jellybeans_move.md) | `Jellybeans` | `move_cr` | - | Loop_Move |
| 170 | [actions/170_jellybeans_startjump.md](actions/170_jellybeans_startjump.md) | `Jellybeans` | `StartJump` | - | - |
| 171 | [actions/171_jellybeans_jump.md](actions/171_jellybeans_jump.md) | `Jellybeans` | `jump_cr` | - | Jellybean_Run, Jellybean_Jump, Jellybean_Jump_Up, Jellybean_Jump_Land... |
| 172 | [actions/172_jellybeans_timer.md](actions/172_jellybeans_timer.md) | `Jellybeans` | `timer_cr` | - | - |
| 173 | [actions/173_jellybeans_deathcomplete.md](actions/173_jellybeans_deathcomplete.md) | `Jellybeans` | `DeathComplete` | level_baroness_jellybean_death | - |
| 174 | [actions/174_jellybeans_die.md](actions/174_jellybeans_die.md) | `Jellybeans` | `Die` | - | - |
| 175 | [actions/175_minibossbase_ondamagetaken.md](actions/175_minibossbase_ondamagetaken.md) | `MiniBossBase` | `OnDamageTaken` | - | - |
| 176 | [actions/176_minibossbase_switchlayer.md](actions/176_minibossbase_switchlayer.md) | `MiniBossBase` | `switchLayer_cr` | - | - |
| 177 | [actions/177_minibossbase_fade_color.md](actions/177_minibossbase_fade_color.md) | `MiniBossBase` | `fade_color_cr` | - | - |
| 178 | [actions/178_minibossbase_hitpausecoefficient.md](actions/178_minibossbase_hitpausecoefficient.md) | `MiniBossBase` | `hitPauseCoefficient` | - | - |
| 179 | [actions/179_minibossbase_startexplosions.md](actions/179_minibossbase_startexplosions.md) | `MiniBossBase` | `StartExplosions` | - | - |
| 180 | [actions/180_minibossbase_endexplosions.md](actions/180_minibossbase_endexplosions.md) | `MiniBossBase` | `EndExplosions` | - | - |
| 181 | [actions/181_minibossbase_die.md](actions/181_minibossbase_die.md) | `MiniBossBase` | `Die` | - | - |
| 182 | [actions/182_peppermint_oncollisionplayer.md](actions/182_peppermint_oncollisionplayer.md) | `Peppermint` | `OnCollisionPlayer` | - | - |
| 183 | [actions/183_peppermint_init.md](actions/183_peppermint_init.md) | `Peppermint` | `Init` | level_baroness_candy_roll | - |
| 184 | [actions/184_peppermint_fade_color.md](actions/184_peppermint_fade_color.md) | `Peppermint` | `fade_color_cr` | - | - |
| 185 | [actions/185_peppermint_move.md](actions/185_peppermint_move.md) | `Peppermint` | `move_cr` | - | Loop_Move |
| 186 | [actions/186_peppermint_die.md](actions/186_peppermint_die.md) | `Peppermint` | `Die` | - | - |
| 187 | [actions/187_peppermint_onparryprepause.md](actions/187_peppermint_onparryprepause.md) | `Peppermint` | `OnParryPrePause` | - | - |
| 188 | [actions/188_peppermint_onparrypostpause.md](actions/188_peppermint_onparrypostpause.md) | `Peppermint` | `OnParryPostPause` | - | - |
| 189 | [actions/189_peppermint_peppermintparrycooldown.md](actions/189_peppermint_peppermintparrycooldown.md) | `Peppermint` | `peppermintParryCooldown_cr` | - | - |
| 190 | [actions/190_platform_getproperties.md](actions/190_platform_getproperties.md) | `Platform` | `getProperties` | - | - |
| 191 | [actions/191_platform_move.md](actions/191_platform_move.md) | `Platform` | `move_cr` | - | Loop_Move, Slow, Fast |
| 192 | [actions/192_platform_sweatcounter.md](actions/192_platform_sweatcounter.md) | `Platform` | `SweatCounter` | - | Off, Sweat |
| 193 | [actions/193_waffle_oncollisionplayer.md](actions/193_waffle_oncollisionplayer.md) | `Waffle` | `OnCollisionPlayer` | - | - |
| 194 | [actions/194_waffle_init.md](actions/194_waffle_init.md) | `Waffle` | `Init` | - | - |
| 195 | [actions/195_waffle_switchlayer.md](actions/195_waffle_switchlayer.md) | `Waffle` | `switchLayer_cr` | - | - |
| 196 | [actions/196_waffle_ondamagetaken.md](actions/196_waffle_ondamagetaken.md) | `Waffle` | `OnDamageTaken` | - | - |
| 197 | [actions/197_waffle_enter.md](actions/197_waffle_enter.md) | `Waffle` | `enter_cr` | - | - |
| 198 | [actions/198_waffle_startcircle.md](actions/198_waffle_startcircle.md) | `Waffle` | `StartCircle` | - | - |
| 199 | [actions/199_waffle_circle.md](actions/199_waffle_circle.md) | `Waffle` | `circle_cr` | - | - |
| 200 | [actions/200_waffle_movepivot.md](actions/200_waffle_movepivot.md) | `Waffle` | `MovePivot` | - | - |
| 201 | [actions/201_waffle_pathmovement.md](actions/201_waffle_pathmovement.md) | `Waffle` | `PathMovement` | - | - |
| 202 | [actions/202_waffle_checkifturn.md](actions/202_waffle_checkifturn.md) | `Waffle` | `CheckIfTurn` | - | - |
| 203 | [actions/203_waffle_turn.md](actions/203_waffle_turn.md) | `Waffle` | `turn_cr, Turn` | - | Loop_Move, Turn, Turn_A, Turn_Between... |
| 204 | [actions/204_waffle_check_attack.md](actions/204_waffle_check_attack.md) | `Waffle` | `check_attack_cr` | - | - |
| 205 | [actions/205_waffle_attack.md](actions/205_waffle_attack.md) | `Waffle` | `attack_cr` | - | Waffle_Tuck_Start, Waffle_Tuck_Loop |
| 206 | [actions/206_waffle_hitpause.md](actions/206_waffle_hitpause.md) | `Waffle` | `hitPause` | - | - |
| 207 | [actions/207_waffle_waffle_pieces.md](actions/207_waffle_waffle_pieces.md) | `Waffle` | `waffle_pieces` | - | Death, Death_End, Death_Start, Death... |
| 208 | [actions/208_waffle_switchanimation.md](actions/208_waffle_switchanimation.md) | `Waffle` | `switchAnimation` | - | Waffle_Return, Empty, Off, Off... |
| 209 | [actions/209_waffle_destroymouth.md](actions/209_waffle_destroymouth.md) | `Waffle` | `destroyMouth_cr` | - | Waffle_Death, Waffle_Explode_Death, Off, Off... |
| 210 | [actions/210_waffle_death.md](actions/210_waffle_death.md) | `Waffle` | `death_cr` | - | Death, Death_End, Death_Start, Death... |
| 211 | [actions/211_waffle_soundwaffleexplode.md](actions/211_waffle_soundwaffleexplode.md) | `Waffle` | `SoundWaffleExplode` | level_baroness_waffle_explode | - |
| 212 | [actions/212_waffle_soundwafflewingflap.md](actions/212_waffle_soundwafflewingflap.md) | `Waffle` | `SoundWaffleWingflap` | level_baroness_waffle_wingflap | - |
| 213 | [actions/213_waffle_soundwafflereform.md](actions/213_waffle_soundwafflereform.md) | `Waffle` | `SoundWaffleReform` | level_baroness_waffle_reform | - |
