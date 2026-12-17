# Accion 25: `SlimeLevelSlime.hitPauseCoefficient`

- **Archivo C#:** `SlimeLevelSlime.cs` (linea 504, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `hitPauseCoefficient`

## Codigo C# exacto
```csharp
	private float hitPauseCoefficient()
	{
		return (!GetComponent<DamageReceiver>().IsHitPaused) ? 1f : 0f;
	}
```
