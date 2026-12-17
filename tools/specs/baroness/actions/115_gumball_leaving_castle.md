# Accion 115: `BaronessLevelGumball.leaving_castle_cr`

- **Archivo C#:** `BaronessLevelGumball.cs` (linea 93, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `leaving_castle_cr`

## Codigo C# exacto
```csharp
	protected virtual IEnumerator leaving_castle_cr()
	{
		float t = 0f;
		float offTime = 0.22f;
		while (t < offTime)
		{
			lid.GetComponent<SpriteRenderer>().enabled = false;
			GetComponent<SpriteRenderer>().enabled = false;
			t += (float)CupheadTime.Delta;
			yield return null;
		}
		lid.GetComponent<SpriteRenderer>().enabled = true;
		GetComponent<SpriteRenderer>().enabled = true;
		yield return null;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Open`** -> clip `anim_level_baroness_castle_open` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.3750s `SetEyes`
  - Sprites: 38 cuadros: baroness_castle_open_0001 .. baroness_castle_open_black_0009
- **Estado `Castle_Open_Loop`** -> clip `anim_level_baroness_castle_open_loop` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 24 cuadros: baroness_castle_open_loop_0001 .. baroness_castle_open_loop_bottom_0003
- **Estado `Castle_Close`** -> clip `anim_level_baroness_castle_close` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 40 cuadros: baroness_castle_open_0010 .. baroness_castle_open_black_0001
- **Estado `Castle_Transition_4`** -> clip `anim_level_baroness_castle_transition_4` (0.0417s, loop=False, fps=24, speed=1)
  - Sprites: 4 cuadros: baroness_castle_phase2_0001, baroness_phase2_0016, baroness_castle_phase2_0001, baroness_phase2_0016
- **Estado `Castle_Transition_5`** -> clip `anim_level_baroness_castle_transition_5` (0.0417s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: baroness_castle_phase2_0002, baroness_phase2_0017, baroness_castle_idle_wall_0002, baroness_castle_phase2_0002, baroness_phase2_0017, baroness_castle_idle_wall_0002
- **Estado `Castle_Transition_6_Loop`** -> clip `anim_level_baroness_castle_transition_6` (0.2500s, loop=True, fps=24, speed=1)
  - Eventos: 0.2083s `TransitionCounter`
  - Sprites: 36 cuadros: baroness_castle_phase2_0003 .. baroness_castle_idle_wall_0002
- **Estado `Castle_Transition_7`** -> clip `anim_level_baroness_castle_transition_7` (0.0417s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: baroness_castle_phase2_0006, baroness_phase2_0021, baroness_castle_idle_wall_0003, baroness_castle_phase2_0006, baroness_phase2_0021, baroness_castle_idle_wall_0003
- **Estado `Castle_Transition_8`** -> clip `anim_level_baroness_castle_transition_8` (0.5417s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `CastleRoar`
  - Sprites: 68 cuadros: baroness_castle_phase2_0007 .. baroness_castle_idle_wall_0001
- **Estado `Castle_Transition_9`** -> clip `anim_level_baroness_castle_transition_9` (0.0417s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: baroness_castle_phase2_0012, baroness_phase2_0029, baroness_castle_idle_wall_0002, baroness_castle_phase2_0012, baroness_phase2_0029, baroness_castle_idle_wall_0002
- **Estado `Castle_Transition_10`** -> clip `anim_level_baroness_castle_transition_10` (0.8750s, loop=False, fps=24, speed=1)
  - Eventos: 0.0833s `PointSound`, 0.1667s `SwitchLayersToDefault`
  - Collider `CastleBlack` `cid=212:m_Enabled`: 0.0000s:0.0
  - Sprites: 134 cuadros: baroness_castle_phase2_0011 .. baroness_castle_idle_wall_0002
- **Estado `Castle_Death_Easy`** -> clip `anim_level_baroness_castle_death_easy` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 12 cuadros: baroness_castle_easy_death_0001 .. baroness_castle_easy_death_back_0003
- **Estado `Castle_Transition_11`** -> clip `anim_level_baroness_castle_transition_11` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `ActivateTeeth`
  - Collider `CastleBlack` `cid=212:m_Enabled`: 0.0000s:0.0
  - Sprites: 38 cuadros: baroness_castle_phase2_0022 .. top_baroness_phase2_0040
- **Estado `Castle_Chase`** -> clip `anim_level_baroness_castle_chase` (0.8750s, loop=True, fps=24, speed=1)
  - Eventos: 0.4583s `OpenTeeth`, 0.6667s `CloseTeeth`
  - Collider `CastleBlack` `localPosition`: 0.0000s:(-0.4,-0.2) -> 0.8333s:(-0.4,-0.2)
  - Sprites: 336 cuadros: castle_chase_a_0001 .. top_baroness_chase_0021
- **Estado `Castle_Death`** -> clip `anim_level_baroness_castle_phase_2_death` (1.0000s, loop=True, fps=24, speed=1)
  - Collider `CastleBlack` `cid=212:m_Enabled`: 0.0000s:0.0
  - Collider `CastleWall (1)` `cid=212:m_Enabled`: 0.0000s:1.0
  - Collider `CastleWall (1)` `localPosition`: 0.0000s:(-25,-55) -> 0.5000s:(18,-96) -> 0.7083s:(27,-83) -> 0.8333s:(21,-66)
  - Collider `CastleWall` `localPosition`: 0.0000s:(2,-39) -> 0.9583s:(2,-39)
  - Sprites: 94 cuadros: castle_death_0013 .. baroness_castle_idle_wall_0004
- **Estado `Castle_Toss`** -> clip `anim_level_baroness_castle_head_toss` (1.7500s, loop=True, fps=24, speed=1)
  - Eventos: 0.4583s `OpenTeeth`, 0.6667s `CloseTeeth`, 0.7917s `FireHead`
  - Collider `CastleBlack` `localPosition`: 0.0000s:(-0.4,-0.2) -> 1.7083s:(-0.4,-0.2)
  - Sprites: 672 cuadros: castle_chase_c_0001 .. castle_teeth_0021
- **Estado `Castle_Open_Eyes_Loop 0`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Open_Eyes_Loop`** -> clip `anim_level_baroness_castle_eyes_open_loop` (0.5000s, loop=True, fps=24, speed=1)
  - Sprites: 48 cuadros: baroness_castle_eyes_loop_0001 .. baroness_castle_eyes_loop_top_0012
- **Estado `Castle_Teeth_Open`** -> clip `anim_level_baroness_castle_teeth_open` (0.2500s, loop=False, fps=24, speed=1)
  - Eventos: 0.2083s `HideTeeth`
  - Sprites: 10 cuadros: castle_teeth_open_0001 .. castle_teeth_open_0005
- **Estado `Castle_Teeth_Close`** -> clip `anim_level_baroness_castle_teeth_close` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `ShowTeeth`
  - Sprites: 10 cuadros: castle_teeth_close_0001 .. castle_teeth_close_0005
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Castle_Open` -> `Castle_Open_Loop` [exit=1.0000] si (sin condicion)
  - `Castle_Open_Loop` -> `Castle_Close` [inmediata] si ToCastleLoop(2:0)
  - `Castle_Transition_4` -> `Castle_Transition_5` [exit=1.0000] si (sin condicion)
  - `Castle_Transition_5` -> `Castle_Transition_6_Loop` [exit=0.0000] si (sin condicion)
  - `Castle_Transition_6_Loop` -> `Castle_Transition_7` [inmediata] si Continue(1:0)
  - `Castle_Transition_7` -> `Castle_Transition_8` [exit=1.0000] si (sin condicion)
  - `Castle_Transition_8` -> `Castle_Transition_9` [exit=1.0000] si (sin condicion)
  - `Castle_Transition_9` -> `Castle_Transition_10` [exit=1.0000] si (sin condicion)
  - `Castle_Transition_10` -> `Castle_Transition_11` [exit=1.0000] si (sin condicion)
  - `Castle_Transition_11` -> `Castle_Chase` [exit=1.0000] si (sin condicion)
  - `Castle_Chase` -> `Castle_Toss` [exit=1.0000] si Toss(1:0)
  - `Castle_Toss` -> `Castle_Chase` [exit=1.0000] si (sin condicion)
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)
