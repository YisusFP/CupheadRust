# Accion 207: `BaronessLevelWaffle.waffle_pieces`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 326, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `waffle_pieces`
- **Parametros/Clips referenciados en C#:** `Death`, `Split`, `Trail`, `Waffle_Return`

## Codigo C# exacto
```csharp
	private IEnumerator waffle_pieces(WafflePieces[] pieces, bool isFirst)
	{
		float t = 0f;
		float explodeTime = properties.explodeSpeed;
		float returnTime = properties.explodeReturnSpeed;
		YieldInstruction wait = new WaitForFixedUpdate();
		while (!switchedOn)
		{
			yield return null;
		}
		foreach (WafflePieces wafflePieces in pieces)
		{
			wafflePieces.wafflepiece.GetComponent<Collider2D>().enabled = true;
			wafflePieces.waffleFX.Play("Trail", 0, UnityEngine.Random.Range(0f, 0.6f));
		}
		if (isFirst)
		{
			explosion.Create(new Vector2(mouth.position.x, mouth.position.y - 20f));
		}
		while (t < explodeTime)
		{
			for (int j = 0; j < pieces.Length; j++)
			{
				t += CupheadTime.FixedDelta;
				float num = EaseUtils.Ease(EaseUtils.EaseType.easeOutSine, 0f, 1f, t / explodeTime);
				pieces[j].wafflepiece.transform.localPosition = Vector3.Lerp(pieces[j].wafflepiece.transform.localPosition.normalized, pieces[j].direction * properties.explodeDistance, num * pauseValue);
				hitPause(j);
			}
			yield return wait;
		}
		t = 0f;
		foreach (WafflePieces wafflePieces2 in pieces)
		{
			wafflePieces2.wafflepiece.GetComponent<Collider2D>().enabled = true;
			wafflePieces2.waffleFX.SetTrigger("Death");
		}
		if (isFirst)
		{
			explosionReverse.Create(new Vector2(mouth.position.x, mouth.position.y - 20f));
		}
		while (t < returnTime / 2f)
		{
			for (int l = 0; l < pieces.Length; l++)
			{
				t += CupheadTime.FixedDelta;
				float num2 = EaseUtils.Ease(EaseUtils.EaseType.easeInSine, 0f, 1f, t / returnTime);
				pieces[l].wafflepiece.transform.localPosition = Vector3.Lerp(pieces[l].wafflepiece.transform.localPosition, Vector3.zero, num2 * pauseValue);
				hitPause(l);
			}
			yield return wait;
		}
		for (int m = 0; m < pieces.Length; m++)
		{
			pieces[m].wafflepiece.GetComponent<Collider2D>().enabled = false;
			pieces[m].wafflepiece.localPosition = Vector3.zero;
		}
		yield return null;
		if (!isFirst)
		{
			base.animator.SetBool("Split", false);
			GetComponent<Collider2D>().enabled = true;
			yield return base.animator.WaitForAnimationToEnd(this, "Waffle_Return");
			state = State.Move;
			switchedOn = false;
			yield return StartCoroutine(check_attack_cr());
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_blue_jawbreaker`
- **Estado `Death`** -> clip `anim_level_baroness_blue_jawbreaker_death1` (0.2083s, loop=False, fps=24, speed=1)
  - Sprites: 1 cuadros: jawbreak_sm_blue_death_0001
- **Estado `Death_End`** -> clip `anim_level_baroness_blue_jawbreaker_death2` (0.4167s, loop=False, fps=12, speed=1)
  - Sprites: 10 cuadros: jawbreak_sm_blue_death_0002 .. jawbreak_sm_blue_death_0006
- **Transiciones:**
  - `Death` -> `Death_End` [exit=0.0000] si (sin condicion)

### Controller `animator_level_baroness_candycorn`
- **Estado `Death_Start`** -> clip `anim_level_baroness_large_candycorn_death_start` (0.5000s, loop=False, fps=24, speed=1)
  - Sprites: 20 cuadros: candycorn_death_0001 .. candycorn_death_0010
- **Estado `Death`** -> clip `anim_level_baroness_large_candycorn_death` (1.0000s, loop=True, fps=24, speed=1)
  - Sprites: 32 cuadros: candycorn_death_0011 .. candycorn_death_0026
- **Transiciones:**
  - `Death_Start` -> `Death` [exit=1.0000] si (sin condicion)

### Controller `animator_level_baroness_castle`
- **Estado `Castle_Chase_Arms`** -> clip `anim_level_baroness_castle_phase_2_arms` (0.9583s, loop=True, fps=24, speed=1)
  - Eventos: 0.2917s `PauseScroll`, 0.4583s `HandsSound`, 0.4583s `PauseScroll`, 0.7917s `HandsSound`
  - Sprites: 92 cuadros: castle_chase_arm_bk_0001 .. castle_chase_arm_fr_0023
- **Estado `Castle_Chase_Arms_Death`** -> clip `anim_level_baroness_castle_phase_2_death_arms` (0.8333s, loop=True, fps=24, speed=1)
  - Sprites: 68 cuadros: castle_death_arm_fr_0001 .. castle_death_arm_bk_0017
- **Transiciones:**
  - `Castle_Chase_Arms` -> `Castle_Chase_Arms_Death` [inmediata] si Death(1:0)

### Controller `animator_level_baroness_waffle`
- **Estado `Waffle_Flap_Start`** -> clip `anim_level_baroness_waffle_flap_start` (0.1667s, loop=True, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleWingflap`
  - Sprites: 8 cuadros: waffle_flap_0001 .. waffle_flap_0004
- **Estado `Waffle_Tuck_Start`** -> clip `anim_level_baroness_waffle_tuck_start` (0.3750s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleExplode`
  - Sprites: 18 cuadros: waffle_tuck_0001 .. waffle_tuck_0010
- **Estado `Waffle_Tuck_Loop`** -> clip `anim_level_baroness_waffle_tuck_loop` (0.0833s, loop=True, fps=24, speed=1)
  - Sprites: 4 cuadros: waffle_tuck_0011, waffle_tuck_0012, waffle_tuck_0011, waffle_tuck_0012
- **Estado `Waffle_Explode`** -> clip `anim_level_baroness_waffle_explode` (0.2083s, loop=False, fps=24, speed=1)
  - Eventos: 0.0417s `switchAnimation`
  - Sprites: 10 cuadros: waffle_explode_0001 .. waffle_explode_0005
- **Estado `Waffle_Return`** -> clip `anim_level_baroness_waffle_return` (0.6250s, loop=False, fps=24, speed=1)
  - Eventos: 0.0000s `SoundWaffleReform`
  - Sprites: 30 cuadros: waffle_return_0001 .. waffle_return_0016
- **Estado `Waffle_Turn`** -> clip `anim_level_baroness_waffle_turn` (0.4167s, loop=False, fps=24, speed=1)
  - Eventos: 0.1667s `SoundWaffleWingflap`, 0.3750s `Turn`
  - Sprites: 20 cuadros: waffle_turn_0001 .. waffle_flap_0005
- **Estado `Empty`** -> clip `None` (speed=1)
- **Estado `Waffle_Death`** -> clip `anim_level_baroness_waffle_pain` (0.5833s, loop=True, fps=24, speed=1)
  - Sprites: 24 cuadros: waffle_pain_0001 .. waffle_pain_0012
- **Estado `Waffle_Explode_Death`** -> clip `anim_level_baroness_waffle_death_a` (0.8750s, loop=False, fps=24, speed=1)
  - Sprites: 42 cuadros: waffle_death_a_0012 .. waffle_death_a_0020
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Flap`** -> clip `anim_level_baroness_waffle_flap` (0.0417s, loop=True, fps=24, speed=1)
  - Sprites: 1 cuadros: waffle_flap_0005
- **Estado `Waffle_Flap_End`** -> clip `anim_level_baroness_waffle_flap_end` (0.1667s, loop=True, fps=24, speed=1)
  - Sprites: 8 cuadros: waffle_flap_0006 .. waffle_flap_0009
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Explode_Mouth`** -> clip `anim_level_baroness_waffle_explode_mouth` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 18 cuadros: waffle_mouth_0001 .. waffle_mouth_0009
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Explode_Pieces`** -> clip `anim_level_baroness_waffle_explode_pieces` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 36 cuadros: waffle_diagleft_0001 .. waffle_down_0003
- **Estado `Waffle_Explode_Pieces 0`** -> clip `anim_level_baroness_waffle_explode_pieces` (0.2500s, loop=True, fps=12, speed=1)
  - Sprites: 36 cuadros: waffle_diagleft_0001 .. waffle_down_0003
- **Estado `Off`** -> clip `None` (speed=1)
- **Estado `Waffle_Explode_Eyes`** -> clip `anim_level_baroness_waffle_explode_eyes` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 36 cuadros: waffle_eye_l_0001 .. waffle_eye_r_0009
- **Estado `Waffle_Explode_Eyes 0`** -> clip `anim_level_baroness_waffle_explode_eyes` (0.3750s, loop=True, fps=24, speed=1)
  - Sprites: 36 cuadros: waffle_eye_l_0001 .. waffle_eye_r_0009
- **Transiciones:**
  - `Waffle_Flap_Start` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap_Start` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Tuck_Start` -> `Waffle_Tuck_Loop` [exit=0.3333] si (sin condicion)
  - `Waffle_Tuck_Loop` -> `Waffle_Explode` [exit=0.0000] si Continue(1:0)
  - `Waffle_Explode` -> `Empty` [exit=1.0000] si (sin condicion)
  - `Waffle_Return` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Turn` -> `Waffle_Flap` [exit=1.0000] si (sin condicion)
  - `Waffle_Turn` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Empty` -> `Waffle_Return` [inmediata] si Split(2:0)
  - `Waffle_Death` -> `Waffle_Explode_Death` [exit=1.0000] si DeathExplode(1:0)
  - `Waffle_Explode_Death` -> `Off` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Waffle_Flap` -> `Waffle_Flap_End` [exit=1.0000] si Turn(2:0)
  - `Waffle_Flap` -> `Waffle_Turn` [inmediata] si Turn(1:0)
  - `Waffle_Flap_End` -> `Waffle_Flap_Start` [exit=1.0000] si (sin condicion)
  - `Waffle_Flap_End` -> `Waffle_Death` [inmediata] si Death(1:0)
  - `Off` -> `Waffle_Explode_Mouth` [inmediata] si Split(1:0)
  - `Waffle_Explode_Mouth` -> `Off` [inmediata] si Split(2:0)
  - `Off` -> `Waffle_Explode_Pieces` [inmediata] si Split(1:0)
  - `Waffle_Explode_Pieces` -> `Off` [inmediata] si Split(2:0)
