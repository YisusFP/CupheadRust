# Accion 37: `SlimeLevelTombstone.intro_cr`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 136, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `intro_cr`
- **AudioManager:** `slime_tombstone_drop_onto_slime`
- **Parametros/Clips referenciados en C#:** `Continue`, `slime_tombstone_drop_onto_slime`

## Codigo C# exacto
```csharp
	private IEnumerator intro_cr()
	{
		StartCoroutine(crush_slime_cr());
		AudioManager.Play("slime_tombstone_drop_onto_slime");
		emitAudioFromObject.Add("slime_tombstone_drop_onto_slime");
		yield return TweenPositionY(550f, -80f, 0.2f, EaseUtils.EaseType.linear);
		base.animator.SetTrigger("Continue");
		dustPrefab.Create(base.transform.position);
		StartMove();
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_small_slime`
- **Estado `Intro`** -> clip `anim_level_slime_small_slime_intro` (3.2083s, loop=False, fps=24, speed=1)
  - Eventos: 1.1667s `IntroAudio` -> sfx=['slime_small_intro_anim', 'slime_tiphat']
  - Sprites: 94 cuadros: slime_intro_0001 .. slime_intro_0027
- **Estado `Intro_Loop`** -> clip `anim_level_slime_small_slime_intro_loop` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 12 cuadros: slime_intro_0001 .. slime_intro_0002
- **Transiciones:**
  - `Intro` -> `Intro_Loop` [exit=0.0000] si (sin condicion)
