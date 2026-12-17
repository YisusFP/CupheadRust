# Accion 79: `BaronessLevelCastle.peppermint_cr`

- **Archivo C#:** `BaronessLevelCastle.cs` (linea 766, base `LevelProperties.Baroness.Entity`)
- **Metodos incluidos:** `peppermint_cr`

## Codigo C# exacto
```csharp
	private IEnumerator peppermint_cr()
	{
		while (true)
		{
			float seconds = base.properties.CurrentState.peppermint.peppermintSpawnDurationRange.RandomFloat();
			yield return CupheadTime.WaitForSeconds(this, seconds);
			teethState = TeethState.StartOpen;
			yield return null;
		}
	}
```

## Animator, Colliders y Sprites

### Controller `animator_level_baroness_peppermint`
- **Estado `Peppermint`** -> clip `anim_level_baroness_peppermint` (1.2917s, loop=True, fps=24, speed=1)
  - Sprites: 62 cuadros: peppermint_0001 .. peppermint_0031
- **Estado `Peppermint_Shadow_Shine`** -> clip `anim_level_baroness_peppermint_shadowshine` (0.1250s, loop=True, fps=24, speed=1)
  - Sprites: 12 cuadros: peppermint_shine_0001 .. peppermint_shadow_0003
