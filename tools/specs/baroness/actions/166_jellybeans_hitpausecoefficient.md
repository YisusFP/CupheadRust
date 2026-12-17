# Accion 166: `BaronessLevelJellybeans.hitPauseCoefficient`

- **Archivo C#:** `BaronessLevelJellybeans.cs` (linea 90, base `AbstractProjectile`)
- **Metodos incluidos:** `hitPauseCoefficient`

## Codigo C# exacto
```csharp
	protected virtual float hitPauseCoefficient()
	{
		return (!GetComponent<DamageReceiver>().IsHitPaused) ? 1f : 0f;
	}
```
