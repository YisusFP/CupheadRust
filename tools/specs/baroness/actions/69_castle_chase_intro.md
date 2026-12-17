# Accion 69: `BaronessLevelCastle.chase_intro_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 641, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `chase_intro_cr`
- **AudioManager:** `level_baroness_grab_castle`
- **Parametros/Clips referenciados en C#:** `Baroness_Leave`, `Baroness_To_Idle_1`, `Baroness_Transition_1`, `Baroness_Transition_2_Loop`, `Baroness_Transition_3`, `Castle_Transition_11`, `Continue`, `Leave`, `LoopArms`, `OnCandyCaneExit`, `StartPhase2`, `level_baroness_grab_castle`

## Codigo C# exacto
```csharp
	private IEnumerator chase_intro_cr()
	{
		baronessPhase1.transformCounter = 0;
		if (baronessPoppedUp)
		{
			baronessPhase1.animator.SetTrigger("Leave");
			baronessPhase1.animator.WaitForAnimationToEnd(this, "Baroness_Leave");
			baronessPoppedUp = false;
			yield return CupheadTime.WaitForSeconds(this, 1f);
		}
		baronessPhase2.gameObject.SetActive(true);
		baronessPhase1.gameObject.GetComponent<SpriteRenderer>().sortingLayerName = "Background";
		baronessPhase1.gameObject.GetComponent<SpriteRenderer>().sortingOrder = 6;
		baronessPhase1.animator.Play("Baroness_To_Idle_1");
		while (baronessPhase1.transformCounter <= 2)
		{
			yield return null;
		}
		baronessPhase1.animator.SetTrigger("Continue");
		yield return baronessPhase1.animator.WaitForAnimationToEnd(baronessPhase1, "Baroness_Transition_1");
		baronessPhase1.transformCounter = 0;
		while (baronessPhase1.transformCounter <= 2 && continueTransition)
		{
			inAnimationLoop = true;
			yield return null;
		}
		baronessPhase1.animator.SetTrigger("Continue");
		yield return baronessPhase1.animator.WaitForAnimationToEnd(baronessPhase1, "Baroness_Transition_2_Loop");
		baronessPhase1.animator.SetTrigger("OnCandyCaneExit");
		yield return baronessPhase1.animator.WaitForAnimationToEnd(baronessPhase1, "Baroness_Transition_3");
		base.animator.SetTrigger("StartPhase2");
		baronessPhase1.transformCounter = 0;
		AudioManager.Play("level_baroness_grab_castle");
		while (transitionCounter <= 4)
		{
			yield return null;
		}
		base.animator.SetTrigger("Continue");
		yield return base.animator.WaitForAnimationToEnd(this, "Castle_Transition_11");
		base.animator.SetTrigger("LoopArms");
		castleWallFix.sortingLayerName = "Default";
		baronessPhase2.gameObject.SetActive(true);
		castleCollidePhase2.SetActive(true);
		state = State.Chase;
		StartCoroutine(handle_scroll_cr());
		StartCoroutine(peppermint_cr());
		StartCoroutine(final_shoot_cr());
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Idle`** -> clip `anim_level_baroness_castle_idle` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `Blink`, 0.5417s `HitCastleFrame`
  - Sprites: 164 cuadros: baroness_castle_idle_0001 .. baroness_castle_idle_blink_0007
- **Estado `Castle_Transition_4`** -> clip `anim_level_baroness_castle_transition_4` (0.0417s, loop=False, fps=24, speed=1)
  - Sprites: 4 cuadros: baroness_castle_phase2_0001, baroness_phase2_0016, baroness_castle_phase2_0001, baroness_phase2_0016
- **Estado `Castle_Transition_10`** -> clip `anim_level_baroness_castle_transition_10` (0.8750s, loop=False, fps=24, speed=1)
  - Eventos: 0.0833s `PointSound`, 0.1667s `SwitchLayersToDefault`
  - Collider `CastleBlack` `cid=212:m_Enabled`: 0.0000s:0.0
  - Sprites: 134 cuadros: baroness_castle_phase2_0011 .. baroness_castle_idle_wall_0002
- **Estado `Castle_Transition_11`** -> clip `anim_level_baroness_castle_transition_11` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `ActivateTeeth`
  - Collider `CastleBlack` `cid=212:m_Enabled`: 0.0000s:0.0
  - Sprites: 38 cuadros: baroness_castle_phase2_0022 .. top_baroness_phase2_0040
- **Estado `Castle_Chase`** -> clip `anim_level_baroness_castle_chase` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.4583s `OpenTeeth`, 0.6667s `CloseTeeth`
  - Collider `CastleBlack` `localPosition`: 0.0000s:(-0.4,-0.2) -> 0.8333s:(-0.4,-0.2)
  - Sprites: 336 cuadros: castle_chase_a_0001 .. top_baroness_chase_0021
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Idle` -> `Castle_Transition_4` [inmediata] si StartPhase2(1:0)
  - `Castle_Transition_10` -> `Castle_Transition_11` [exit=1.0000] si (sin condicion)
  - `Castle_Transition_11` -> `Castle_Chase` [exit=1.0000] si (sin condicion)
  - `Off` -> `Castle_Chase_Arms` [inmediata] si LoopArms(1:0)
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)

### Controller `animator_level_baroness_the_baroness`
- **Estado `Baroness_Intro_Start`** -> clip `anim_level_baroness_baroness_intro_start` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: baroness_intro_0001
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Baroness_Intro`** -> clip `anim_level_baroness_baroness_intro` (2.9167s, loop=False, fps=24, speed=1)
  - Eventos: 0.3333s `SoundVoiceIntroA`, 0.8750s `SoundVoiceIntroB`, 2.5833s `SoundVoiceEffort`
  - Sprites: 116 cuadros: baroness_intro_0002 .. baroness_intro_0056
- **Estado `Baroness_Idle`** -> clip `anim_level_baroness_baroness_idle` (0.3333s, loop=True, fps=12, speed=1)
  - Sprites: 8 cuadros: baroness_shoot_0016 .. baroness_shoot_0017
- **Estado `Baroness_Shoot`** -> clip `anim_level_baroness_baroness_shoot` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShootCounter`
  - Sprites: 20 cuadros: baroness_shoot_0019 .. baroness_shoot_0028
- **Estado `Baroness_Leave`** -> clip `anim_level_baroness_baroness_leave` (0.4167s, loop=False, fps=24, speed=1)
  - Sprites: 20 cuadros: baroness_shoot_0029 .. baroness_shoot_0038
- **Estado `Baroness_To_Idle_1`** -> clip `anim_level_baroness_baroness_to_idle_1` (0.5833s, loop=False, fps=24, speed=1)
  - Eventos: 0.0417s `SoundVoiceEffort`
  - Sprites: 28 cuadros: baroness_idle_0000 .. baroness_idle_0013
- **Estado `Baroness_To_Idle_2_Loop`** -> clip `anim_level_baroness_baroness_to_idle_2` (0.5000s, loop=True, fps=12, speed=1)
  - Eventos: 0.4167s `TransformCounter`
  - Sprites: 12 cuadros: baroness_idle_0014 .. baroness_idle_0015
- **Estado `Baroness_Transition_1`** -> clip `anim_level_baroness_baroness_transition_1` (0.2500s, loop=False, fps=24, speed=1)
  - Sprites: 12 cuadros: baroness_phase2_0001 .. baroness_phase2_0006
- **Estado `Baroness_Transition_2_Loop`** -> clip `anim_level_baroness_baroness_transition_2` (0.2500s, loop=True, fps=12, speed=1)
  - Eventos: 0.1667s `TransformCounter`
  - Sprites: 6 cuadros: baroness_phase2_0007, baroness_phase2_0008, baroness_phase2_0009, baroness_phase2_0007, baroness_phase2_0008, baroness_phase2_0009
- **Estado `Baroness_Transition_3`** -> clip `anim_level_baroness_baroness_transition_3` (0.3333s, loop=False, fps=24, speed=1)
  - Eventos: 0.2500s `SoundVoiceCastleyank`
  - Sprites: 14 cuadros: baroness_phase2_0010 .. baroness_phase2_cane_death_0010
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Baroness_Transition_5_Top`** -> clip `anim_level_baroness_baroness_transition_3_top` (0.5000s, loop=False, fps=24, speed=1)
  - Sprites: 24 cuadros: baroness_phase2_cane_death_0010 .. baroness_phase2_cane_death_0021
- **Transiciones:**
  - `Baroness_Intro_Start` -> `Baroness_Intro` [exit=1.0000] si Continue(1:0)
  - `Baroness_Intro` -> `Off` [exit=0.9143] si (sin condicion)
  - `Baroness_Idle` -> `Baroness_Shoot` [exit=1.0000] si ToShoot(1:0)
  - `Baroness_Idle` -> `Baroness_Leave` [exit=0.0000] si Leave(1:0)
  - `Baroness_Shoot` -> `Baroness_Leave` [exit=0.0000] si Leave(1:0)
  - `Baroness_Shoot` -> `Baroness_Idle` [exit=1.0000] si (sin condicion)
  - `Baroness_Leave` -> `Off` [exit=1.0000] si (sin condicion)
  - `Baroness_To_Idle_1` -> `Baroness_To_Idle_2_Loop` [exit=1.0000] si (sin condicion)
  - `Baroness_To_Idle_2_Loop` -> `Baroness_Transition_1` [exit=1.0000] si Continue(1:0)
  - `Baroness_Transition_1` -> `Baroness_Transition_2_Loop` [exit=1.0000] si (sin condicion)
  - `Baroness_Transition_2_Loop` -> `Baroness_Transition_3` [exit=1.0000] si Continue(1:0)
  - `Baroness_Transition_3` -> `Off` [exit=1.0000] si (sin condicion)
  - `Off` -> `Baroness_Transition_5_Top` [inmediata] si OnCandyCaneExit(1:0)
  - `Baroness_Transition_5_Top` -> `Off` [exit=1.0000] si (sin condicion)
