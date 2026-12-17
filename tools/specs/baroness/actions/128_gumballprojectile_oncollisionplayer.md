# Accion 128: `BaronessLevelGumballProjectile.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelGumballProjectile.cs` (linea 53, base `AbstractProjectile`)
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
