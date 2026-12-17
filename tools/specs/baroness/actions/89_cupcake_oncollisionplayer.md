# Accion 89: `BaronessLevelCupcake.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelCupcake.cs` (linea 100, base `BaronessLevelMiniBossBase`)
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
