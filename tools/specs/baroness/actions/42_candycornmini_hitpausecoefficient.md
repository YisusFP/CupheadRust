# Accion 42: `BaronessLevelCandyCornMini.hitPauseCoefficient`

- **Archivo C#:** `BaronessLevelCandyCornMini.cs` (linea 79, base `AbstractProjectile`)
- **Metodos incluidos:** `hitPauseCoefficient`

## Codigo C# exacto
```csharp
	private float hitPauseCoefficient()
	{
		return (!GetComponent<DamageReceiver>().IsHitPaused) ? 1f : 0f;
	}
```
