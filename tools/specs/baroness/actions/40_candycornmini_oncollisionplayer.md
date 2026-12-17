# Accion 40: `BaronessLevelCandyCornMini.OnCollisionPlayer`

- **Archivo C#:** `BaronessLevelCandyCornMini.cs` (linea 40, base `AbstractProjectile`)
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
