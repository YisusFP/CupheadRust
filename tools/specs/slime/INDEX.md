# Indice de Acciones / Ataques — Slime

Lee primero `00_overview.md` (propiedades y campos). Luego pasa a la IA **solo el archivo de la accion que vas a implementar**:

| # | Archivo | Clase | Metodos C# | Audios | Estados Animator |
|---|---|---|---|---|---|
| 01 | [actions/01_slimelevel_onlevelstart.md](actions/01_slimelevel_onlevelstart.md) | `SlimeLevel` | `OnLevelStart` | - | - |
| 02 | [actions/02_slimelevel_onstatechanged.md](actions/02_slimelevel_onstatechanged.md) | `SlimeLevel` | `OnStateChanged` | - | - |
| 03 | [actions/03_slimelevel_slimepattern.md](actions/03_slimelevel_slimepattern.md) | `SlimeLevel` | `slimePattern_cr` | - | - |
| 04 | [actions/04_slimelevel_nextpattern.md](actions/04_slimelevel_nextpattern.md) | `SlimeLevel` | `nextPattern_cr` | - | - |
| 05 | [actions/05_lightray_main.md](actions/05_lightray_main.md) | `LightRay` | `main_cr` | - | - |
| 06 | [actions/06_slime_oncollisionplayer.md](actions/06_slime_oncollisionplayer.md) | `Slime` | `OnCollisionPlayer` | - | - |
| 07 | [actions/07_slime_questionmarkson.md](actions/07_slime_questionmarkson.md) | `Slime` | `QuestionMarksOn` | - | Off, Loop, End, Start |
| 08 | [actions/08_slime_questionmarksoff.md](actions/08_slime_questionmarksoff.md) | `Slime` | `QuestionMarksOff` | - | Off, Loop, End, Start |
| 09 | [actions/09_slime_introcontinue.md](actions/09_slime_introcontinue.md) | `Slime` | `IntroContinue` | - | - |
| 10 | [actions/10_slime_startjump.md](actions/10_slime_startjump.md) | `Slime` | `StartJump` | - | - |
| 11 | [actions/11_slime_jump.md](actions/11_slime_jump.md) | `Slime` | `jump_cr` | - | Init, Jump_Squish_Loop, Down, Up... |
| 12 | [actions/12_slime_punch.md](actions/12_slime_punch.md) | `Slime` | `Punch, punch_cr` | - | Jump_Squish_Loop, Jump_Squish_Start, Jump_Squish_End, Punch_Start... |
| 13 | [actions/13_slime_updateshadow.md](actions/13_slime_updateshadow.md) | `Slime` | `updateShadow` | - | Idle, Idle |
| 14 | [actions/14_slime_turn.md](actions/14_slime_turn.md) | `Slime` | `Turn, turn_cr` | - | Jump_Squish_Loop, Down_Turn, Down, Up... |
| 15 | [actions/15_slime_inpunchposition.md](actions/15_slime_inpunchposition.md) | `Slime` | `inPunchPosition` | - | - |
| 16 | [actions/16_slime_startpunch.md](actions/16_slime_startpunch.md) | `Slime` | `StartPunch` | - | - |
| 17 | [actions/17_slime_punchturn.md](actions/17_slime_punchturn.md) | `Slime` | `PunchTurn` | - | - |
| 18 | [actions/18_slime_transform.md](actions/18_slime_transform.md) | `Slime` | `Transform` | - | Transform |
| 19 | [actions/19_slime_turnbig.md](actions/19_slime_turnbig.md) | `Slime` | `TurnBig` | - | - |
| 20 | [actions/20_slime_onbossdeath.md](actions/20_slime_onbossdeath.md) | `Slime` | `OnBossDeath` | - | - |
| 21 | [actions/21_slime_deathtransform.md](actions/21_slime_deathtransform.md) | `Slime` | `DeathTransform` | - | - |
| 22 | [actions/22_slime_transformtotombstone.md](actions/22_slime_transformtotombstone.md) | `Slime` | `transformToTombstone_cr` | - | Death_Loop, Death_Falling, Death_Ground, Death_Early_Knockout |
| 23 | [actions/23_slime_die.md](actions/23_slime_die.md) | `Slime` | `Die` | - | - |
| 24 | [actions/24_slime_airdeath.md](actions/24_slime_airdeath.md) | `Slime` | `airDeath_cr` | - | - |
| 25 | [actions/25_slime_hitpausecoefficient.md](actions/25_slime_hitpausecoefficient.md) | `Slime` | `hitPauseCoefficient` | - | - |
| 26 | [actions/26_slime_explode.md](actions/26_slime_explode.md) | `Slime` | `Explode` | - | - |
| 27 | [actions/27_slime_ondamagetaken.md](actions/27_slime_ondamagetaken.md) | `Slime` | `OnDamageTaken` | - | - |
| 28 | [actions/28_tinyslime_init.md](actions/28_tinyslime_init.md) | `TinySlime` | `Init` | - | Init |
| 29 | [actions/29_tinyslime_oncollisionplayer.md](actions/29_tinyslime_oncollisionplayer.md) | `TinySlime` | `OnCollisionPlayer` | - | - |
| 30 | [actions/30_tinyslime_ondamagetaken.md](actions/30_tinyslime_ondamagetaken.md) | `TinySlime` | `OnDamageTaken` | - | - |
| 31 | [actions/31_tinyslime_melt.md](actions/31_tinyslime_melt.md) | `TinySlime` | `Melt, melt_cr` | level_blobrunner, level_blobrunner_reform, level_frogs_tall_firefly_death | - |
| 32 | [actions/32_tinyslime_move.md](actions/32_tinyslime_move.md) | `TinySlime` | `move_cr` | - | Jump_Squish_Loop, Down_Turn, Down, Up... |
| 33 | [actions/33_tinyslime_death.md](actions/33_tinyslime_death.md) | `TinySlime` | `Death` | - | Death_Loop, Death_Falling, Death_Ground, Death_Early_Knockout... |
| 34 | [actions/34_tombstone_oncollisionplayer.md](actions/34_tombstone_oncollisionplayer.md) | `Tombstone` | `OnCollisionPlayer` | - | - |
| 35 | [actions/35_tombstone_ondamagetaken.md](actions/35_tombstone_ondamagetaken.md) | `Tombstone` | `OnDamageTaken` | - | - |
| 36 | [actions/36_tombstone_startintro.md](actions/36_tombstone_startintro.md) | `Tombstone` | `StartIntro` | - | - |
| 37 | [actions/37_tombstone_intro.md](actions/37_tombstone_intro.md) | `Tombstone` | `intro_cr` | slime_tombstone_drop_onto_slime | Intro, Intro_Loop |
| 38 | [actions/38_tombstone_crush_slime.md](actions/38_tombstone_crush_slime.md) | `Tombstone` | `crush_slime_cr` | - | - |
| 39 | [actions/39_tombstone_startmove.md](actions/39_tombstone_startmove.md) | `Tombstone` | `StartMove` | - | - |
| 40 | [actions/40_tombstone_move.md](actions/40_tombstone_move.md) | `Tombstone` | `move_cr` | slime_tombstone_slide | Move_Left_Start, Move_Right_Start, Move_Left, Move_Right... |
| 41 | [actions/41_tombstone_dustdirection.md](actions/41_tombstone_dustdirection.md) | `Tombstone` | `DustDirection` | - | - |
| 42 | [actions/42_tombstone_hitpausecoefficient.md](actions/42_tombstone_hitpausecoefficient.md) | `Tombstone` | `hitPauseCoefficient` | - | - |
| 43 | [actions/43_tombstone_waitforsmash.md](actions/43_tombstone_waitforsmash.md) | `Tombstone` | `waitForSmash_cr` | - | - |
| 44 | [actions/44_tombstone_startsmash.md](actions/44_tombstone_startsmash.md) | `Tombstone` | `StartSmash` | - | - |
| 45 | [actions/45_tombstone_smash.md](actions/45_tombstone_smash.md) | `Tombstone` | `smash_cr` | slime_tombstone_slide, slime_tombstone_splat, slime_tombstone_splat_start | Move_Left, Move_Right, Smash_Start, Smash_Pre_Hold... |
| 46 | [actions/46_tombstone_disabledamagereceiver.md](actions/46_tombstone_disabledamagereceiver.md) | `Tombstone` | `DisableDamageReceiver` | - | - |
| 47 | [actions/47_tombstone_enabledamagereceiver.md](actions/47_tombstone_enabledamagereceiver.md) | `Tombstone` | `EnableDamageReceiver` | - | - |
| 48 | [actions/48_tombstone_enabledamagedealer.md](actions/48_tombstone_enabledamagedealer.md) | `Tombstone` | `EnableDamageDealer` | - | - |
| 49 | [actions/49_tombstone_disabledamagedealer.md](actions/49_tombstone_disabledamagedealer.md) | `Tombstone` | `DisableDamageDealer` | - | - |
| 50 | [actions/50_tombstone_onsmash.md](actions/50_tombstone_onsmash.md) | `Tombstone` | `OnSmash` | - | - |
| 51 | [actions/51_tombstone_onbossdeath.md](actions/51_tombstone_onbossdeath.md) | `Tombstone` | `OnBossDeath` | slime_tombstone_death | Death |
