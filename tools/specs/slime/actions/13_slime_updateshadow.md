# Accion 13: `SlimeLevelSlime.updateShadow`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 337, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `updateShadow`
- **Parametros/Clips referenciados en C#:** `Idle`

## Codigo C# exacto
```csharp
	private void updateShadow(float jumpY)
	{
		shadow.transform.SetPosition(null, shadowY);
		float normalizedTime = Mathf.Clamp01(jumpY / shadowMaxY);
		Animator component = shadow.GetComponent<Animator>();
		component.Play("Idle", 0, normalizedTime);
		component.speed = 0f;
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_slime_big_slime_shadow`
- **Estado `Idle`** -> clip `anim_level_slime_small_slime_shadow` (0.5833s, loop=False, fps=12, speed=0)
  - Sprites: 14 cuadros: lg_slime_shadow_0001 .. lg_slime_shadow_0007

### Controller `animator_level_slime_small_slime_shadow`
- **Estado `Idle`** -> clip `anim_level_slime_small_slime_shadow` (0.5833s, loop=False, fps=12, speed=0)
  - Sprites: 14 cuadros: lg_slime_shadow_0001 .. lg_slime_shadow_0007
