# Accion 193: `BaronessLevelWaffle.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelWaffle.cs` (linea 111, base `BaronessLevelMiniBossBase`)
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
