# Accion 42: `SlimeLevelTombstone.hitPauseCoefficient`

- **Archivo C#:** `SlimeLevelTombstone.cs` (linea 243, base `LevelProperties.Slime.Entity`)
- **Metodos incluidos:** `hitPauseCoefficient`

## Codigo C# exacto
```csharp
	private float hitPauseCoefficient()
	{
		return (!GetComponent<DamageReceiver>().IsHitPaused) ? 1f : 0f;
	}
```
