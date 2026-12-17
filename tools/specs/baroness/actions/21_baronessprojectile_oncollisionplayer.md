# Accion 21: `BaronessLevelBaronessProjectile.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelBaronessProjectile.cs` (linea 32, base `AbstractProjectile`)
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
