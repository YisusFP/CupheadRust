# Accion 45: `SlimeLevelTombstone.smash_cr`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 261, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `smash_cr`
- **AudioManager:** `slime_tombstone_slide`, `slime_tombstone_splat`, `slime_tombstone_splat_start`
- **Parametros/Clips referenciados en C#:** `Continue`, `Smash_Pre_Hold`, `StartSmash`, `slime_tombstone_splat`, `slime_tombstone_splat_start`

## Codigo C# exacto
```csharp
	private IEnumerator smash_cr()
	{
		base.animator.SetTrigger("StartSmash");
		yield return base.animator.WaitForAnimationToStart(this, "Smash_Pre_Hold");
		AudioManager.Play("slime_tombstone_splat");
		emitAudioFromObject.Add("slime_tombstone_splat");
		AudioManager.Play("slime_tombstone_splat_start");
		emitAudioFromObject.Add("slime_tombstone_splat_start");
		AudioManager.Stop("slime_tombstone_slide");
		emitAudioFromObject.Add("slime_tombstone_slide");
		yield return CupheadTime.WaitForSeconds(this, base.properties.CurrentState.tombstone.anticipationHold);
		base.animator.SetTrigger("Continue");
		StartMove();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_tombstone`
- **Estado `Move_Left`** -> clip `anim_level_slime_tombstone_move_left` (0.2500s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:-40.0 -> 0.2083s:-40.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:150.0 -> 0.2083s:150.0
  - Sprites: 12 cuadros: slime_tomb_lt_move_0001 .. slime_tomb_lt_move_0002
- **Estado `Move_Right`** -> clip `anim_level_slime_tombstone_move_right` (0.2500s, loop=True, fps=24, speed=1)
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:40.0 -> 0.2083s:40.0
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:140.0 -> 0.2083s:140.0
  - Sprites: 12 cuadros: slime_tomb_rt_move_0001 .. slime_tomb_rt_move_0002
- **Estado `Smash_Start`** -> clip `anim_level_slime_tombstone_smash_start` (0.1250s, loop=False, fps=24, speed=1)
  - Sprites: 6 cuadros: slime_tomb_smash_0001, slime_tomb_smash_0002, slime_tomb_smash_0003, slime_tomb_smash_0001, slime_tomb_smash_0002, slime_tomb_smash_0003
- **Estado `Smash_Pre_Hold`** -> clip `anim_level_slime_tombstone_smash_pre_hold` (0.1667s, loop=True, fps=12, speed=1)
  - Sprites: 1 cuadros: slime_tomb_smash_0004
- **Estado `Smash`** -> clip `anim_level_slime_tombstone_smash` (0.7500s, loop=False, fps=24, speed=1)
  - Eventos: 0.1250s `DisableDamageReceiver`, 0.1667s `EnableDamageDealer`, 0.2083s `OnSmash`, 0.4583s `DisableDamageDealer`, 0.5000s `EnableDamageReceiver`
  - Collider `<root>` `cid=58:m_Offset.y`: 0.0000s:170.0 -> 0.1250s:171.0 -> 0.1667s:6.0 -> 0.2083s:-240.0 -> 0.3750s:-240.0 -> 0.4167s:0.0 -> 0.4583s:0.0 -> 0.5000s:170.0
  - Collider `<root>` `cid=58:m_Radius`: 0.0000s:100.0 -> 0.1250s:120.0 -> 0.1667s:250.0 -> 0.2083s:250.0 -> 0.3750s:250.0 -> 0.4167s:250.0 -> 0.4583s:250.0 -> 0.5000s:100.0
  - Collider `<root>` `cid=58:m_Offset.x`: 0.0000s:0.0 -> 0.2083s:-15.0 -> 0.3750s:-15.0 -> 0.4583s:0.0
  - Sprites: 28 cuadros: slime_tomb_smash_0005 .. slime_tomb_smash_0011
- **Transiciones:**
  - `Move_Left` -> `Smash_Start` [inmediata] si StartSmash(1:0)
  - `Move_Right` -> `Smash_Start` [inmediata] si StartSmash(1:0)
  - `Smash_Start` -> `Smash_Pre_Hold` [exit=0.0000] si (sin condicion)
  - `Smash_Pre_Hold` -> `Smash` [inmediata] si Continue(1:0)
