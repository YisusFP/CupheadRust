# Accion 51: `SlimeLevelTombstone.OnBossDeath`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 303, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `OnBossDeath`
- **AudioManager:** `slime_tombstone_death`
- **Parametros/Clips referenciados en C#:** `Death`, `slime_tombstone_death`

## Codigo C# exacto
```csharp
	private void OnBossDeath()
	{
		if (onDeath != null)
		{
			onDeath();
		}
		StopAllCoroutines();
		base.animator.SetTrigger("Death");
		AudioManager.Play("slime_tombstone_death");
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_tombstone`
- **Estado `Death`** -> clip `anim_level_slime_tombstone_death` (0.4167s, loop=True, fps=24, speed=1)
  - Sprites: 18 cuadros: slime_tomb_death_0001 .. slime_tomb_death_0002
