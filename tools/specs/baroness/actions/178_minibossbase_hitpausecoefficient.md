# Accion 178: `BaronessLevelMiniBossBase.hitPauseCoefficient`

- **Archivo C#:** `BaronessLevelMiniBossBase.cs` (linea 91, base `AbstractCollidableObject`)
- **Metodos incluidos:** `hitPauseCoefficient`

## Codigo C# exacto
```csharp
	protected virtual float hitPauseCoefficient()
	{
		return (!GetComponent<DamageReceiver>().IsHitPaused) ? 1f : 0f;
	}
```
