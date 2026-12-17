# Accion 149: `BaronessLevelJawbreakerMini.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelJawbreakerMini.cs` (linea 67, base `BaronessLevelMiniBossBase`)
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
