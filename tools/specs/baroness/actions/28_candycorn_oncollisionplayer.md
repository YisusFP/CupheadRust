# Accion 28: `BaronessLevelCandyCorn.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelCandyCorn.cs` (linea 54, base `BaronessLevelMiniBossBase`)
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
