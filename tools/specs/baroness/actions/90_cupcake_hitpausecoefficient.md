# Accion 90: `BaronessLevelCupcake.hitPauseCoefficient`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 115, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `hitPauseCoefficient`

## Codigo C# exacto
```csharp
	protected override float hitPauseCoefficient()
	{
		return (!collisionChild.GetComponent<DamageReceiver>().IsHitPaused) ? 1f : 0f;
	}
```
