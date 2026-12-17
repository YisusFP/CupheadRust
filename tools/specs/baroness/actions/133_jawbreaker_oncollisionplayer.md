# Accion 133: `BaronessLevelJawbreaker.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelJawbreaker.cs` (linea 90, base `BaronessLevelMiniBossBase`)
- **Metodos incluidos:** `OnCollisionPlayer`

## Codigo C# exacto
```csharp
	protected override void OnCollisionPlayer(GameObject hit, CollisionPhase phase)
	{
		base.OnCollisionPlayer(hit, phase);
		if (phase != CollisionPhase.Exit)
		{
			damageDealer.DealDamage(hit);
		}
	}
```
